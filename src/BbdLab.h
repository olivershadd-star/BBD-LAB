#pragma once
#include "RackTypes.h"
#include <cmath>

namespace anks {
// Stereo state-variable section. Each channel has independent integrators.
struct LabSection {
    struct State {
        double s1 = 0, s2 = 0;
    } l, r;
    double g = 0, k = 0, a = 0;
    void tune(double hz, double rate, double damping) {
        g = std::tan(3.141592653589793 * std::clamp(hz / rate, .00001, .45));
        k = damping;
        a = 1 / (1 + g * (g + k));
    }
    double tick(double x, State& s, int mode, double amount) {
        const double band = a * (s.s1 + g * (x - s.s2));
        const double low = s.s2 + g * band;
        s.s1 = 2 * band - s.s1;
        s.s2 = 2 * low - s.s2;
        if (mode == 0)
            return low;
        return x - k * band * amount - (mode == 1 ? low : 0);
    }
    Stereo process(Stereo x, int mode, double amount = 1) {
        return {tick(x.left, l, mode, amount), tick(x.right, r, mode, amount)};
    }
};

class BbdLab {
    static constexpr double tau = 6.283185307179586;
    std::vector<Stereo> queue;
    int count = 0, head = 0, filled = 0;
    double sr = 48000, phase = 0, oscillator = 0, rate = 0, depth = 0;
    double clock = 0, target = 0, feedback = 0, tone = 0, smooth = 0;
    double wet = 0, gain = 1, wetTarget = 0, gainTarget = 1;
    Stereo previous{}, held{}, memory{};
    bool transport = false;
    LabSection hp[4], lp[4], notch;
    int highCount = 0, lowCount = 0;
    double amount = 0;

    static Stereo blend(Stereo a, Stereo b, double t) {
        return {a.left + t * (b.left - a.left), a.right + t * (b.right - a.right)};
    }
    static double limit(double x) {
        return std::abs(x) < .8 ? x : std::copysign(.8 + .2 * std::tanh((std::abs(x) - .8) * 5), x);
    }
    void capture(Stereo x, double alpha) {
        const auto old = filled < count ? Stereo{} : queue[size_t(head)];
        if (feedback != 0 || kind == Module::BbdEngine) {
            x.left = limit(x.left + memory.left * feedback);
            x.right = limit(x.right + memory.right * feedback);
        }
        queue[size_t(head)] = x;
        head = (head + 1) % count;
        filled = std::min(count, filled + 1);
        memory = blend(memory, old, alpha);
        held = kind == Module::BbdEngine ? memory : old;
    }
    Stereo shift(Stereo x) {
        const bool ref = kind == Module::BbdEngine;
        double hz = 0;
        if (ref) {
            clock += (target - clock) * std::min(1., 500 / sr);
            oscillator += rate;
            oscillator -= std::floor(oscillator);
            hz = clock * count * (1 + depth * std::sin(6.283185 * oscillator));
            low = blend(low, x, 1 - std::exp(-5 * std::min(.42, hz / sr * .38)));
            x = low;
        } else {
            clock += smooth * (target - clock);
            hz = clock * (1 + depth * std::sin(oscillator));
            oscillator += rate;
            if (oscillator >= tau)
                oscillator -= tau;
        }
        const double step = hz / sr;
        const double alpha = 1 - std::exp(-(ref ? 6.283185 : tau) * tone / hz);
        Stereo y{};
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
        return y;
    }
    void tuneBank(LabSection* bank, int& size, double stages, double hz) {
        const int next = std::clamp(int(std::round(stages)), 1, 4);
        for (int i = 0; i < next; ++i) {
            if (i >= size)
                bank[i] = {};
            bank[i].tune(hz, sr, 2 * std::cos(tau * (2 * i + 1) / (8 * next)));
        }
        size = next;
    }
    Stereo sculpt(Stereo x) {
        for (int i = 0; i < highCount; ++i)
            x = hp[i].process(x, 1);
        for (int i = 0; i < lowCount; ++i)
            x = lp[i].process(x, 0);
        return notch.process(x, 2, amount);
    }

