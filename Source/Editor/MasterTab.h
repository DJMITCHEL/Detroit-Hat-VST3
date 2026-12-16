#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"
#include "../Core/Parameters.h"
#include "ComponentFactory.h"
#include "Visualizers.h"

class MasterTab : public juce::Component,
                  public juce::Button::Listener,
                  public juce::ComboBox::Listener,
                  public juce::Slider::Listener
{
public:
    MasterTab(Parameters& params);
    ~MasterTab() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void comboBoxChanged(juce::ComboBox* comboBox) override;
    void sliderValueChanged(juce::Slider* slider) override;

    void refresh();

private:
    Parameters& parameters;

    // Preset selector
    std::unique_ptr<juce::ComboBox> presetSelector;
    std::unique_ptr<juce::TextButton> savePresetButton;
    std::unique_ptr<juce::TextButton> deletePresetButton;

    // Saturation
    std::unique_ptr<juce::ToggleButton> saturationEnabled;
    std::unique_ptr<juce::Slider> saturationDriveSlider;
    std::unique_ptr<juce::Slider> saturationMixSlider;
    std::unique_ptr<juce::ComboBox> saturationTypeSelector;
    std::unique_ptr<juce::Label> satDriveLabel, satMixLabel, satTypeLabel;

    // Compressor
    std::unique_ptr<juce::ToggleButton> compressorEnabled;
    std::unique_ptr<juce::Slider> compThresholdSlider;
    std::unique_ptr<juce::Slider> compRatioSlider;
    std::unique_ptr<juce::Slider> compAttackSlider;
    std::unique_ptr<juce::Slider> compReleaseSlider;
    std::unique_ptr<juce::Slider> compKneeSlider;
    std::unique_ptr<juce::Slider> compMakeupSlider;
    std::unique_ptr<juce::Slider> compMixSlider;
    std::unique_ptr<juce::Label> compThreshLabel, compRatioLabel, compAttackLabel;
    std::unique_ptr<juce::Label> compReleaseLabel, compKneeLabel, compMakeupLabel, compMixLabel;

    // Compressor visualizer
    std::unique_ptr<CompressorVisualizer> compVisualizer;

    // EQ
    std::unique_ptr<juce::ToggleButton> eqEnabled;
    std::unique_ptr<juce::Slider> eqLowFreqSlider;
    std::unique_ptr<juce::Slider> eqLowGainSlider;
    std::unique_ptr<juce::Slider> eqMidFreqSlider;
    std::unique_ptr<juce::Slider> eqMidGainSlider;
    std::unique_ptr<juce::Slider> eqMidQSlider;
    std::unique_ptr<juce::Slider> eqHighFreqSlider;
    std::unique_ptr<juce::Slider> eqHighGainSlider;
    std::unique_ptr<juce::Label> eqLowFreqLabel, eqLowGainLabel, eqMidFreqLabel;
    std::unique_ptr<juce::Label> eqMidGainLabel, eqMidQLabel, eqHighFreqLabel, eqHighGainLabel;

    // EQ visualizer
    std::unique_ptr<EQVisualizer> eqVisualizer;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> presetAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> satEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> satDriveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> satMixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> satTypeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> compEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> compThreshAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> compRatioAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> compAttackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> compReleaseAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> compKneeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> compMakeupAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> compMixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> eqEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> eqLowFreqAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> eqLowGainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> eqMidFreqAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> eqMidGainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> eqMidQAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> eqHighFreqAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> eqHighGainAttachment;

    void setupControls();
    void updateVisualizers();
    void applyPreset(int presetIndex);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MasterTab)
};