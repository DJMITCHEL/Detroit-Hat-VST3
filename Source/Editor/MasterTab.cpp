#include "MasterTab.h"
#include "ComponentFactory.h"
#include "../Core/Parameters.h"

MasterTab::MasterTab(Parameters& params)
    : parameters(params)
{
    setupControls();

    addAndMakeVisible(*presetSelector);
    addAndMakeVisible(*savePresetButton);
    addAndMakeVisible(*deletePresetButton);
    addAndMakeVisible(*saturationEnabled);
    addAndMakeVisible(*saturationDriveSlider);
    addAndMakeVisible(*saturationMixSlider);
    addAndMakeVisible(*saturationTypeSelector);
    addAndMakeVisible(*satDriveLabel);
    addAndMakeVisible(*satMixLabel);
    addAndMakeVisible(*satTypeLabel);
    addAndMakeVisible(*compressorEnabled);
    addAndMakeVisible(*compThresholdSlider);
    addAndMakeVisible(*compRatioSlider);
    addAndMakeVisible(*compAttackSlider);
    addAndMakeVisible(*compReleaseSlider);
    addAndMakeVisible(*compKneeSlider);
    addAndMakeVisible(*compMakeupSlider);
    addAndMakeVisible(*compMixSlider);
    addAndMakeVisible(*compThreshLabel);
    addAndMakeVisible(*compRatioLabel);
    addAndMakeVisible(*compAttackLabel);
    addAndMakeVisible(*compReleaseLabel);
    addAndMakeVisible(*compKneeLabel);
    addAndMakeVisible(*compMakeupLabel);
    addAndMakeVisible(*compMixLabel);
    addAndMakeVisible(*compVisualizer);
    addAndMakeVisible(*eqEnabled);
    addAndMakeVisible(*eqLowFreqSlider);
    addAndMakeVisible(*eqLowGainSlider);
    addAndMakeVisible(*eqMidFreqSlider);
    addAndMakeVisible(*eqMidGainSlider);
    addAndMakeVisible(*eqMidQSlider);
    addAndMakeVisible(*eqHighFreqSlider);
    addAndMakeVisible(*eqHighGainSlider);
    addAndMakeVisible(*eqLowFreqLabel);
    addAndMakeVisible(*eqLowGainLabel);
    addAndMakeVisible(*eqMidFreqLabel);
    addAndMakeVisible(*eqMidGainLabel);
    addAndMakeVisible(*eqMidQLabel);
    addAndMakeVisible(*eqHighFreqLabel);
    addAndMakeVisible(*eqHighGainLabel);
    addAndMakeVisible(*eqVisualizer);

    // Timer for visualizer updates
    startTimerHz(30);

    refresh();
}

