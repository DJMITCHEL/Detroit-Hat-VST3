#include "MixerTab.h"
#include "ComponentFactory.h"
#include "../Core/PatternManager.h"
#include "../Core/Parameters.h"

MixerTab::MixerTab(Parameters& params, PatternManager& patternMgr)
    : parameters(params), patternManager(patternMgr)
{
    setupControls();

    // Listen for pattern changes
    patternManager.onPatternChanged = [this]() {
        juce::MessageManager::callAsync([this]() { refresh(); });
    };
    patternManager.onCurrentPatternChanged = [this](int) {
        juce::MessageManager::callAsync([this]() { updateHitControls(); });
    };

    addAndMakeVisible(*masterVolumeSlider);
    addAndMakeVisible(*masterPanSlider);
    addAndMakeVisible(*masterVolLabel);
    addAndMakeVisible(*masterPanLabel);
    addAndMakeVisible(*hitVolumeSlider);
    addAndMakeVisible(*hitPanSlider);
    addAndMakeVisible(*hitVelocitySlider);
    addAndMakeVisible(*hitVolLabel);
    addAndMakeVisible(*hitPanLabel);
    addAndMakeVisible(*hitVelLabel);
    addAndMakeVisible(*muteButton);
    addAndMakeVisible(*soloButton);
    addAndMakeVisible(*fxBypassButton);
    addAndMakeVisible(*applyToAllButton);
    addAndMakeVisible(*resetMixerButton);

    refresh();
}

void MixerTab::setupControls()
{
    // Master volume
    masterVolLabel = ComponentFactory::createLabel("Master Volume (dB)", juce::Justification::centredLeft);
    masterVolLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));
    masterVolumeSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    masterVolumeSlider->setRange(-60.0, 12.0, 0.1);
    masterVolumeSlider->setValue(0.0);
    masterVolAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::masterVolume, *masterVolumeSlider);

    // Master pan
    masterPanLabel = ComponentFactory::createLabel("Master Pan", juce::Justification::centredLeft);
    masterPanLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));
    masterPanSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    masterPanSlider->setRange(-1.0, 1.0, 0.01);
    masterPanSlider->setValue(0.0);
    masterPanAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::masterPan, *masterPanSlider);

    // Per-hit volume
    hitVolLabel = ComponentFactory::createLabel("Hit Volume (dB)", juce::Justification::centredLeft);
    hitVolLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));
    hitVolumeSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    hitVolumeSlider->setRange(-60.0, 12.0, 0.1);
    hitVolumeSlider->setValue(0.0);
    hitVolumeSlider->addListener(this);

    // Per-hit pan
    hitPanLabel = ComponentFactory::createLabel("Hit Pan", juce::Justification::centredLeft);
    hitPanLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));
    hitPanSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    hitPanSlider->setRange(-1.0, 1.0, 0.01);
    hitPanSlider->setValue(0.0);
    hitPanSlider->addListener(this);

    // Per-hit velocity
    hitVelLabel = ComponentFactory::createLabel("Hit Velocity", juce::Justification::centredLeft);
    hitVelLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));
    hitVelocitySlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    hitVelocitySlider->setRange(0.0, 1.0, 0.01);
    hitVelocitySlider->setValue(1.0);
    hitVelocitySlider->addListener(this);

    // Mute/Solo/FX Bypass
    muteButton = ComponentFactory::createToggleButton("Mute");
    soloButton = ComponentFactory::createToggleButton("Solo");
    fxBypassButton = ComponentFactory::createToggleButton("FX Bypass");

    // Buttons
    applyToAllButton = ComponentFactory::createTextButton("Apply to All Hits", [this](juce::Button*) {
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            for (auto& hit : pattern->hits)
            {
                hit.volume = hitVolumeSlider->getValue();
                hit.pan = hitPanSlider->getValue();
                hit.velocity = static_cast<float>(hitVelocitySlider->getValue());
                hit.mute = muteButton->getToggleState();
                hit.solo = soloButton->getToggleState();
                hit.fxBypass = fxBypassButton->getToggleState();
            }
            updateHitControls();
        }
    });

    resetMixerButton = ComponentFactory::createTextButton("Reset Mixer", [this](juce::Button*) {
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            for (auto& hit : pattern->hits)
            {
                hit.volume = 0.0f;
                hit.pan = 0.0f;
                hit.velocity = 1.0f;
                hit.mute = false;
                hit.solo = false;
                hit.fxBypass = false;
            }
            hitVolumeSlider->setValue(0.0, juce::dontSendNotification);
            hitPanSlider->setValue(0.0, juce::dontSendNotification);
            hitVelocitySlider->setValue(1.0, juce::dontSendNotification);
            muteButton->setToggleState(false, juce::dontSendNotification);
            soloButton->setToggleState(false, juce::dontSendNotification);
            fxBypassButton->setToggleState(false, juce::dontSendNotification);
        }
    });
}

