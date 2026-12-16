#include "Parameters.h"

Parameters::Parameters(juce::AudioProcessor& processor)
    : apvts(processor, nullptr, "PARAMETERS", createParameterLayout())
{
}

void Parameters::initialize()
{
    // Parameters are automatically initialized by APVTS with their default values
    // This can be used for any post-initialization setup if needed
}

juce::AudioProcessorValueTreeState::ParameterLayout Parameters::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // ===== PATTERN PARAMETERS =====
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        ParamID::patternIndex,
        "Pattern",
        ParamDefaults::patternIndexMin,
        ParamDefaults::patternIndexMax,
        ParamDefaults::patternIndexDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::patternLength,
        "Pattern Length",
        juce::NormalisableRange<float>(ParamDefaults::patternLengthMin, ParamDefaults::patternLengthMax, 1.0f),
        ParamDefaults::patternLengthDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::swingAmount,
        "Swing",
        juce::NormalisableRange<float>(ParamDefaults::swingMin, ParamDefaults::swingMax, 0.01f),
        ParamDefaults::swingDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        ParamID::noteNumber,
        "Hi-Hat Note",
        ParamDefaults::noteNumberMin,
        ParamDefaults::noteNumberMax,
        ParamDefaults::noteNumberDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        ParamID::quantizeEnabled,
        "Quantize",
        false
    ));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        ParamID::correctNotes,
        "Correct Notes",
        false
    ));

    // ===== SAMPLE PARAMETERS =====
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        ParamID::sampleIndex,
        "Sample",
        ParamDefaults::sampleIndexMin,
        ParamDefaults::sampleIndexMax,
        ParamDefaults::sampleIndexDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::sampleStart,
        "Sample Start",
        juce::NormalisableRange<float>(ParamDefaults::sampleStartMin, ParamDefaults::sampleStartMax, 0.001f),
        ParamDefaults::sampleStartDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::sampleLength,
        "Sample Length",
        juce::NormalisableRange<float>(ParamDefaults::sampleLengthMin, ParamDefaults::sampleLengthMax, 0.001f),
        ParamDefaults::sampleLengthDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        ParamID::sampleReverse,
        "Reverse Sample",
        false
    ));

    // ===== MASTER PARAMETERS =====
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::masterVolume,
        "Master Volume",
        juce::NormalisableRange<float>(ParamDefaults::masterVolumeMin, ParamDefaults::masterVolumeMax, 0.1f, 0.5f),
        ParamDefaults::masterVolumeDef,
        juce::AudioParameterFloatAttributes().withLabel("dB")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::masterPan,
        "Master Pan",
        juce::NormalisableRange<float>(ParamDefaults::masterPanMin, ParamDefaults::masterPanMax, 0.01f),
        ParamDefaults::masterPanDef
    ));

    // ===== SATURATION PARAMETERS =====
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        ParamID::saturationEnabled,
        "Saturation Enabled",
        ParamDefaults::saturationEnabledDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::saturationDrive,
        "Saturation Drive",
        juce::NormalisableRange<float>(ParamDefaults::saturationDriveMin, ParamDefaults::saturationDriveMax, 0.1f),
        ParamDefaults::saturationDriveDef,
        juce::AudioParameterFloatAttributes().withLabel("dB")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::saturationMix,
        "Saturation Mix",
        juce::NormalisableRange<float>(ParamDefaults::saturationMixMin, ParamDefaults::saturationMixMax, 0.01f),
        ParamDefaults::saturationMixDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        ParamID::saturationType,
        "Saturation Type",
        juce::StringArray { "Soft Clip", "Tube", "Tape", "Hard Clip" },
        ParamDefaults::saturationTypeDef
    ));

    // ===== COMPRESSOR PARAMETERS =====
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::compThreshold,
        "Compressor Threshold",
        juce::NormalisableRange<float>(ParamDefaults::compThresholdMin, ParamDefaults::compThresholdMax, 0.1f),
        ParamDefaults::compThresholdDef,
        juce::AudioParameterFloatAttributes().withLabel("dB")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::compRatio,
        "Compressor Ratio",
        juce::NormalisableRange<float>(ParamDefaults::compRatioMin, ParamDefaults::compRatioMax, 0.1f),
        ParamDefaults::compRatioDef,
        juce::AudioParameterFloatAttributes().withLabel(":1")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::compAttack,
        "Compressor Attack",
        juce::NormalisableRange<float>(ParamDefaults::compAttackMin, ParamDefaults::compAttackMax, 0.1f, 0.3f),
        ParamDefaults::compAttackDef,
        juce::AudioParameterFloatAttributes().withLabel("ms")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::compRelease,
        "Compressor Release",
        juce::NormalisableRange<float>(ParamDefaults::compReleaseMin, ParamDefaults::compReleaseMax, 1.0f, 0.3f),
        ParamDefaults::compReleaseDef,
        juce::AudioParameterFloatAttributes().withLabel("ms")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::compKnee,
        "Compressor Knee",
        juce::NormalisableRange<float>(ParamDefaults::compKneeMin, ParamDefaults::compKneeMax, 0.1f),
        ParamDefaults::compKneeDef,
        juce::AudioParameterFloatAttributes().withLabel("dB")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::compMakeup,
        "Compressor Makeup",
        juce::NormalisableRange<float>(ParamDefaults::compMakeupMin, ParamDefaults::compMakeupMax, 0.1f),
        ParamDefaults::compMakeupDef,
        juce::AudioParameterFloatAttributes().withLabel("dB")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::compMix,
        "Compressor Mix",
        juce::NormalisableRange<float>(ParamDefaults::compMixMin, ParamDefaults::compMixMax, 0.01f),
        ParamDefaults::compMixDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        ParamID::compEnabled,
        "Compressor Enabled",
        true
    ));

    // ===== EQ PARAMETERS =====
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::eqLowFreq,
        "EQ Low Freq",
        juce::NormalisableRange<float>(ParamDefaults::eqLowFreqMin, ParamDefaults::eqLowFreqMax, 1.0f, 0.3f),
        ParamDefaults::eqLowFreqDef,
        juce::AudioParameterFloatAttributes().withLabel("Hz")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::eqLowGain,
        "EQ Low Gain",
        juce::NormalisableRange<float>(ParamDefaults::eqLowGainMin, ParamDefaults::eqLowGainMax, 0.1f),
        ParamDefaults::eqLowGainDef,
        juce::AudioParameterFloatAttributes().withLabel("dB")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::eqMidFreq,
        "EQ Mid Freq",
        juce::NormalisableRange<float>(ParamDefaults::eqMidFreqMin, ParamDefaults::eqMidFreqMax, 1.0f, 0.3f),
        ParamDefaults::eqMidFreqDef,
        juce::AudioParameterFloatAttributes().withLabel("Hz")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::eqMidGain,
        "EQ Mid Gain",
        juce::NormalisableRange<float>(ParamDefaults::eqMidGainMin, ParamDefaults::eqMidGainMax, 0.1f),
        ParamDefaults::eqMidGainDef,
        juce::AudioParameterFloatAttributes().withLabel("dB")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::eqMidQ,
        "EQ Mid Q",
        juce::NormalisableRange<float>(ParamDefaults::eqMidQMin, ParamDefaults::eqMidQMax, 0.01f, 0.3f),
        ParamDefaults::eqMidQDef
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::eqHighFreq,
        "EQ High Freq",
        juce::NormalisableRange<float>(ParamDefaults::eqHighFreqMin, ParamDefaults::eqHighFreqMax, 1.0f, 0.3f),
        ParamDefaults::eqHighFreqDef,
        juce::AudioParameterFloatAttributes().withLabel("Hz")
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamID::eqHighGain,
        "EQ High Gain",
        juce::NormalisableRange<float>(ParamDefaults::eqHighGainMin, ParamDefaults::eqHighGainMax, 0.1f),
        ParamDefaults::eqHighGainDef,
        juce::AudioParameterFloatAttributes().withLabel("dB")
    ));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        ParamID::eqEnabled,
        "EQ Enabled",
        true
    ));

    // ===== PRESET PARAMETER =====
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        ParamID::presetSelect,
        "Preset",
        juce::StringArray { "Default", "Detroit Classic", "Trap Fast", "Drill Heavy", "Minimal", "Custom 1", "Custom 2", "Custom 3" },
        0
    ));

    return { params.begin(), params.end() };
}