    int kind = 0, period = 0, left = 0, stepIndex = 0;
    unsigned seed = 28;
    double age = 0, elapsed = 0;
    bool started = false;
    LifeParameters v;
    Stereo low{}, dc{}, bass{}, filtered{}, soft{};
    std::vector<float> ring;
    size_t pos = 0, written = 0, taps[6]{};
    double h = 0, l = 0, w = 0, m = 0, hpTarget = 0, lpTarget = 0, k = 0;
    void prepareSpace() {
        ring.resize(size_t(std::ceil(sr * .5)));
        constexpr double seconds[] = {.037, .083, .149, .211, .317, .443};
        for (int i = 0; i < 6; ++i)
            taps[i] = size_t(std::round(sr * seconds[i]));
        k = 1 - std::exp(-100 / sr);
    }
    void resetReference() {
        age = 1e9;
        elapsed = 0;
        seed = 28;
        left = stepIndex = 0;
        started = false;
        low = dc = bass = filtered = soft = {};
        pos = written = 0;
    }
    Stereo excite() {
        if (!heldGate)
            return {};
        bool loop = v[ex_loop] >= .5;
        int source = int(std::round(v[ex_src]));
        if (!started || (loop && left <= 0)) {
            if (!loop || (int(v[ex_mask]) & (1 << stepIndex))) {
                age = 0;
                if (v[ex_fixed] >= .5 && source == 0)
                    seed = 28;
            }
            stepIndex = (stepIndex + 1) % 8;
            started = true;
            left = period;
        }
        if (left > 0)
            --left;
        seed = 1664525u * seed + 1013904223u;
        double t = age++ / sr, noise = seed / 2147483648. - 1;
        double x = noise * std::exp(-240 * t);
        if (source == 1)
            x = std::sin(6.283185 * v[ex_freq] * t) * std::exp(-95 * t) * .32;
        if (source == 2)
            x = t < .00012 ? 1 : 0;
        if (source == 3)
            x = noise * .055;
        if (source == 4) {
            // Core restarts the decay, while all four partials keep their phase.
            const double time = elapsed++ / sr;
            x = std::exp(-6 * t) * (.4 * std::sin(691.15 * time) + .25 * std::sin(1035.47 * time) +
                                    .2 * std::sin(2070.94 * time) + .15 * std::sin(8283.76 * time));
        }
        return {x, x};
    }
    double tap(int i) const {
        return written < taps[i] ? 0 : ring[(pos + ring.size() - taps[i]) % ring.size()];
    }
    Stereo finish(Stereo x) {
        dc = blend(dc, x, 40 / sr);
        x = {std::tanh(2.5 * (x.left - dc.left)) * v[bo_vol] * .005,
             std::tanh(2.5 * (x.right - dc.right)) * v[bo_vol] * .005};
        h += k * (hpTarget - h);
        l += k * (lpTarget - l);
        w += k * (.01 * v[bo_space] - w);
        m += k * (v[bo_shape] - m);
        bass = blend(bass, x, h);
        filtered = blend(filtered, {x.left - bass.left, x.right - bass.right}, l);
        soft = blend(soft, filtered, l);
        ring[pos] = float(soft.mono());
        Stereo echo{.47 * tap(0) + .32 * tap(3) + .21 * tap(4), .47 * tap(1) + .32 * tap(2) + .21 * tap(5)};
        pos = (pos + 1) % ring.size();
        written = std::min(written + 1, ring.size());
        return blend(x, blend(soft, echo, .65 * w), m < 1e-6 ? 0 : m);
    }
    void configureReference(const LifeParameters& values, bool first) {
        if (kind == Module::BbdExciter && v[ex_src] != values[ex_src])
            resetReference();
        v = values;
        if (kind == Module::BbdExciter)
            period = int(std::round(sr * 60 / std::max(30., v[ex_bpm])));
        if (kind == Module::BbdOut) {
            hpTarget = 1 - std::exp(-tau * v[bo_hp] / sr);
            lpTarget = 1 - std::exp(-tau * v[bo_lp] / sr);
            if (first) {
                h = hpTarget;
                l = lpTarget;
                w = .01 * v[bo_space];
                m = v[bo_shape];
            }
        }
        if (kind != Module::BbdEngine)
            return;
        const int length = 64 << std::clamp(int(std::round(v[be_n])), 0, 5);
        target = std::clamp(v[be_hz], .5, 880.);
        if (first || length != count) {
            reset();
            clock = target;
        }
        count = length;
        tone = v[be_cut];
        rate = v[be_rate] / sr;
        depth = .01 * v[be_depth];
        feedback = v[be_fb];
        if (v[be_tail] > 0)
            feedback = std::copysign(std::pow(10., -3 / (target * v[be_tail])), feedback);
    }
    Stereo processLab(Stereo x) {
        if (kind == Module::BbdExciter)
            return excite();
        if (kind == Module::BbdOut)
            return finish(x);
        return transport || kind == Module::BbdEngine ? shift(x) : sculpt(x);
    }

public:
    bool heldGate = true;
    void prepare(double sampleRate) {
        sr = sampleRate;
        smooth = 1 - std::exp(-500 / sr);
        queue.resize(2048);
        prepareSpace();
        reset();
    }
    void reset() {
        head = filled = highCount = lowCount = 0;
        previous = held = memory = {};
        phase = oscillator = 0;
        notch = {};
        resetReference();
    }
    void configure(const RackParameters& p, bool first) {
        const auto& v = p.life;
        transport = p.type == Module::BbdCore;
        const int length = std::clamp(int(std::round(v[bb_stages] / 2)), 64, 2048);
        if (first || (transport && count != length))
            reset();
        kind = p.type;
        if (transport)
            count = length;
        wetTarget = p.on ? p.mix : 0;
        gainTarget = p.on ? std::pow(10., p.level / 20) : 1;
        target = 1000 * std::clamp(v[bb_clock], 1., 200.);
        if (first) {
            clock = target;
            wet = wetTarget;
            gain = gainTarget;
        }
        if (kind >= Module::BbdExciter) {
            configureReference(v, first);
        } else if (transport) {
            rate = tau * v[bb_rate] / sr;
            depth = .01 * std::clamp(v[bb_depth], 0., 85.);
            feedback = std::clamp(v[bb_feedback], -.9999, .9999);
            tone = v[bb_tone];
        } else {
            tuneBank(hp, highCount, v[fl_hs], v[fl_hp]);
            tuneBank(lp, lowCount, v[fl_ls], v[fl_lp]);
            notch.tune(v[fl_freq], sr, .5);
            amount = 1 - std::pow(10., v[fl_cut] / 20);
        }
    }
    Stereo next(Stereo x) {
        const auto y = processLab(x);
        wet += smooth * (wetTarget - wet);
        gain += smooth * (gainTarget - gain);
        const auto z = blend(x, y, wet);
        return {gain * z.left, gain * z.right};
    }
};
} // namespace anks