void MasterTab::setupControls()
{
    // Preset selector
    presetSelector = std::make_unique<juce::ComboBox>();
    presetSelector->addItemList(juce::StringArray { "Default", "Detroit Classic", "Trap Fast", "Drill Heavy", "Minimal", "Custom 1", "Custom 2", "Custom 3" }, 1);
    presetSelector->addListener(this);
    presetAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        parameters.apvts, ParamID::presetSelect, *presetSelector);

    savePresetButton = ComponentFactory::createTextButton("Save Preset", [this](juce::Button*) {
        // TODO: Show file dialog for custom preset name
    });

    deletePresetButton = ComponentFactory::createTextButton("Delete", [this](juce::Button*) {
        // TODO: Delete custom preset
    });

    // ===== SATURATION =====
    saturationEnabled = ComponentFactory::createToggleButton("Saturation");
    satEnabledAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        parameters.apvts, ParamID::saturationEnabled, *saturationEnabled);

    satDriveLabel = ComponentFactory::createLabel("Drive (dB)", juce::Justification::centredLeft);
    satDriveLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    saturationDriveSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    saturationDriveSlider->setRange(0.0, 24.0, 0.1);
    satDriveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::saturationDrive, *saturationDriveSlider);

    satMixLabel = ComponentFactory::createLabel("Mix", juce::Justification::centredLeft);
    satMixLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    saturationMixSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    saturationMixSlider->setRange(0.0, 1.0, 0.01);
    satMixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::saturationMix, *saturationMixSlider);

    satTypeLabel = ComponentFactory::createLabel("Type", juce::Justification::centredLeft);
    satTypeLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    saturationTypeSelector = std::make_unique<juce::ComboBox>();
    saturationTypeSelector->addItemList(juce::StringArray { "Soft Clip", "Tube", "Tape", "Hard Clip" }, 1);
    satTypeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        parameters.apvts, ParamID::saturationType, *saturationTypeSelector);

    // ===== COMPRESSOR =====
    compressorEnabled = ComponentFactory::createToggleButton("Compressor");
    compEnabledAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        parameters.apvts, ParamID::compEnabled, *compressorEnabled);

    compThreshLabel = ComponentFactory::createLabel("Threshold (dB)", juce::Justification::centredLeft);
    compThreshLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    compThresholdSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    compThresholdSlider->setRange(-60.0, 0.0, 0.1);
    compThreshAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::compThreshold, *compThresholdSlider);

    compRatioLabel = ComponentFactory::createLabel("Ratio", juce::Justification::centredLeft);
    compRatioLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    compRatioSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    compRatioSlider->setRange(1.0, 20.0, 0.1);
    compRatioAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::compRatio, *compRatioSlider);

    compAttackLabel = ComponentFactory::createLabel("Attack (ms)", juce::Justification::centredLeft);
    compAttackLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    compAttackSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    compAttackSlider->setRange(0.1, 100.0, 0.1);
    compAttackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::compAttack, *compAttackSlider);

    compReleaseLabel = ComponentFactory::createLabel("Release (ms)", juce::Justification::centredLeft);
    compReleaseLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    compReleaseSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    compReleaseSlider->setRange(10.0, 1000.0, 1.0);
    compReleaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::compRelease, *compReleaseSlider);

    compKneeLabel = ComponentFactory::createLabel("Knee (dB)", juce::Justification::centredLeft);
    compKneeLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    compKneeSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    compKneeSlider->setRange(0.0, 24.0, 0.1);
    compKneeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::compKnee, *compKneeSlider);

    compMakeupLabel = ComponentFactory::createLabel("Makeup (dB)", juce::Justification::centredLeft);
    compMakeupLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    compMakeupSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    compMakeupSlider->setRange(0.0, 24.0, 0.1);
    compMakeupAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::compMakeup, *compMakeupSlider);

    compMixLabel = ComponentFactory::createLabel("Mix", juce::Justification::centredLeft);
    compMixLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    compMixSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    compMixSlider->setRange(0.0, 1.0, 0.01);
    compMixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::compMix, *compMixSlider);

    // Compressor visualizer
    compVisualizer = std::make_unique<CompressorVisualizer>();

    // ===== EQ =====
    eqEnabled = ComponentFactory::createToggleButton("EQ");
    eqEnabledAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        parameters.apvts, ParamID::eqEnabled, *eqEnabled);

    eqLowFreqLabel = ComponentFactory::createLabel("Low Freq (Hz)", juce::Justification::centredLeft);
    eqLowFreqLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    eqLowFreqSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    eqLowFreqSlider->setRange(20.0, 500.0, 1.0);
    eqLowFreqAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::eqLowFreq, *eqLowFreqSlider);

    eqLowGainLabel = ComponentFactory::createLabel("Low Gain (dB)", juce::Justification::centredLeft);
    eqLowGainLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    eqLowGainSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    eqLowGainSlider->setRange(-24.0, 24.0, 0.1);
    eqLowGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::eqLowGain, *eqLowGainSlider);

    eqMidFreqLabel = ComponentFactory::createLabel("Mid Freq (Hz)", juce::Justification::centredLeft);
    eqMidFreqLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    eqMidFreqSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    eqMidFreqSlider->setRange(200.0, 8000.0, 1.0);
    eqMidFreqAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::eqMidFreq, *eqMidFreqSlider);

    eqMidGainLabel = ComponentFactory::createLabel("Mid Gain (dB)", juce::Justification::centredLeft);
    eqMidGainLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    eqMidGainSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    eqMidGainSlider->setRange(-24.0, 24.0, 0.1);
    eqMidGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::eqMidGain, *eqMidGainSlider);

    eqMidQLabel = ComponentFactory::createLabel("Mid Q", juce::Justification::centredLeft);
    eqMidQLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    eqMidQSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    eqMidQSlider->setRange(0.1, 10.0, 0.01);
    eqMidQAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::eqMidQ, *eqMidQSlider);

    eqHighFreqLabel = ComponentFactory::createLabel("High Freq (Hz)", juce::Justification::centredLeft);
    eqHighFreqLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    eqHighFreqSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    eqHighFreqSlider->setRange(1000.0, 20000.0, 1.0);
    eqHighFreqAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::eqHighFreq, *eqHighFreqSlider);

    eqHighGainLabel = ComponentFactory::createLabel("High Gain (dB)", juce::Justification::centredLeft);
    eqHighGainLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    eqHighGainSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    eqHighGainSlider->setRange(-24.0, 24.0, 0.1);
    eqHighGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::eqHighGain, *eqHighGainSlider);

    // EQ visualizer
    eqVisualizer = std::make_unique<EQVisualizer>();
}

