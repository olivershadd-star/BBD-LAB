#include "Engine.h"
#include <stdexcept>
#include <memory>
using namespace anks;
static void check(bool ok) {
    if (!ok)
        throw std::runtime_error("BBD LAB regression");
}
static double response(double hz, int stages) {
    RackParameters p;
    p.type = Module::FilterLab;
    p.mix = 1;
    p.on = true;
    p.life[fl_hp] = 200;
    p.life[fl_hs] = stages;
    BbdLab f;
    f.prepare(48000);
    f.configure(p, true);
    double energy = 0;
    for (int i = 0; i < 48000; ++i) {
        auto y = f.next({std::sin(6.283185307 * hz * i / 48000), 0});
        check(y.right == 0);
        if (i >= 24000)
            energy += y.left * y.left;
    }
    return energy;
}
static void transport(double sr) {
    StereoRackModule rack;
    rack.prepare(sr);
    RackParameters p;
    p.type = Module::BbdCore;
    p.on = true;
    p.mix = 1;
    rack.configure(p, 440, 120, 0, true);
    int first = -1;
    for (int i = 0; i < sr; ++i) {
        auto y = rack.next({i < sr * .003 ? .5 : 0, 0});
        check(y.right == 0 && std::isfinite(y.left));
        if (first < 0 && y.left > 0)
            first = i;
    }
    check(std::abs(first / sr - .064) < .0002);
    p.life[bb_depth] = 85;
    p.life[bb_feedback] = -.9999;
    p.life[bb_clock] = 200;
    rack.configure(p, 440, 120, 0);
    for (int i = 0; i < sr; ++i)
        check(std::abs(rack.next({.25, 0}).left) <= 1.001);
}
// Fixed samples from Line.tick v0.1.4 with the Pincee preset and a second hit at 90 BPM.
static void referenceChain() {
    auto slots = std::make_unique<std::array<StereoRackModule, 3>>();
    int types[] = {Module::BbdExciter, Module::BbdEngine, Module::BbdOut};
    for (size_t j = 0; j < 3; ++j) {
        RackParameters p;
        p.type = types[j];
        p.mix = 1;
        p.life[be_fb] = .975;
        auto& slot = (*slots)[j];
        slot.prepare(48000);
        slot.configure(p, 440, 120, 0, true);
        slot.setGate(true);
    }
    const int indices[] = {438, 510, 31824, 32100, 32439};
    const double expected[] = {.01784995161013628, .017510688537826, .00011833038416584,
                               .007901783623322464, .14564089032877522};
    int j = 0;
    for (int i = 0; i <= 32439; ++i) {
        Stereo y{};
        for (auto& slot : *slots)
            y = slot.next(y);
        if (i == indices[j]) {
            check(std::abs(y.left - expected[j]) < 1e-7 && y.left == y.right);
            ++j;
        }
    }
}
static void referenceChord() {
    BbdLab exciter;
    exciter.prepare(48000);
    RackParameters p;
    p.type = Module::BbdExciter;
    p.mix = 1;
    p.life[ex_src] = 4;
    p.life[ex_bpm] = 60;
    exciter.configure(p, true);
    for (int i = 0; i < 48001; ++i)
        exciter.next({});
    check(std::abs(exciter.next({}).left + .2901981666323494) < 1e-8);
}
int main() {
    referenceChord();
    referenceChain();
    for (auto sr : {44100, 48000, 96000})
        transport(sr);
    check(response(50, 4) < response(50, 1) * .001);
    check(response(1000, 4) > 11000);
}
