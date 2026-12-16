#pragma once

#include <JuceHeader.h>
#include "Parameters.h"
#include "PatternManager.h"
#include "SampleManager.h"

class StateManager
{
public:
    StateManager(juce::AudioProcessor& processor, Parameters& params,
                 PatternManager& patternMgr, SampleManager& sampleMgr);
    ~StateManager() = default;

    void saveState(juce::MemoryBlock& destData);
    void loadState(const void* data, int sizeInBytes);

    // Preset management
    void savePreset(const juce::File& file);
    void loadPreset(const juce::File& file);
    void saveUserPreset(const juce::String& name);
    void loadUserPreset(const juce::String& name);
    juce::StringArray getUserPresetNames() const;
    void deleteUserPreset(const juce::String& name);

    // Get preset directory
    juce::File getPresetDirectory() const;

private:
    juce::AudioProcessor& processor;
    Parameters& parameters;
    PatternManager& patternManager;
    SampleManager& sampleManager;

    juce::File presetDirectory;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StateManager)
};