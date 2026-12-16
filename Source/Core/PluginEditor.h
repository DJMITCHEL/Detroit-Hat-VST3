#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "Editor/TabBar.h"
#include "Editor/SamplesTab.h"
#include "Editor/MidiTab.h"
#include "Editor/PitchTab.h"
#include "Editor/MixerTab.h"
#include "Editor/MasterTab.h"
#include "Editor/LookAndFeel.h"

class DetroitHatAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    DetroitHatAudioProcessorEditor(DetroitHatAudioProcessor&);
    ~DetroitHatAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    DetroitHatAudioProcessor& processorRef;

    // Look and feel
    DetroitLookAndFeel lookAndFeel;

    // Tab bar
    std::unique_ptr<DetroitTabBar> tabBar;

    // Tabs
    std::unique_ptr<SamplesTab> samplesTab;
    std::unique_ptr<MidiTab> midiTab;
    std::unique_ptr<PitchTab> pitchTab;
    std::unique_ptr<MixerTab> mixerTab;
    std::unique_ptr<MasterTab> masterTab;

    // Logo/title
    std::unique_ptr<juce::Label> titleLabel;

    void setupTabs();
    void updateTabContent();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DetroitHatAudioProcessorEditor)
};