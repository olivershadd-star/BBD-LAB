#pragma once
// La suite BBD : frappe -> lignes A et B -> filtre -> saturation -> espace. Sans JUCE, pour la tester seule.
#include <cstddef>
#include <cstdint>
#include <vector>
using std::size_t; // les listes de MODULAR l'attendent
#include "BbdLab.h"
#include "BbdLine.h"

namespace bbd {

enum class Path {
    AtoB,
    BtoA,
    Both,
    onlyA,
    onlyB
};
enum class Input {
    Sound,
    Strike,
    Both
};

struct Settings {
    std::array<LineSettings, 2> lines;
    Path path = Path::AtoB;
    Input input = Input::Sound;
    double speed = 1, mix = 1, output = 1;
    int strike = 0, division = 2, pattern = 255;
    double inputGain = 1, strikeLevel = 1, sine = 0; // sine 0 : suit la note de la ligne
    bool sameNoise = true, always = false;
    bool filterFirst = false;
    double highpass = 10, lowpass = 20000, notchHz = 1000, notchDb = 0;
    int highSlope = 2, lowSlope = 2;
    double saturation = 0, space = 0, spaceLow = 35, spaceHigh = 4500;
};

struct Transport {
    double tempo = 120, quarters = 0;
    bool playing = false;
};

// Ce qui frappe les lignes, cale sur le tempo. Memes cinq sources que BBD Exciter.
class Striker {
public:
    void prepare(double sampleRate) {
        rate = sampleRate;
        age = 1e9;
        elapsed = 0;
        seed = 28;
        step = -1;
        free = 0;
    }
    void begin(const Settings& s, Transport t) {
        running = t.playing || s.always;
        perSample = t.tempo / 60 / rate;
        // A l'arret, en mode « Toujours », la frappe garde sa propre horloge.
        position = t.playing ? t.quarters : free;
        if (!running)
            step = -1;
    }
    double next(const Settings& s, double pitch) {
        static constexpr double lengths[] = {1, .5, .25, 1. / 3, 1. / 6, 2, 4};
        if (running) {
            const double place = position / lengths[std::clamp(s.division, 0, 6)];
            const auto now = std::int64_t(std::floor(place + 1e-9));
            if (now != step) {
                step = now;
                if (s.pattern & (1 << int(((now % 8) + 8) % 8)))
                    hit(s);
            }
            position += perSample;
            free = position;
        }
        seed = 1664525u * seed + 1013904223u;
        const double t = age++ / rate, noise = seed / 2147483648. - 1;
        switch (s.strike) {
            case 1:
                return std::sin(tau * (s.sine > 0 ? s.sine : pitch) * t) * std::exp(-95 * t) * .32;
            case 2:
                return t < .00012 ? 1 : 0;
            case 3:
                return running ? noise * .055 : 0;
            case 4: {
                const double w = elapsed++ / rate;
                return std::exp(-6 * t) * (.4 * std::sin(691.15 * w) + .25 * std::sin(1035.47 * w) +
                                           .2 * std::sin(2070.94 * w) + .15 * std::sin(8283.76 * w));
            }
            default:
                return noise * std::exp(-240 * t);
        }
    }
    bool sounding() const { return running; }

private:
    void hit(const Settings& s) {
        age = 0;
        if (s.sameNoise && s.strike == 0)
            seed = 28;
    }
    double rate = 48000, age = 1e9, elapsed = 0, position = 0, free = 0, perSample = 0;
    std::int64_t step = -1;
    unsigned seed = 28;
    bool running = false;
};

// Coupe-bas, coupe-haut et creux : les sections de Filter Lab. Aux extremes, elles sont retirees.
class Cleaner {
public:
    void prepare(double sampleRate) {
        rate = sampleRate;
        high = low = {};
        notch = {};
        highCount = lowCount = 0;
    }
    void configure(const Settings& s) {
        tune(high, highCount, s.highpass <= 10.5 ? 0 : s.highSlope, s.highpass);
        tune(low, lowCount, s.lowpass >= 19900 ? 0 : s.lowSlope, s.lowpass);
        notch.tune(s.notchHz, rate, .5);
        depth = 1 - std::pow(10., s.notchDb / 20);
    }
    Pair process(Pair in) {
        anks::Stereo x{in.left, in.right};
        for (int i = 0; i < highCount; ++i)
            x = high[size_t(i)].process(x, 1);
        for (int i = 0; i < lowCount; ++i)
            x = low[size_t(i)].process(x, 0);
        x = notch.process(x, 2, depth);
        return {x.left, x.right};
    }

private:
    using Bank = std::array<anks::LabSection, 4>;
    void tune(Bank& bank, int& size, int stages, double hz) {
        for (int i = 0; i < stages; ++i) {
            if (i >= size)
                bank[size_t(i)] = {};
            bank[size_t(i)].tune(hz, rate, 2 * std::cos(tau * (2 * i + 1) / (8 * stages)));
        }
        size = stages;
    }
    Bank high{}, low{};
    anks::LabSection notch;
    int highCount = 0, lowCount = 0;
    double rate = 48000, depth = 0;
};

// Les six reflexions de BBD Out, ajoutees au son au lieu de le remplacer.
class Space {
public:
    void prepare(double sampleRate) {
        rate = sampleRate;
        ring.assign(size_t(std::ceil(rate * .5)), 0.f);
        constexpr double seconds[] = {.037, .083, .149, .211, .317, .443};
        for (size_t i = 0; i < 6; ++i)
            taps[i] = size_t(std::round(rate * seconds[i]));
        place = 0;
        bass = soft = softer = amount = 0;
    }
    Pair process(Pair x, const Settings& s) {
        amount += (s.space - amount) * (100 / rate);
        if (amount < 1e-5 && s.space <= 0)
            idle = true;
        else if (idle) {
            std::fill(ring.begin(), ring.end(), 0.f);
            idle = false;
        }
        if (idle)
            return x;
        const double in = .5 * (x.left + x.right);
        bass += (1 - std::exp(-tau * s.spaceLow / rate)) * (in - bass);
        const double k = 1 - std::exp(-tau * s.spaceHigh / rate);
        soft += k * (in - bass - soft);
        softer += k * (soft - softer);
        ring[place] = float(softer);
        const double l = .47 * tap(0) + .32 * tap(3) + .21 * tap(4);
        const double r = .47 * tap(1) + .32 * tap(2) + .21 * tap(5);
        place = (place + 1) % ring.size();
        return {x.left + amount * l, x.right + amount * r};
    }

private:
    double tap(size_t i) const { return ring[(place + ring.size() - taps[i]) % ring.size()]; }
    std::vector<float> ring;
    std::array<size_t, 6> taps{};
    size_t place = 0;
    double rate = 48000, bass = 0, soft = 0, softer = 0, amount = 0;
    bool idle = true;
};

class Suite {
public:
    void prepare(double sampleRate) {
        rate = sampleRate;
        for (auto& line : lines)
            line.prepare(rate);
        striker.prepare(rate);
        cleaner.prepare(rate);
        space.prepare(rate);
        dc = {};
        smooth = 1 - std::exp(-500 / rate);
        fresh = true;
    }
    void begin(const Settings& s, Transport t) {
        settings = s;
        for (size_t i = 0; i < 2; ++i)
            lines[i].configure(s.lines[i], s.speed);
        striker.begin(s, t);
        cleaner.configure(s);
        const bool a = s.path != Path::onlyB, b = s.path != Path::onlyA;
        wantedPath = s.path;
        if (fresh) {
            path = wantedPath;
            mix = s.mix;
            output = s.output;
            heat = s.saturation;
            gain = s.inputGain;
            door = 1;
            fresh = false;
        }
        pitch = s.lines[a && !(b && s.path == Path::BtoA) ? 0 : 1].note * s.speed;
    }
    Pair process(Pair dry) {
        mix += smooth * (settings.mix - mix);
        output += smooth * (settings.output - output);
        heat += smooth * (settings.saturation - heat);
        gain += smooth * (settings.inputGain - gain);
        // Changer de trajet : la sortie des lignes se ferme et se rouvre en quelques millisecondes.
        door = std::clamp(door + (path == wantedPath ? 1 : -1) / (rate * .006), 0., 1.);
        if (door <= 0)
            path = wantedPath;
        Pair x = settings.input == Input::Strike ? Pair{} : Pair{dry.left * gain, dry.right * gain};
        if (settings.input != Input::Sound) {
            const double hit = settings.strikeLevel * striker.next(settings, pitch);
            x.left += hit;
            x.right += hit;
        }
        if (settings.filterFirst)
            x = cleaner.process(x);
        x = route(x);
        x.left *= door;
        x.right *= door;
        dc = blend(dc, x, 40 / rate);
        x = {x.left - dc.left, x.right - dc.right};
        if (!settings.filterFirst)
            x = cleaner.process(x);
        x = {warm(x.left), warm(x.right)};
        x = space.process(x, settings);
        const auto y = blend(dry, x, mix);
        return {output * y.left, output * y.right};
    }
    bool striking() const { return settings.input != Input::Sound && striker.sounding(); }

private:
    Pair route(Pair x) {
        auto &a = lines[0], &b = lines[1];
        switch (path) {
            case Path::AtoB:
                return b.process(a.process(x));
            case Path::BtoA:
                return a.process(b.process(x));
            case Path::Both: {
                const auto one = a.process(x), two = b.process(x);
                return {.7 * (one.left + two.left), .7 * (one.right + two.right)};
            }
            case Path::onlyA:
                return a.process(x);
            case Path::onlyB:
                return b.process(x);
        }
        return x;
    }
    double warm(double x) const {
        if (heat < 1e-4)
            return x;
        const double drive = .5 + 5.5 * heat * heat;
        const double y = std::tanh(drive * x) / std::sqrt(drive);
        return x + std::min(1., 8 * heat) * (y - x);
    }
    std::array<Line, 2> lines;
    Striker striker;
    Cleaner cleaner;
    Space space;
    Settings settings;
    Pair dc;
    Path path = Path::AtoB, wantedPath = Path::AtoB;
    double rate = 48000, smooth = .01, mix = 1, output = 1, heat = 0, gain = 1, door = 1, pitch = 110;
    bool fresh = true;
};

} // namespace bbd
