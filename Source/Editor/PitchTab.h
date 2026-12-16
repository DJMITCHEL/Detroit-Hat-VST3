#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"
#include "../Core/PatternManager.h"
#include "../Core/Parameters.h"
#include "ComponentFactory.h"

class PitchTab : public juce::Component,
                 public juce::Button::Listener,
                 public juce::Slider::Listener
{
public:
    PitchTab(Parameters& params, PatternManager& patternMgr);
    ~PitchTab() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

    void refresh();

private:
    Parameters& parameters;
    PatternManager& patternManager;

    // Global pitch controls
    std::unique_ptr<juce::Slider> globalPitchSlider;
    std::unique_ptr<juce::Slider> globalFineSlider;
    std::unique_ptr<juce::Label> pitchLabel;
    std::unique_ptr<juce::Label> fineLabel;

    // Per-hit pitch controls (for selected hits)
    std::unique_ptr<juce::Slider> hitPitchSlider;
    std::unique_ptr<juce::Slider> hitFineSlider;
    std::unique_ptr<juce::Label> hitPitchLabel;
    std::unique_ptr<juce::Label> hitFineLabel;

    // Buttons
    std::unique_ptr<juce::TextButton> applyToAllButton;
    std::unique_ptr<juce::TextButton> resetPitchButton;
    std::unique_ptr<juce::TextButton> randomizePitchButton;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> globalPitchAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> globalFineAttachment;

    void setupControls();
    void updateHitControls();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PitchTab)
};