void MixerTab::paint(juce::Graphics& g)
{
    g.fillAll(DetroitLookAndFeel::backgroundDark);

    auto bounds = getLocalBounds().reduced(16);
    auto topSection = bounds.removeFromTop(160);
    auto midSection = bounds.removeFromTop(180);
    auto bottomSection = bounds;

    g.setColour(DetroitLookAndFeel::backgroundMedium);
    g.fillRoundedRectangle(topSection.toFloat(), 8.0f);
    g.fillRoundedRectangle(midSection.toFloat(), 8.0f);
    g.fillRoundedRectangle(bottomSection.toFloat(), 8.0f);

    g.setColour(DetroitLookAndFeel::accentYellow);
    g.drawRoundedRectangle(topSection.toFloat(), 8.0f, 1.0f);
    g.drawRoundedRectangle(midSection.toFloat(), 8.0f, 1.0f);
    g.drawRoundedRectangle(bottomSection.toFloat(), 8.0f, 1.0f);
}

void MixerTab::resized()
{
    auto bounds = getLocalBounds().reduced(16);
    auto topSection = bounds.removeFromTop(160).reduced(12);
    auto midSection = bounds.removeFromTop(180).reduced(12);
    auto bottomSection = bounds.reduced(12);

    // Top - Master controls
    int y = 12;
    int labelH = 20;
    int sliderH = 28;
    int gap = 8;

    masterVolLabel->setBounds(topSection.removeFromTop(labelH).withTrimmedTop(y));
    y += labelH + gap;
    masterVolumeSlider->setBounds(topSection.removeFromTop(sliderH));
    y += sliderH + gap;
    masterPanLabel->setBounds(topSection.removeFromTop(labelH));
    y += labelH + gap;
    masterPanSlider->setBounds(topSection.removeFromTop(sliderH));

    // Mid - Per-hit controls
    y = 12;
    hitVolLabel->setBounds(midSection.removeFromTop(labelH).withTrimmedTop(y));
    y += labelH + gap;
    hitVolumeSlider->setBounds(midSection.removeFromTop(sliderH));
    y += sliderH + gap;
    hitPanLabel->setBounds(midSection.removeFromTop(labelH));
    y += labelH + gap;
    hitPanSlider->setBounds(midSection.removeFromTop(sliderH));
    y += sliderH + gap;
    hitVelLabel->setBounds(midSection.removeFromTop(labelH));
    y += labelH + gap;
    hitVelocitySlider->setBounds(midSection.removeFromTop(sliderH));

    // Bottom - Mute/Solo/FX + Buttons
    y = 12;
    auto toggleArea = bottomSection.removeFromTop(36);
    muteButton->setBounds(toggleArea.removeFromLeft(toggleArea.getWidth() / 3 - 4));
    soloButton->setBounds(toggleArea.removeFromLeft(toggleArea.getWidth() / 2 - 2));
    fxBypassButton->setBounds(toggleArea);

    y += 44;
    auto btnArea = bottomSection.removeFromTop(36);
    applyToAllButton->setBounds(btnArea.removeFromLeft(btnArea.getWidth() / 2 - 4));
    resetMixerButton->setBounds(btnArea.removeFromRight(btnArea.getWidth()));
}

void MixerTab::buttonClicked(juce::Button* button)
{
    // Handled by lambdas
}

void MixerTab::sliderValueChanged(juce::Slider* slider)
{
    if (slider == hitVolumeSlider || slider == hitPanSlider || slider == hitVelocitySlider)
    {
        // Apply to all hits for now (could be enhanced with multi-selection)
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            for (auto& hit : pattern->hits)
            {
                hit.volume = hitVolumeSlider->getValue();
                hit.pan = hitPanSlider->getValue();
                hit.velocity = static_cast<float>(hitVelocitySlider->getValue());
            }
        }
    }
}

void MixerTab::refresh()
{
    updateHitControls();
}

void MixerTab::updateHitControls()
{
    Pattern* pattern = patternManager.getCurrentPattern();
    if (pattern && pattern->hits.size() > 0)
    {
        float avgVol = 0.0f, avgPan = 0.0f, avgVel = 0.0f;
        bool anyMute = false, anySolo = false, anyFxBypass = false;

        for (const auto& hit : pattern->hits)
        {
            avgVol += hit.volume;
            avgPan += hit.pan;
            avgVel += hit.velocity;
            anyMute = anyMute || hit.mute;
            anySolo = anySolo || hit.solo;
            anyFxBypass = anyFxBypass || hit.fxBypass;
        }

        avgVol /= pattern->hits.size();
        avgPan /= pattern->hits.size();
        avgVel /= pattern->hits.size();

        hitVolumeSlider->setValue(avgVol, juce::dontSendNotification);
        hitPanSlider->setValue(avgPan, juce::dontSendNotification);
        hitVelocitySlider->setValue(avgVel, juce::dontSendNotification);
        muteButton->setToggleState(anyMute, juce::dontSendNotification);
        soloButton->setToggleState(anySolo, juce::dontSendNotification);
        fxBypassButton->setToggleState(anyFxBypass, juce::dontSendNotification);
    }
    else
    {
        hitVolumeSlider->setValue(0.0, juce::dontSendNotification);
        hitPanSlider->setValue(0.0, juce::dontSendNotification);
        hitVelocitySlider->setValue(1.0, juce::dontSendNotification);
        muteButton->setToggleState(false, juce::dontSendNotification);
        soloButton->setToggleState(false, juce::dontSendNotification);
        fxBypassButton->setToggleState(false, juce::dontSendNotification);
    }
}