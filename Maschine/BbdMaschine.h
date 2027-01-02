#pragma once
// MODULAR BBD pour la Maschine+ : toute la suite BBD dans un seul effet, 40 potards en 5 pages.
#include <array>
#include "BbdSuite.h"
#include "KnobBoard.h"

namespace bbd {

// L'ordre est celui des potards et de la sauvegarde : ajouter a la fin seulement.
enum Field {
    fRecipe,
    fMix,
    fOutput,
    fSpeed,
    fPath,
    fInput,
    fHeat,
    fSpace,
    fModeA,
    fPitchA,
    fStagesA,
    fBackA,
    fTailA,
    fToneA,
    fRateA,
    fDepthA,
    fModeB,
    fPitchB,
    fStagesB,
    fBackB,
    fTailB,
    fToneB,
    fRateB,
    fDepthB,
    fStrike,
    fRhythm,
    fPattern,
    fStrikeLevel,
    fSoundLevel,
    fSine,
    fNoise,
    fStart,
    fHigh,
    fHighSlope,
    fLow,
    fLowSlope,
    fNotch,
    fNotchDb,
    fPlace,
    fSpaceTone,
    knobCount,
    // Reglages sans potard propre : « Hauteur » montre la note ou l'horloge, selon le mode de la ligne.
    fClockA = knobCount,
    fClockB,
    fieldCount
};
inline constexpr int recipeCount = 8;

class Processor final : public board::Processor {
public:
    Processor();
    void prepareToPlay(double rate, int block) override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    double getTailLengthSeconds() const override { return 30.; }
    float value(int field) const { return values[size_t(field)].load(); }
    void put(int field, float v) { values[size_t(field)] = v; }
    void recall(int recipe);
    Settings read() const;
    bool resting() const { return asleep; }

private:
    board::Line lineOf(int field);
    int roleOf(int field) const;
    std::array<std::atomic<float>, fieldCount> values;
    Suite suite;
    double rate = 44100;
    int silent = 0;
    bool asleep = false;
};

} // namespace bbd
