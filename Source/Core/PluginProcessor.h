#pragma once

#include <JuceHeader.h>
#include "AudioEngine.h"
#include "PatternManager.h"
#include "SampleManager.h"
#include "Parameters.h"
#include "StateManager.h"

class DetroitHatAudioProcessor  : public juce::AudioProcessor
{
public:
    DetroitHatAudioProcessor();
    ~DetroitHatAudioProcessor() override;

    // AudioProcessor overrides
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return true; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int index) override {}
    const juce::String getProgramName (int index) override { return {}; }
    void changeProgramName (int index, const juce::String& newName) override {}

    // State management
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Parameter access
    juce::AudioProcessorValueTreeState& getAPVTS() { return parameters.apvts; }
    Parameters& getParameters() { return parameters; }
    PatternManager& getPatternManager() { return patternManager; }
    SampleManager& getSampleManager() { return sampleManager; }
    AudioEngine& getAudioEngine() { return audioEngine; }
    StateManager& getStateManager() { return stateManager; }

    // Transport sync
    void setPlayHead (juce::AudioPlayHead* playHead) override;

private:
    Parameters parameters;
    PatternManager patternManager;
    SampleManager sampleManager;
    AudioEngine audioEngine;
    StateManager stateManager;

    juce::AudioPlayHead* currentPlayHead = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DetroitHatAudioProcessor)
};