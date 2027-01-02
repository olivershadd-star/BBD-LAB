// MODULAR BBD pour la Maschine+ : voir BbdMaschine.h.
#include "BbdMaschine.h"

namespace bbd {
namespace {

enum class Unit {
    Percent,
    Decibel,
    Hertz,
    Kilohertz,
    Stages,
    Back,
    Tail,
    Sine,
    Speed,
    List
};
enum class Curve {
    Straight,
    Octaves,
    Back,
    Cube
};

struct Control {
    const char* id;
    const char* name;
    Unit unit;
    Curve curve;
    float min, max, start;
    const char* list = "";
};

constexpr const char* recipes = "Grave+rapide|Pincee|Basse|Metal|Onde|Drone|Brume|FM";
constexpr const char* rhythms = "1/4|1/8|1/16|1/8 T|1/16 T|1/2|1/1";
constexpr const char* motifs = "Tous|1-5|1-4-6|1-4-7|Contre|1-3-6-8|1-2-5|1 seul|1-6|4-8";
constexpr int masks[] = {255, 17, 41, 73, 170, 165, 19, 1, 33, 136};
constexpr const char* slopes = "12 dB|24 dB|36 dB|48 dB";
constexpr const char* modes = "Note|Horloge";

const Control& control(int field) {
    using U = Unit;
    using C = Curve;
    static const Control all[fieldCount] = {
        {"recette", "Recette", U::List, C::Straight, 0, recipeCount - 1, 0, recipes},
        {"melange", "Melange", U::Percent, C::Straight, 0, 1, 1},
        {"sortie", "Sortie", U::Decibel, C::Straight, -24, 12, 0},
        {"vitesse", "Vitesse", U::Speed, C::Octaves, .0625f, 16, 1},
        {"trajet", "Trajet", U::List, C::Straight, 0, 4, 0, "A puis B|B puis A|A + B|A seule|B seule"},
        {"entree", "Entree", U::List, C::Straight, 0, 2, 0, "Le son|La frappe|Les deux"},
        {"satur", "Satur.", U::Percent, C::Straight, 0, 1, .2f},
        {"espace", "Espace", U::Percent, C::Straight, 0, 1, 0},
        {"a_mode", "A Mode", U::List, C::Straight, 0, 1, 1, modes},
        {"a_note", "A Hauteur", U::Hertz, C::Octaves, .5f, 880, 110},
        {"a_etages", "A Etages", U::Stages, C::Octaves, 128, 4096, 1024},
        {"a_retour", "A Retour", U::Back, C::Back, -.9999f, .9999f, 0},
        {"a_duree", "A Duree", U::Tail, C::Cube, 0, 60, 0},
        {"a_filtre", "A Filtre", U::Hertz, C::Octaves, 100, 20000, 2400},
        {"a_lfo", "A LFO vit", U::Hertz, C::Octaves, .02f, 200, .27f},
        {"a_prof", "A LFO %", U::Percent, C::Straight, 0, .85f, .48f},
        {"b_mode", "B Mode", U::List, C::Straight, 0, 1, 1, modes},
        {"b_note", "B Hauteur", U::Hertz, C::Octaves, .5f, 880, 110},
        {"b_etages", "B Etages", U::Stages, C::Octaves, 128, 4096, 1024},
        {"b_retour", "B Retour", U::Back, C::Back, -.9999f, .9999f, 0},
        {"b_duree", "B Duree", U::Tail, C::Cube, 0, 60, 0},
        {"b_filtre", "B Filtre", U::Hertz, C::Octaves, 100, 20000, 2400},
        {"b_lfo", "B LFO vit", U::Hertz, C::Octaves, .02f, 200, 6.4f},
        {"b_prof", "B LFO %", U::Percent, C::Straight, 0, .85f, .22f},
        {"frappe", "Frappe", U::List, C::Straight, 0, 4, 4, "Bruit|Sinus|Impulsion|Souffle|Accord"},
        {"rythme", "Rythme", U::List, C::Straight, 0, 6, 1, rhythms},
        {"motif", "Motif", U::List, C::Straight, 0, 9, 0, motifs},
        {"niv_frappe", "Niv. frap.", U::Decibel, C::Straight, -24, 12, 0},
        {"niv_son", "Niv. son", U::Decibel, C::Straight, -24, 12, 0},
        {"sinus", "Sinus", U::Sine, C::Cube, 0, 880, 0},
        {"bruit", "Bruit", U::List, C::Straight, 0, 1, 0, "Identique|Variable"},
        {"depart", "Depart", U::List, C::Straight, 0, 1, 0, "Avec PLAY|Toujours"},
        {"c_bas", "Coupe-bas", U::Hertz, C::Octaves, 10, 2000, 10},
        {"pente_bas", "Pente bas", U::List, C::Straight, 0, 3, 1, slopes},
        {"c_haut", "Coupe-haut", U::Hertz, C::Octaves, 200, 20000, 20000},
        {"pente_haut", "Pente haut", U::List, C::Straight, 0, 3, 1, slopes},
        {"creux", "Creux", U::Hertz, C::Octaves, 40, 12000, 1000},
        {"creux_db", "Creux dB", U::Decibel, C::Straight, -36, 0, 0},
        {"place", "Place", U::List, C::Straight, 0, 1, 0, "Apres|Avant"},
        {"esp_ton", "Esp. ton", U::Hertz, C::Octaves, 300, 18000, 4500},
        {"a_horloge", "A Hauteur", U::Kilohertz, C::Octaves, 1, 200, 3.2f},
        {"b_horloge", "B Hauteur", U::Kilohertz, C::Octaves, 1, 200, 24},
    };
    return all[field];
}

// Course du potard (0 a 1) -> valeur, et retour.
float toValue(const Control& c, float v) {
    switch (c.curve) {
        case Curve::Octaves:
            return c.min * std::pow(c.max / c.min, v);
        case Curve::Back: {
            // Les derniers centiemes du retour changent tout : ils ont la moitie de la course.
            const float u = 2 * v - 1, far = 1 - std::abs(u);
            return juce::jlimit(c.min, c.max, std::copysign(1 - far * far * far, u));
        }
        case Curve::Cube:
            return c.max * v * v * v;
        case Curve::Straight:
            break;
    }
    const float x = c.min + v * (c.max - c.min);
    return c.unit == Unit::List ? std::round(x) : x;
}
float toKnob(const Control& c, float x) {
    x = juce::jlimit(c.min, c.max, x);
    switch (c.curve) {
        case Curve::Octaves:
            return std::log(x / c.min) / std::log(c.max / c.min);
        case Curve::Back:
            return .5f + .5f * std::copysign(1 - std::cbrt(1 - std::abs(x)), x);
        case Curve::Cube:
            return std::cbrt(x / c.max);
        case Curve::Straight:
            break;
    }
    return (x - c.min) / (c.max - c.min);
}

juce::String hertz(float v) {
    return v >= 1000 ? juce::String(v / 1000, 1) + " kHz" : juce::String(v, v < 20 ? 2 : 0) + " Hz";
}
juce::String show(const Control& c, float v) {
    switch (c.unit) {
        case Unit::Percent:
            return juce::String(juce::roundToInt(v * 100)) + " %";
        case Unit::Decibel:
            return juce::String(v, 1) + " dB";
        case Unit::Hertz:
            return hertz(v);
        case Unit::Kilohertz:
            return juce::String(v, v < 20 ? 2 : 1) + " kHz";
        case Unit::Stages:
            return juce::String(2 * juce::roundToInt(v / 2));
        case Unit::Back:
            return juce::String(v * 100, 2) + " %";
        case Unit::Tail:
            return v < .02f ? juce::String("Manuel") : juce::String(v, v < 10 ? 2 : 0) + " s";
        case Unit::Sine:
            return v < .5f ? juce::String("Suit ligne") : hertz(v);
        case Unit::Speed:
            return "x " + juce::String(v, 2);
        case Unit::List:
            return juce::StringArray::fromTokens(c.list, "|", "")[juce::roundToInt(v)];
    }
    return {};
}
double gainOf(float db) {
    return std::pow(10., db / 20.);
}

// Les recettes de BBD Lab (plugin/RackEditor.h, recallBbd) : la ligne A seule, reglee en note.
struct Recipe {
    int stages;
    float note, back, tone, rate, depth, tail;
    int strike, motif;
};
constexpr Recipe bank[] = {
    {1024, 110, .975f, 6900, 1, 0, 0, 0, 0},       // Pincee
    {1024, 55, .96f, 1800, 2, 0, 0, 1, 0},         // Basse
    {256, 330, -.987f, 11800, 3, .004f, 0, 2, 0},  // Metal
    {512, 165, .993f, 7400, .8f, .12f, 0, 0, 0},   // Onde
    {512, 220, .985f, 3300, .23f, .02f, 0, 3, 0},  // Drone
    {2048, 32, .985f, 2400, .13f, .03f, 20, 0, 2}, // Brume
    {128, 294, .99f, 9100, 88, .26f, 0, 0, 0},     // FM
};
} // namespace

Processor::Processor() : board::Processor(true, "MODULAR BBD") {
    for (int i = 0; i < fieldCount; ++i)
        put(i, control(i).start);
    for (int i = 0; i < knobCount; ++i)
        add(lineOf(i));
}

// « Hauteur » pilote la note ou l'horloge de sa ligne.
int Processor::roleOf(int field) const {
    if (field == fPitchA && value(fModeA) > .5f)
        return fClockA;
    if (field == fPitchB && value(fModeB) > .5f)
        return fClockB;
    return field;
}

board::Line Processor::lineOf(int field) {
    const auto& c = control(field);
    const int steps = c.unit == Unit::List ? int(c.max) + 1 : 0;
    return {c.id,
            c.name,
            steps,
            [this, field] {
                const int role = roleOf(field);
                return toKnob(control(role), value(role));
            },
            [this, field](float v) {
                const int role = roleOf(field);
                put(role, toValue(control(role), v));
                if (role == fRecipe)
                    recall(int(value(fRecipe)));
            },
            [this, field](float v) {
                const auto& now = control(roleOf(field));
                return show(now, toValue(now, v));
            }};
}

// Une recette regle les lignes, le trajet et le genre de frappe. Le melange, les niveaux, le filtre, l'espace
// et le choix « Le son / La frappe » restent ceux du musicien.
void Processor::recall(int recipe) {
    put(fSpeed, 1);
    if (recipe == 0) {
        for (int f : {fModeA, fStagesA, fBackA, fTailA, fToneA, fRateA, fDepthA, fClockA, fModeB, fStagesB,
                      fBackB, fTailB, fToneB, fRateB, fDepthB, fClockB, fPath, fStrike, fPattern})
            put(f, control(f).start);
        return;
    }
    const auto& r = bank[size_t(juce::jlimit(1, recipeCount - 1, recipe) - 1)];
    put(fPath, 3);
    put(fModeA, 0);
    put(fPitchA, r.note);
    put(fStagesA, float(r.stages));
    put(fBackA, r.back);
    put(fToneA, r.tone);
    put(fRateA, r.rate);
    put(fDepthA, r.depth);
    put(fTailA, r.tail);
    put(fStrike, float(r.strike));
    put(fPattern, float(r.motif));
    put(fSine, 0);
}

Settings Processor::read() const {
    Settings s;
    const auto line = [this](int first, int clock) {
        LineSettings l;
        l.clocked = value(first) > .5f;
        l.note = value(first + 1);
        l.stages = 2 * juce::roundToInt(value(first + 2) / 2);
        l.feedback = value(first + 3);
        l.tail = value(first + 4) < .02f ? 0 : value(first + 4);
        l.tone = value(first + 5);
        l.rate = value(first + 6);
        l.depth = value(first + 7);
        l.clock = value(clock);
        return l;
    };
    s.lines = {line(fModeA, fClockA), line(fModeB, fClockB)};
    s.path = Path(int(value(fPath)));
    s.input = Input(int(value(fInput)));
    s.speed = value(fSpeed);
    s.mix = value(fMix);
    s.output = gainOf(value(fOutput));
    s.strike = int(value(fStrike));
    s.division = int(value(fRhythm));
    s.pattern = masks[juce::jlimit(0, int(std::size(masks)) - 1, int(value(fPattern)))];
    s.strikeLevel = gainOf(value(fStrikeLevel));
    s.inputGain = gainOf(value(fSoundLevel));
    s.sine = value(fSine) < .5f ? 0 : value(fSine);
    s.sameNoise = value(fNoise) < .5f;
    s.always = value(fStart) > .5f;
    s.filterFirst = value(fPlace) > .5f;
    s.highpass = value(fHigh);
    s.highSlope = 1 + int(value(fHighSlope));
    s.lowpass = value(fLow);
    s.lowSlope = 1 + int(value(fLowSlope));
    s.notchHz = value(fNotch);
    s.notchDb = value(fNotchDb);
    s.saturation = value(fHeat);
    s.space = value(fSpace);
    s.spaceHigh = value(fSpaceTone);
    return s;
}

void Processor::prepareToPlay(double newRate, int) {
    rate = newRate;
    suite.prepare(rate);
    silent = 0;
    asleep = false;
}

// Apres 5 secondes de silence complet (la ligne la plus lente en garde 4), l'effet dort.
void Processor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer&) {
    const juce::ScopedNoDenormals noDenormals;
    sync();
    const int count = audio.getNumSamples();
    if (audio.getNumChannels() < 2 || count == 0)
        return;
    const auto now = clock();
    const auto settings = read();
    const auto quiet = [&] {
        return audio.getMagnitude(0, 0, count) < 1e-6f && audio.getMagnitude(1, 0, count) < 1e-6f;
    };
    const bool silentInput = quiet();
    const bool struck = settings.input != Input::Sound && (now.playing || settings.always);
    if (asleep && silentInput && !struck) {
        audio.clear();
        return;
    }
    asleep = false;
    suite.begin(settings, {now.tempo, now.quarters, now.playing && getPlayHead() != nullptr});
    auto* left = audio.getWritePointer(0);
    auto* right = audio.getWritePointer(1);
    for (int i = 0; i < count; ++i) {
        const auto y = suite.process({left[i], right[i]});
        left[i] = float(y.left);
        right[i] = float(y.right);
    }
    silent = silentInput && !struck && quiet() ? silent + count : 0;
    asleep = silent > int(rate * 5);
}

void Processor::getStateInformation(juce::MemoryBlock& data) {
    juce::XmlElement xml("MODULARBBD");
    for (int i = 0; i < fieldCount; ++i)
        xml.setAttribute(control(i).id, double(value(i)));
    copyXmlToBinary(xml, data);
}

void Processor::setStateInformation(const void* data, int size) {
    const auto xml = getXmlFromBinary(data, size);
    if (xml == nullptr || !xml->hasTagName("MODULARBBD"))
        return;
    for (int i = 0; i < fieldCount; ++i) {
        const auto& c = control(i);
        const double v = xml->getDoubleAttribute(c.id, c.start);
        put(i, juce::jlimit(c.min, c.max, std::isfinite(v) ? float(v) : c.start));
    }
    reload();
}

} // namespace bbd

#ifndef BBD_TEST
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new bbd::Processor;
}
#endif
