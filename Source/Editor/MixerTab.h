#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"
#include "../Core/PatternManager.h"
#include "../Core/Parameters.h"
#include "ComponentFactory.h"

class MixerTab : public juce::Component,
                 public juce::Button::Listener,
                 public juce::Slider::Listener
{
public:
    MixerTab(Parameters& params, PatternManager& patternMgr);
    ~MixerTab() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

    void refresh();

private:
    Parameters& parameters;
    PatternManager& patternManager;

    // Global volume/pan
    std::unique_ptr<juce::Slider> masterVolumeSlider;
    std::unique_ptr<juce::Slider> masterPanSlider;
    std::unique_ptr<juce::Label> masterVolLabel;
    std::unique_ptr<juce::Label> masterPanLabel;

    // Per-hit controls
    std::unique_ptr<juce::Slider> hitVolumeSlider;
    std::unique_ptr<juce::Slider> hitPanSlider;
    std::unique_ptr<juce::Slider> hitVelocitySlider;
    std::unique_ptr<juce::Label> hitVolLabel;
    std::unique_ptr<juce::Label> hitPanLabel;
    std::unique_ptr<juce::Label> hitVelLabel;

    // Mute/Solo/FX Bypass
    std::unique_ptr<juce::ToggleButton> muteButton;
    std::unique_ptr<juce::ToggleButton> soloButton;
    std::unique_ptr<juce::ToggleButton> fxBypassButton;

    // Buttons
    std::unique_ptr<juce::TextButton> applyToAllButton;
    std::unique_ptr<juce::TextButton> resetMixerButton;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterVolAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterPanAttachment;

    void setupControls();
    void updateHitControls();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MixerTab)
};