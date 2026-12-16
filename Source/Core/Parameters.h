#pragma once

#include <JuceHeader.h>

// Parameter IDs
namespace ParamID
{
    // Pattern parameters
    constexpr const char* patternIndex     = "patternIndex";
    constexpr const char* patternLength    = "patternLength";
    constexpr const char* swingAmount      = "swingAmount";
    constexpr const char* noteNumber       = "noteNumber";
    constexpr const char* quantizeEnabled  = "quantizeEnabled";
    constexpr const char* correctNotes     = "correctNotes";

    // Sample parameters
    constexpr const char* sampleIndex      = "sampleIndex";
    constexpr const char* sampleStart      = "sampleStart";
    constexpr const char* sampleLength     = "sampleLength";
    constexpr const char* sampleReverse    = "sampleReverse";

    // Per-hit parameters (stored in pattern, exposed for automation)
    constexpr const char* hitVolume        = "hitVolume";
    constexpr const char* hitPan           = "hitPan";
    constexpr const char* hitPitch         = "hitPitch";
    constexpr const char* hitFine          = "hitFine";
    constexpr const char* hitVelocity      = "hitVelocity";
    constexpr const char* hitStart         = "hitStart";
    constexpr const char* hitLength        = "hitLength";
    constexpr const char* hitMute          = "hitMute";
    constexpr const char* hitSolo          = "hitSolo";

    // Master volume
    constexpr const char* masterVolume     = "masterVolume";
    constexpr const char* masterPan        = "masterPan";

    // Saturation
    constexpr const char* saturationEnabled = "saturationEnabled";
    constexpr const char* saturationDrive  = "saturationDrive";
    constexpr const char* saturationMix    = "saturationMix";
    constexpr const char* saturationType   = "saturationType";

    // Compressor
    constexpr const char* compThreshold    = "compThreshold";
    constexpr const char* compRatio        = "compRatio";
    constexpr const char* compAttack       = "compAttack";
    constexpr const char* compRelease      = "compRelease";
    constexpr const char* compKnee         = "compKnee";
    constexpr const char* compMakeup       = "compMakeup";
    constexpr const char* compMix          = "compMix";
    constexpr const char* compEnabled      = "compEnabled";

    // EQ
    constexpr const char* eqLowFreq        = "eqLowFreq";
    constexpr const char* eqLowGain        = "eqLowGain";
    constexpr const char* eqMidFreq        = "eqMidFreq";
    constexpr const char* eqMidGain        = "eqMidGain";
    constexpr const char* eqMidQ           = "eqMidQ";
    constexpr const char* eqHighFreq       = "eqHighFreq";
    constexpr const char* eqHighGain       = "eqHighGain";
    constexpr const char* eqEnabled        = "eqEnabled";

    // Presets
    constexpr const char* presetSelect     = "presetSelect";
}

// Parameter ranges and defaults
namespace ParamDefaults
{
    // Pattern
    constexpr int patternIndexMin = 0;
    constexpr int patternIndexMax = 127;
    constexpr int patternIndexDef = 0;

    constexpr float patternLengthMin = 1.0f;
    constexpr float patternLengthMax = 32.0f;
    constexpr float patternLengthDef = 16.0f;

    constexpr float swingMin = 0.0f;
    constexpr float swingMax = 1.0f;
    constexpr float swingDef = 0.0f;

    constexpr int noteNumberMin = 0;
    constexpr int noteNumberMax = 127;
    constexpr int noteNumberDef = 42; // F#1 - closed hi-hat

    // Sample
    constexpr int sampleIndexMin = 0;
    constexpr int sampleIndexMax = 127;
    constexpr int sampleIndexDef = 0;

    constexpr float sampleStartMin = 0.0f;
    constexpr float sampleStartMax = 1.0f;
    constexpr float sampleStartDef = 0.0f;

    constexpr float sampleLengthMin = 0.01f;
    constexpr float sampleLengthMax = 1.0f;
    constexpr float sampleLengthDef = 1.0f;