juce::String Parameters::getNoteName(int midiNoteNumber)
{
    static const juce::String noteNames[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };

    if (midiNoteNumber < 0 || midiNoteNumber > 127)
        return "---";

    int octave = (midiNoteNumber / 12) - 1;
    int note = midiNoteNumber % 12;

    return noteNames[note] + juce::String(octave);
}

int Parameters::getMidiNoteFromName(const juce::String& noteName)
{
    if (noteName.isEmpty() || noteName.length() < 2)
        return 60; // Default to middle C

    juce::String note = noteName.substring(0, noteName.length() - 1).toUpperCase();
    juce::String octaveStr = noteName.substring(noteName.length() - 1);

    static const juce::String noteNames[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };

    int noteIndex = -1;
    for (int i = 0; i < 12; ++i)
    {
        if (noteNames[i] == note)
        {
            noteIndex = i;
            break;
        }
    }

    if (noteIndex == -1)
        return 60;

    int octave = octaveStr.getIntValue();
    return (octave + 1) * 12 + noteIndex;
}

void Parameters::prepareToPlay(double sampleRate)
{
    smoothedMasterVolume.reset(sampleRate, 0.05);
    smoothedMasterPan.reset(sampleRate, 0.05);

    // Initialize with current values
    smoothedMasterVolume.setCurrentAndTargetValue(
        juce::Decibels::decibelsToGain(apvts.getRawParameterValue(ParamID::masterVolume)->load())
    );
    smoothedMasterPan.setCurrentAndTargetValue(
        apvts.getRawParameterValue(ParamID::masterPan)->load()
    );
}

void Parameters::reset()
{
    smoothedMasterVolume.reset(44100.0, 0.05);
    smoothedMasterPan.reset(44100.0, 0.05);
}

float Parameters::getSmoothedMasterVolume() const
{
    return smoothedMasterVolume.getNextValue();
}

float Parameters::getSmoothedMasterPan() const
{
    return smoothedMasterPan.getNextValue();
}