void MasterTab::paint(juce::Graphics& g)
{
    g.fillAll(DetroitLookAndFeel::backgroundDark);

    // Draw sections
    auto bounds = getLocalBounds().reduced(12);
    auto presetArea = bounds.removeFromTop(40);
    auto satArea = bounds.removeFromTop(160);
    auto compArea = bounds.removeFromTop(200);
    auto eqArea = bounds;

    g.setColour(DetroitLookAndFeel::backgroundMedium);
    g.fillRoundedRectangle(presetArea.toFloat(), 6.0f);
    g.fillRoundedRectangle(satArea.toFloat(), 6.0f);
    g.fillRoundedRectangle(compArea.toFloat(), 6.0f);
    g.fillRoundedRectangle(eqArea.toFloat(), 6.0f);

    g.setColour(DetroitLookAndFeel::accentYellow);
    g.drawRoundedRectangle(presetArea.toFloat(), 6.0f, 1.0f);
    g.drawRoundedRectangle(satArea.toFloat(), 6.0f, 1.0f);
    g.drawRoundedRectangle(compArea.toFloat(), 6.0f, 1.0f);
    g.drawRoundedRectangle(eqArea.toFloat(), 6.0f, 1.0f);
}

void MasterTab::resized()
{
    auto bounds = getLocalBounds().reduced(12);
    auto presetArea = bounds.removeFromTop(40).reduced(8);
    auto satArea = bounds.removeFromTop(160).reduced(8);
    auto compArea = bounds.removeFromTop(200).reduced(8);
    auto eqArea = bounds.reduced(8);

    // Preset area
    presetSelector->setBounds(presetArea.removeFromLeft(presetArea.getWidth() / 2 - 4));
    savePresetButton->setBounds(presetArea.removeFromLeft(presetArea.getWidth() / 2 - 4));
    deletePresetButton->setBounds(presetArea);

    // Saturation
    int y = 8;
    int labelH = 18;
    int sliderH = 24;
    int gap = 6;
    int rowH = labelH + sliderH + gap;

    saturationEnabled->setBounds(satArea.removeFromTop(28));

    satDriveLabel->setBounds(satArea.removeFromTop(labelH).withTrimmedTop(y));
    y += labelH + gap;
    saturationDriveSlider->setBounds(satArea.removeFromTop(sliderH));
    y += sliderH + gap;

    satMixLabel->setBounds(satArea.removeFromTop(labelH));
    y += labelH + gap;
    saturationMixSlider->setBounds(satArea.removeFromTop(sliderH));
    y += sliderH + gap;

    satTypeLabel->setBounds(satArea.removeFromTop(labelH));
    y += labelH + gap;
    saturationTypeSelector->setBounds(satArea.removeFromTop(sliderH));

    // Compressor
    y = 8;
    compressorEnabled->setBounds(compArea.removeFromTop(28));

    compThreshLabel->setBounds(compArea.removeFromTop(labelH).withTrimmedTop(y));
    y += labelH + gap;
    compThresholdSlider->setBounds(compArea.removeFromTop(sliderH));
    y += sliderH + gap;

    compRatioLabel->setBounds(compArea.removeFromTop(labelH));
    y += labelH + gap;
    compRatioSlider->setBounds(compArea.removeFromTop(sliderH));
    y += sliderH + gap;

    compAttackLabel->setBounds(compArea.removeFromTop(labelH));
    y += labelH + gap;
    compAttackSlider->setBounds(compArea.removeFromTop(sliderH));
    y += sliderH + gap;

    compReleaseLabel->setBounds(compArea.removeFromTop(labelH));
    y += labelH + gap;
    compReleaseSlider->setBounds(compArea.removeFromTop(sliderH));
    y += sliderH + gap;

    compKneeLabel->setBounds(compArea.removeFromTop(labelH));
    y += labelH + gap;
    compKneeSlider->setBounds(compArea.removeFromTop(sliderH));
    y += sliderH + gap;

    compMakeupLabel->setBounds(compArea.removeFromTop(labelH));
    y += labelH + gap;
    compMakeupSlider->setBounds(compArea.removeFromTop(sliderH));
    y += sliderH + gap;

    compMixLabel->setBounds(compArea.removeFromTop(labelH));
    y += labelH + gap;
    compMixSlider->setBounds(compArea.removeFromTop(sliderH));
    y += sliderH + gap + 8;

    // Compressor visualizer
    compVisualizer->setBounds(compArea);

    // EQ
    y = 8;
    eqEnabled->setBounds(eqArea.removeFromTop(28));

    eqLowFreqLabel->setBounds(eqArea.removeFromTop(labelH).withTrimmedTop(y));
    y += labelH + gap;
    eqLowFreqSlider->setBounds(eqArea.removeFromTop(sliderH));
    y += sliderH + gap;

    eqLowGainLabel->setBounds(eqArea.removeFromTop(labelH));
    y += labelH + gap;
    eqLowGainSlider->setBounds(eqArea.removeFromTop(sliderH));
    y += sliderH + gap;

    eqMidFreqLabel->setBounds(eqArea.removeFromTop(labelH));
    y += labelH + gap;
    eqMidFreqSlider->setBounds(eqArea.removeFromTop(sliderH));
    y += sliderH + gap;

    eqMidGainLabel->setBounds(eqArea.removeFromTop(labelH));
    y += labelH + gap;
    eqMidGainSlider->setBounds(eqArea.removeFromTop(sliderH));
    y += sliderH + gap;

    eqMidQLabel->setBounds(eqArea.removeFromTop(labelH));
    y += labelH + gap;
    eqMidQSlider->setBounds(eqArea.removeFromTop(sliderH));
    y += sliderH + gap;

    eqHighFreqLabel->setBounds(eqArea.removeFromTop(labelH));
    y += labelH + gap;
    eqHighFreqSlider->setBounds(eqArea.removeFromTop(sliderH));
    y += sliderH + gap;

    eqHighGainLabel->setBounds(eqArea.removeFromTop(labelH));
    y += labelH + gap;
    eqHighGainSlider->setBounds(eqArea.removeFromTop(sliderH));
    y += sliderH + gap + 8;

    // EQ visualizer
    eqVisualizer->setBounds(eqArea);
}

