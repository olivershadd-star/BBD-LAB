#pragma once
// Une ligne BBD stereo. Meme calcul que BbdLab (src/BbdLab.h) a reglages fixes, avec deux ecarts voulus :
//  - la memoire ne se vide jamais, ni a une frappe, ni quand on change le nombre d'etages ;
//  - une seule ligne par effet, qui continue de tourner entre les sons.
#include <algorithm>
#include <array>
#include <cmath>

namespace bbd {

inline constexpr double tau = 6.283185307179586;

struct Pair {
    double left = 0, right = 0;
};
inline Pair blend(Pair a, Pair b, double t) {
    return {a.left + t * (b.left - a.left), a.right + t * (b.right - a.right)};
}

struct LineSettings {
    bool clocked = false; // faux : reglee en note (elle chante) ; vrai : reglee en horloge (elle traine)
    double note = 110;    // Hz
    double clock = 8;     // kHz
    int stages = 1024;
    double feedback = 0; // -0,9999 a 0,9999, le signe change le registre
    double tail = 0;     // secondes ; 0 = le retour regle a la main
    double tone = 6900;  // Hz, filtre du retour
    double rate = 1;     // Hz
    double depth = 0;    // 0 a 0,85
};

class Line {
public:
    // Au-dela, l'oreille n'entend plus la cadence, mais le processeur de la Maschine la paie.
    static constexpr double fastest = 300000, longest = 4; // paquets par seconde ; secondes de retard

    void prepare(double sampleRate) {
        rate = sampleRate;
        reset();
    }
    void reset() {
        memory.fill({});
        write = 0;
        previous = held = filtered = low = {};
        phase = oscillator = 0;
        fade = 0;
        fresh = true;
    }
    void configure(const LineSettings& s, double speed) {
        settings = s;
        wanted = std::clamp(s.stages / 2, 64, size / 2);
        target = s.clocked ? 1000 * s.clock * speed : s.note * speed;
        if (!s.clocked)
            wanted = std::clamp(int(fastest / std::max(target, 1e-3)), 8, wanted);
        if (fresh) {
            count = next = wanted;
            center = target;
            fresh = false;
        } else if (s.clocked != clocked)
            center = target;
        clocked = s.clocked;
        if (fade <= 0 && wanted != count) {
            next = wanted;
            fade = 1;
        }
        fadeStep = 1 / (rate * .012);
        gain = s.feedback;
        if (s.tail > 0) {
            const double seconds = clocked ? count / target : 1 / target;
            gain = std::copysign(std::pow(10., -3 * seconds / s.tail), s.feedback);
        }
        gain = std::clamp(gain, -.9999, .9999);
    }
    double seconds() const { return count / std::max(1e-3, clocked ? target : target * count); }

    Pair process(Pair x) {
        center += (target - center) * std::min(1., 500 / rate);
        double turn = oscillator + settings.rate / rate;
        turn -= std::floor(turn);
        // En horloge, BBD Lab avance son LFO apres le calcul ; en note, avant.
        const double swing = 1 + settings.depth * std::sin(tau * (clocked ? oscillator : turn));
        oscillator = turn;
        double hz = center * swing * (clocked ? 1 : count);
        hz = std::clamp(hz, count / longest, fastest * 1.85);
        if (!clocked) {
            low = blend(low, x, 1 - std::exp(-5 * std::min(.42, hz / rate * .38)));
            x = low;
        }
        const double step = hz / rate;
        const double alpha = 1 - std::exp(-tau * settings.tone / hz);
        Pair y{};
        double last = 0;
        phase += step;
        while (phase >= 1) {
            phase -= 1;
            const double t = 1 - phase / step;
            y.left += (t - last) * held.left;
            y.right += (t - last) * held.right;
            capture(blend(previous, x, t), alpha);
            last = t;
        }
        previous = x;
        y.left += (1 - last) * held.left;
        y.right += (1 - last) * held.right;
        if (fade > 0) {
            fade -= fadeStep;
            if (fade <= 0)
                count = next;
        }
        return y;
    }

private:
    static constexpr int size = 4096;
    static double limit(double x) {
        return std::abs(x) < .8 ? x : std::copysign(.8 + .2 * std::tanh((std::abs(x) - .8) * 5), x);
    }
    Pair at(int ago) const { return memory[size_t((write + size - ago) & (size - 1))]; }
    void capture(Pair x, double alpha) {
        // Changer d'etages : on lit un moment aux deux longueurs, le son se dechire sans se couper.
        auto old = at(count);
        if (fade > 0)
            old = blend(at(next), old, fade);
        if (gain != 0 || !clocked) {
            x.left = limit(x.left + filtered.left * gain);
            x.right = limit(x.right + filtered.right * gain);
        }
        memory[size_t(write)] = x;
        write = (write + 1) & (size - 1);
        filtered = blend(filtered, old, alpha);
        held = clocked ? old : filtered;
    }
    std::array<Pair, size> memory{};
    LineSettings settings;
    Pair previous, held, filtered, low;
    double rate = 48000, phase = 0, oscillator = 0, center = 110, target = 110, gain = 0, fade = 0,
           fadeStep = .001;
    int write = 0, count = 512, next = 512, wanted = 512;
    bool clocked = false, fresh = true;
};

} // namespace bbd
