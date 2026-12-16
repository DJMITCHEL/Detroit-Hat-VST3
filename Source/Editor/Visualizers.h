#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"

class CompressorVisualizer : public juce::Component,
                             public juce::Timer
{
public:
    CompressorVisualizer();
    ~CompressorVisualizer() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

    void setCompressorData(float thresholdDb, float ratio, float attackMs, float releaseMs,
                           float kneeDb, float makeupDb, float grDb, float inDb, float outDb);

private:
    // Compressor parameters (for transfer curve)
    float threshold = -12.0f;
    float ratio = 4.0f;
    float kneeDb = 6.0f;
    float makeupDb = 0.0f;

    // Real-time data
    float currentGR = 0.0f;
    float currentIn = -60.0f;
    float currentOut = -60.0f;

    // Transfer curve points
    juce::Path transferCurve;
    juce::Path gridLines;

    void rebuildTransferCurve();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CompressorVisualizer)
};

class EQVisualizer : public juce::Component,
                     public juce::Timer
{
public:
    EQVisualizer();
    ~EQVisualizer() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

    void setEQData(float lowFreq, float lowGain, float midFreq, float midGain, float midQ,
                   float highFreq, float highGain, bool enabled);

private:
    float lowFreq = 100.0f, lowGain = 0.0f;
    float midFreq = 2000.0f, midGain = 0.0f, midQ = 1.0f;
    float highFreq = 8000.0f, highGain = 0.0f;
    bool enabled = true;

    juce::Path frequencyResponse;
    juce::Path gridLines;

    void rebuildFrequencyResponse();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EQVisualizer)
};

class WaveformVisualizer : public juce::Component
{
public:
    WaveformVisualizer();
    ~WaveformVisualizer() override = default;

    void paint(juce::Graphics&) override;
    void setWaveform(const juce::AudioBuffer<float>& buffer);

private:
    juce::AudioBuffer<float> waveformData;
    juce::Path waveformPath;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WaveformVisualizer)
};