void MasterTab::buttonClicked(juce::Button* button)
{
    // Handled by lambdas
}

void MasterTab::comboBoxChanged(juce::ComboBox* comboBox)
{
    if (comboBox == presetSelector.get())
    {
        applyPreset(comboBox->getSelectedItemIndex());
    }
}

void MasterTab::sliderValueChanged(juce::Slider* slider)
{
    // Attachments handle parameter updates
}

void MasterTab::refresh()
{
    updateVisualizers();
}

void MasterTab::updateVisualizers()
{
    // Visualizers update on timer callback
}

void MasterTab::applyPreset(int presetIndex)
{
    switch (presetIndex)
    {
        case 1: // Detroit Classic
            parameters.apvts.getParameter(ParamID::saturationDrive)->setValueNotifyingHost(6.0f / 24.0f);
            parameters.apvts.getParameter(ParamID::saturationMix)->setValueNotifyingHost(0.4f);
            parameters.apvts.getParameter(ParamID::saturationType)->setValueNotifyingHost(1.0f / 3.0f); // Tube
            parameters.apvts.getParameter(ParamID::compThreshold)->setValueNotifyingHost((-12.0f + 60.0f) / 60.0f);
            parameters.apvts.getParameter(ParamID::compRatio)->setValueNotifyingHost((4.0f - 1.0f) / 19.0f);
            parameters.apvts.getParameter(ParamID::compAttack)->setValueNotifyingHost(10.0f / 100.0f);
            parameters.apvts.getParameter(ParamID::compRelease)->setValueNotifyingHost(100.0f / 1000.0f);
            parameters.apvts.getParameter(ParamID::eqLowFreq)->setValueNotifyingHost(100.0f / 500.0f);
            parameters.apvts.getParameter(ParamID::eqLowGain)->setValueNotifyingHost((3.0f + 24.0f) / 48.0f);
            parameters.apvts.getParameter(ParamID::eqHighFreq)->setValueNotifyingHost(8000.0f / 20000.0f);
            parameters.apvts.getParameter(ParamID::eqHighGain)->setValueNotifyingHost((2.0f + 24.0f) / 48.0f);
            break;

        case 2: // Trap Fast
            parameters.apvts.getParameter(ParamID::saturationDrive)->setValueNotifyingHost(12.0f / 24.0f);
            parameters.apvts.getParameter(ParamID::saturationMix)->setValueNotifyingHost(0.5f);
            parameters.apvts.getParameter(ParamID::saturationType)->setValueNotifyingHost(0.0f); // Soft Clip
            parameters.apvts.getParameter(ParamID::compThreshold)->setValueNotifyingHost((-8.0f + 60.0f) / 60.0f);
            parameters.apvts.getParameter(ParamID::compRatio)->setValueNotifyingHost((6.0f - 1.0f) / 19.0f);
            parameters.apvts.getParameter(ParamID::compAttack)->setValueNotifyingHost(1.0f / 100.0f);
            parameters.apvts.getParameter(ParamID::compRelease)->setValueNotifyingHost(50.0f / 1000.0f);
            break;

        case 3: // Drill Heavy
            parameters.apvts.getParameter(ParamID::saturationDrive)->setValueNotifyingHost(18.0f / 24.0f);
            parameters.apvts.getParameter(ParamID::saturationMix)->setValueNotifyingHost(0.6f);
            parameters.apvts.getParameter(ParamID::saturationType)->setValueNotifyingHost(3.0f / 3.0f); // Hard Clip
            parameters.apvts.getParameter(ParamID::compThreshold)->setValueNotifyingHost((-6.0f + 60.0f) / 60.0f);
            parameters.apvts.getParameter(ParamID::compRatio)->setValueNotifyingHost((10.0f - 1.0f) / 19.0f);
            parameters.apvts.getParameter(ParamID::compAttack)->setValueNotifyingHost(0.5f / 100.0f);
            parameters.apvts.getParameter(ParamID::compRelease)->setValueNotifyingHost(200.0f / 1000.0f);
            parameters.apvts.getParameter(ParamID::eqLowGain)->setValueNotifyingHost((-6.0f + 24.0f) / 48.0f);
            parameters.apvts.getParameter(ParamID::eqHighGain)->setValueNotifyingHost((6.0f + 24.0f) / 48.0f);
            break;

        case 4: // Minimal
            parameters.apvts.getParameter(ParamID::saturationDrive)->setValueNotifyingHost(0.0f);
            parameters.apvts.getParameter(ParamID::saturationMix)->setValueNotifyingHost(0.0f);
            parameters.apvts.getParameter(ParamID::compEnabled)->setValueNotifyingHost(0.0f);
            parameters.apvts.getParameter(ParamID::eqEnabled)->setValueNotifyingHost(0.0f);
            break;
    }
}

void MasterTab::timerCallback()
{
    // Update visualizers - they'll read from audio processor
    // This is a placeholder - actual implementation would get data from audio engine
    repaint();
}