    // Master
    constexpr float masterVolumeMin = -60.0f;
    constexpr float masterVolumeMax = 12.0f;
    constexpr float masterVolumeDef = 0.0f;

    constexpr float masterPanMin = -1.0f;
    constexpr float masterPanMax = 1.0f;
    constexpr float masterPanDef = 0.0f;

    // Saturation
    constexpr bool saturationEnabledDef = true;

    constexpr float saturationDriveMin = 0.0f;
    constexpr float saturationDriveMax = 24.0f;
    constexpr float saturationDriveDef = 0.0f;

    constexpr float saturationMixMin = 0.0f;
    constexpr float saturationMixMax = 1.0f;
    constexpr float saturationMixDef = 0.5f;

    constexpr int saturationTypeMin = 0;
    constexpr int saturationTypeMax = 3;
    constexpr int saturationTypeDef = 0;

    // Compressor
    constexpr float compThresholdMin = -60.0f;
    constexpr float compThresholdMax = 0.0f;
    constexpr float compThresholdDef = -12.0f;

    constexpr float compRatioMin = 1.0f;
    constexpr float compRatioMax = 20.0f;
    constexpr float compRatioDef = 4.0f;

    constexpr float compAttackMin = 0.1f;
    constexpr float compAttackMax = 100.0f;
    constexpr float compAttackDef = 10.0f;

    constexpr float compReleaseMin = 10.0f;
    constexpr float compReleaseMax = 1000.0f;
    constexpr float compReleaseDef = 100.0f;

    constexpr float compKneeMin = 0.0f;
    constexpr float compKneeMax = 24.0f;
    constexpr float compKneeDef = 6.0f;

    constexpr float compMakeupMin = 0.0f;
    constexpr float compMakeupMax = 24.0f;
    constexpr float compMakeupDef = 0.0f;

    constexpr float compMixMin = 0.0f;
    constexpr float compMixMax = 1.0f;
    constexpr float compMixDef = 1.0f;

    // EQ
    constexpr float eqLowFreqMin = 20.0f;
    constexpr float eqLowFreqMax = 500.0f;
    constexpr float eqLowFreqDef = 100.0f;

    constexpr float eqLowGainMin = -24.0f;
    constexpr float eqLowGainMax = 24.0f;
    constexpr float eqLowGainDef = 0.0f;

    constexpr float eqMidFreqMin = 200.0f;
    constexpr float eqMidFreqMax = 8000.0f;
    constexpr float eqMidFreqDef = 2000.0f;

    constexpr float eqMidGainMin = -24.0f;
    constexpr float eqMidGainMax = 24.0f;
    constexpr float eqMidGainDef = 0.0f;

    constexpr float eqMidQMin = 0.1f;
    constexpr float eqMidQMax = 10.0f;
    constexpr float eqMidQDef = 1.0f;

    constexpr float eqHighFreqMin = 1000.0f;
    constexpr float eqHighFreqMax = 20000.0f;
    constexpr float eqHighFreqDef = 8000.0f;

    constexpr float eqHighGainMin = -24.0f;
    constexpr float eqHighGainMax = 24.0f;
    constexpr float eqHighGainDef = 0.0f;
}

class Parameters
{
public:
    Parameters(juce::AudioProcessor& processor);
    ~Parameters() = default;

    void initialize();

    juce::AudioProcessorValueTreeState apvts;

    // Parameter layout creation
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // Note name utilities
    static juce::String getNoteName(int midiNoteNumber);
    static int getMidiNoteFromName(const juce::String& noteName);

    // Parameter smoothing (for audio thread access)
    void prepareToPlay(double sampleRate);
    void reset();

    // Smoothed parameter access for audio thread
    float getSmoothedMasterVolume() const;
    float getSmoothedMasterPan() const;

private:
    // Smoothed values for audio thread
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedMasterVolume;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedMasterPan;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Parameters)
};