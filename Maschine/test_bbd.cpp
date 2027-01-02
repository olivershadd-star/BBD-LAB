// Tests de MODULAR BBD : fidelite a BBD Lab, gestes, recettes, rythme, sauvegarde, charge.
#include <chrono>
#include <iostream>
#include <random>
#include <stdexcept>
#include "BbdMaschine.h"

namespace {
constexpr double rate = 48000;
void check(bool ok, const juce::String& what) {
    if (!ok)
        throw std::runtime_error(what.toStdString());
}
double noise(unsigned& seed) {
    seed = 1664525u * seed + 1013904223u;
    return seed / 2147483648. - 1;
}

// A reglages fixes, une ligne doit rendre exactement le son de BBD Lab.
void checkFaithful() {
    for (bool clocked : {false, true})
        for (int stages : {128, 1024, 4096})
            for (double back : {0., .97, -.99}) {
                bbd::Line line;
                line.prepare(rate);
                bbd::LineSettings s;
                s.clocked = clocked;
                s.stages = stages;
                s.feedback = back;
                s.note = 55;
                s.clock = 8;
                s.tone = 3300;
                s.rate = 2;
                s.depth = .2;
                line.configure(s, 1);
                anks::BbdLab lab;
                lab.prepare(rate);
                anks::RackParameters p;
                p.type = clocked ? Module::BbdCore : Module::BbdEngine;
                p.on = true;
                p.mix = 1;
                p.level = 0;
                p.life[anks::bb_clock] = 8;
                p.life[anks::bb_rate] = 2;
                p.life[anks::bb_depth] = 20;
                p.life[anks::bb_stages] = stages;
                p.life[anks::bb_feedback] = back;
                p.life[anks::bb_tone] = 3300;
                p.life[anks::be_n] = std::log2(stages / 128.);
                p.life[anks::be_hz] = 55;
                p.life[anks::be_fb] = back;
                p.life[anks::be_cut] = 3300;
                p.life[anks::be_rate] = 2;
                p.life[anks::be_depth] = 20;
                lab.configure(p, true);
                unsigned seed = 7;
                double apart = 0;
                for (int i = 0; i < 48000; ++i) {
                    const double x = noise(seed) * std::exp(-(i % 12000) / 900.);
                    const auto a = line.process({x, -x});
                    const auto b = lab.next({x, -x});
                    apart = std::max({apart, std::abs(a.left - b.left), std::abs(a.right - b.right)});
                }
                check(apart < 2e-3, "ligne differente de BBD Lab : " + juce::String(stages) +
                                        " etages, ecart " + juce::String(apart, 6));
            }
    std::cout << "ligne = BBD Lab (18 cas)\n";
}

// Balayer les etages : le son ne se coupe jamais, et il n'y a pas de claquement.
void checkSweep() {
    for (bool clocked : {false, true}) {
        bbd::Line line;
        line.prepare(rate);
        bbd::LineSettings s;
        s.clocked = clocked;
        s.clock = 24;
        s.feedback = clocked ? 0 : .9;
        double quietest = 1, window = 0;
        for (int i = 0; i < 96000; ++i) {
            if (i % 128 == 0) {
                s.stages = 2 * int(64 * std::pow(32., .5 - .5 * std::cos(i * 6.2832 / 48000)));
                line.configure(s, 1);
            }
            const double x = .5 * std::sin(i * .0288);
            const auto y = line.process({x, x});
            check(std::isfinite(y.left) && std::abs(y.left) < 1.5, "balayage instable");
            window += y.left * y.left;
            if (i % 2400 == 2399) {
                if (i > 24000)
                    quietest = std::min(quietest, std::sqrt(window / 2400));
                window = 0;
            }
        }
        std::cout << "balayage des etages, creux le plus bas " << quietest << "\n";
        check(quietest > .03, "le balayage coupe le son");
    }
}

struct Head final : juce::AudioPlayHead {
    double quarters = 0;
    bool playing = true;
    juce::Optional<PositionInfo> getPosition() const override {
        PositionInfo at;
        at.setBpm(120.);
        at.setPpqPosition(quarters);
        at.setIsPlaying(playing);
        return at;
    }
};
std::vector<float> play(bbd::Processor& p, Head& head, double seconds, bool sound) {
    std::vector<float> out;
    juce::AudioBuffer<float> audio(2, 128);
    juce::MidiBuffer midi;
    static unsigned seed = 3;
    for (int b = 0; b < int(seconds * rate / 128); ++b) {
        for (int i = 0; i < 128; ++i) {
            const double age = (b * 128 + i) % 24000;
            const float x = sound ? float(.7 * noise(seed) * std::exp(-age / 2000)) : 0.f;
            audio.setSample(0, i, x);
            audio.setSample(1, i, x);
        }
        p.processBlock(audio, midi);
        if (head.playing)
            head.quarters += 128 / rate * 2;
        for (int i = 0; i < 128; ++i) {
            check(std::isfinite(audio.getSample(0, i)) && std::abs(audio.getSample(0, i)) < 8, "son fini");
            out.push_back(audio.getSample(0, i));
        }
    }
    return out;
}
double level(const std::vector<float>& v, size_t from = 0, size_t to = ~size_t(0)) {
    double s = 0;
    to = std::min(to, v.size());
    for (size_t i = from; i < to; ++i)
        s += double(v[i]) * v[i];
    return std::sqrt(s / double(std::max<size_t>(1, to - from)));
}
void turn(bbd::Processor& p, const char* id, float v) {
    auto* k = p.knob(id);
    check(k != nullptr, juce::String("potard absent ") + id);
    k->setValueNotifyingHost(v);
}

void checkKnobs(bbd::Processor& p) {
    check(p.getParameters().size() == 40, "40 potards");
    for (auto* each : p.getParameters()) {
        check(each->getName(64).length() <= 10, "nom trop long : " + each->getName(64));
        for (float v : {0.f, .3f, 1.f}) {
            const auto text = each->getText(v, 64);
            check(text.isNotEmpty() && text.length() <= 14, "texte : " + text);
        }
    }
}

void checkRecipes(bbd::Processor& p, Head& head) {
    for (int r = 0; r < bbd::recipeCount; ++r)
        for (float input : {0.f, .5f}) {
            turn(p, "recette", float(r) / float(bbd::recipeCount - 1));
            turn(p, "entree", input);
            const auto heard = play(p, head, 4, input < .25f);
            const double loud = level(heard, 48000);
            auto* k = p.knob("recette");
            std::cout << "  " << k->getCurrentValueAsText()
                      << (input < .25f ? ", le son : " : ", la frappe : ")
                      << juce::String(20 * std::log10(loud + 1e-9), 1) << " dB\n";
            check(loud > 1e-3 && loud < .8, "recette muette ou trop forte");
        }
}

// La frappe tombe sur la grille de la Maschine, et se tait avec STOP.
void checkRhythm() {
    auto p = std::make_unique<bbd::Processor>();
    Head head;
    p->setPlayHead(&head);
    p->prepareToPlay(rate, 128);
    turn(*p, "entree", .5f);
    turn(*p, "frappe", .5f); // Impulsion
    turn(*p, "rythme", 0);   // 1/4 : 24000 echantillons a 120
    turn(*p, "trajet", 1);   // B seule
    turn(*p, "b_prof", 0);
    turn(*p, "satur", 0);
    const auto out = play(*p, head, 3, false);
    int hits = 0;
    for (size_t beat = 0; beat < 6; ++beat) {
        const size_t at = beat * 24000;
        if (level(out, at + 900, at + 1200) > 1e-4 && level(out, at + 4000, at + 20000) < 1e-3)
            ++hits;
    }
    check(hits == 6, "frappes hors de la grille : " + juce::String(hits));
    head.playing = false;
    play(*p, head, 1, false);
    check(level(play(*p, head, 1, false)) < 1e-4, "la frappe continue apres STOP");
    turn(*p, "depart", 1);
    check(level(play(*p, head, 1, false)) > 1e-4, "Toujours ne frappe pas");
    std::cout << "frappes calees, STOP, Toujours\n";
}

// Entre deux sons, la ligne garde sa memoire ; puis, dans le silence, l'effet s'endort.
void checkSleep() {
    auto p = std::make_unique<bbd::Processor>();
    Head head;
    p->setPlayHead(&head);
    p->prepareToPlay(rate, 128);
    turn(*p, "recette", 6.f / 7);
    play(*p, head, 2, true);
    check(level(play(*p, head, 1, false)) > 1e-4, "la ligne oublie tout de suite");
    turn(*p, "recette", 0);
    play(*p, head, 8, false);
    check(p->resting(), "ne s'endort pas");
    check(level(play(*p, head, 1, true)) > 1e-3, "ne se reveille pas");
}

void checkState(bbd::Processor& p, Head& head) {
    std::mt19937 dice(5);
    for (auto* each : p.getParameters())
        if (each != p.knob("recette"))
            each->setValueNotifyingHost(std::uniform_real_distribution<float>(0, 1)(dice));
    play(p, head, .1, true);
    juce::MemoryBlock data;
    p.getStateInformation(data);
    bbd::Processor again;
    again.prepareToPlay(rate, 128);
    again.setStateInformation(data.getData(), int(data.getSize()));
    Head other;
    other.playing = false;
    again.setPlayHead(&other);
    play(again, other, .1, true);
    for (int i = 0; i < bbd::fieldCount; ++i)
        check(std::abs(again.value(i) - p.value(i)) <= 1e-4f * (1 + std::abs(p.value(i))),
              "rechargement du reglage " + juce::String(i));
    again.setStateInformation("rien", 4);
}

// Tous les potards au hasard, souvent aux extremes.
void checkWild() {
    std::mt19937 dice(11);
    std::uniform_real_distribution<float> any(0, 1);
    for (int turnCount = 0; turnCount < 40; ++turnCount) {
        auto p = std::make_unique<bbd::Processor>();
        Head head;
        p->setPlayHead(&head);
        p->prepareToPlay(rate, 128);
        for (int k = 0; k < 20; ++k) {
            for (auto* each : p->getParameters())
                if (any(dice) < .4f)
                    each->setValueNotifyingHost(any(dice) < .3f ? std::round(any(dice)) : any(dice));
            play(*p, head, .06, true);
        }
    }
    std::cout << "800 reglages au hasard\n";
}

void checkLoad() {
    for (int r = 0; r < bbd::recipeCount; ++r) {
        auto p = std::make_unique<bbd::Processor>();
        Head head;
        p->setPlayHead(&head);
        p->prepareToPlay(rate, 128);
        turn(*p, "recette", float(r) / 7);
        turn(*p, "espace", .5f);
        const auto before = std::chrono::steady_clock::now();
        play(*p, head, 5, true);
        const double used = std::chrono::duration<double>(std::chrono::steady_clock::now() - before).count();
        std::cout << "  charge " << p->knob("recette")->getCurrentValueAsText() << " : "
                  << juce::String(used / 5 * 100, 1) << " % d'un coeur\n";
    }
    auto p = std::make_unique<bbd::Processor>();
    Head head;
    p->setPlayHead(&head);
    p->prepareToPlay(rate, 128);
    for (auto* id : {"a_note", "b_note", "vitesse", "a_etages", "b_etages", "espace"})
        turn(*p, id, 1);
    const auto before = std::chrono::steady_clock::now();
    play(*p, head, 5, true);
    const double used = std::chrono::duration<double>(std::chrono::steady_clock::now() - before).count();
    std::cout << "  charge au pire : " << juce::String(used / 5 * 100, 1) << " %\n";
}
} // namespace

int main() {
    juce::ScopedJuceInitialiser_GUI gui;
    try {
        checkFaithful();
        checkSweep();
        bbd::Processor p;
        Head head;
        p.setPlayHead(&head);
        p.prepareToPlay(rate, 128);
        checkKnobs(p);
        checkRecipes(p, head);
        checkState(p, head);
        checkRhythm();
        checkSleep();
        checkWild();
        checkLoad();
        std::cout << "MODULAR BBD : tout est bon" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "ECHEC : " << e.what() << std::endl;
        return 1;
    }
}
