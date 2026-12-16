#include "PitchTab.h"
#include "ComponentFactory.h"
#include "../Core/PatternManager.h"

PitchTab::PitchTab(Parameters& params, PatternManager& patternMgr)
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

    addAndMakeVisible(*globalPitchSlider);
    addAndMakeVisible(*globalFineSlider);
    addAndMakeVisible(*pitchLabel);
    addAndMakeVisible(*fineLabel);
    addAndMakeVisible(*hitPitchSlider);
    addAndMakeVisible(*hitFineSlider);
    addAndMakeVisible(*hitPitchLabel);
    addAndMakeVisible(*hitFineLabel);
    addAndMakeVisible(*applyToAllButton);
    addAndMakeVisible(*resetPitchButton);
    addAndMakeVisible(*randomizePitchButton);

    refresh();
}

void PitchTab::setupControls()
{
    // Global pitch label
    pitchLabel = ComponentFactory::createLabel("Global Pitch (Semitones)", juce::Justification::centredLeft);
    pitchLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));

    // Global pitch slider
    globalPitchSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    globalPitchSlider->setRange(-24.0, 24.0, 1.0);
    globalPitchSlider->setValue(0.0);
    globalPitchSlider->addListener(this);

    // Global fine label
    fineLabel = ComponentFactory::createLabel("Global Fine (Cents)", juce::Justification::centredLeft);
    fineLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));

    // Global fine slider
    globalFineSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    globalFineSlider->setRange(-50.0, 50.0, 1.0);
    globalFineSlider->setValue(0.0);
    globalFineSlider->setTextValueSuffix(" ¢");
    globalFineSlider->addListener(this);

    // Per-hit pitch label
    hitPitchLabel = ComponentFactory::createLabel("Selected Hits Pitch", juce::Justification::centredLeft);
    hitPitchLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));

    // Per-hit pitch slider
    hitPitchSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    hitPitchSlider->setRange(-24.0, 24.0, 1.0);
    hitPitchSlider->setValue(0.0);
    hitPitchSlider->addListener(this);

    // Per-hit fine label
    hitFineLabel = ComponentFactory::createLabel("Selected Hits Fine", juce::Justification::centredLeft);
    hitFineLabel->setFont(DetroitLookAndFeel::getDefaultFont(12.0f));

    // Per-hit fine slider
    hitFineSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    hitFineSlider->setRange(-50.0, 50.0, 1.0);
    hitFineSlider->setValue(0.0);
    hitFineSlider->setTextValueSuffix(" ¢");
    hitFineSlider->addListener(this);

    // Buttons
    applyToAllButton = ComponentFactory::createTextButton("Apply to All Hits", [this](juce::Button*) {
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            for (auto& hit : pattern->hits)
            {
                hit.pitch = globalPitchSlider->getValue();
                hit.fine = globalFineSlider->getValue();
            }
            updateHitControls();
        }
    });

    resetPitchButton = ComponentFactory::createTextButton("Reset Pitch", [this](juce::Button*) {
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            for (auto& hit : pattern->hits)
            {
                hit.pitch = 0.0f;
                hit.fine = 0.0f;
            }
            globalPitchSlider->setValue(0.0, juce::dontSendNotification);
            globalFineSlider->setValue(0.0, juce::dontSendNotification);
            updateHitControls();
        }
    });

    randomizePitchButton = ComponentFactory::createTextButton("Randomize ±12", [this](juce::Button*) {
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            juce::Random rnd;
            for (auto& hit : pattern->hits)
            {
                hit.pitch = rnd.nextFloat() * 24.0f - 12.0f;
                hit.fine = rnd.nextFloat() * 100.0f - 50.0f;
            }
            updateHitControls();
        }
    });
}

void PitchTab::paint(juce::Graphics& g)
{
    g.fillAll(DetroitLookAndFeel::backgroundDark);

    // Draw sections
    auto bounds = getLocalBounds().reduced(16);
    auto topSection = bounds.removeFromTop(180);
    auto bottomSection = bounds.removeFromTop(180);

    g.setColour(DetroitLookAndFeel::backgroundMedium);
    g.fillRoundedRectangle(topSection.toFloat(), 8.0f);
    g.fillRoundedRectangle(bottomSection.toFloat(), 8.0f);

    g.setColour(DetroitLookAndFeel::accentYellow);
    g.drawRoundedRectangle(topSection.toFloat(), 8.0f, 1.0f);
    g.drawRoundedRectangle(bottomSection.toFloat(), 8.0f, 1.0f);
}

void PitchTab::resized()
{
    auto bounds = getLocalBounds().reduced(16);
    auto topSection = bounds.removeFromTop(180).reduced(12);
    auto bottomSection = bounds.removeFromTop(180).reduced(12);

    // Top section - Global pitch
    int y = 12;
    int labelH = 20;
    int sliderH = 28;
    int gap = 8;

    pitchLabel->setBounds(topSection.removeFromTop(labelH).withTrimmedTop(y));
    y += labelH + gap;
    globalPitchSlider->setBounds(topSection.removeFromTop(sliderH));
    y += sliderH + gap;
    fineLabel->setBounds(topSection.removeFromTop(labelH));
    y += labelH + gap;
    globalFineSlider->setBounds(topSection.removeFromTop(sliderH));

    // Bottom section - Per-hit pitch
    y = 12;
    hitPitchLabel->setBounds(bottomSection.removeFromTop(labelH).withTrimmedTop(y));
    y += labelH + gap;
    hitPitchSlider->setBounds(bottomSection.removeFromTop(sliderH));
    y += sliderH + gap;
    hitFineLabel->setBounds(bottomSection.removeFromTop(labelH));
    y += labelH + gap;
    hitFineSlider->setBounds(bottomSection.removeFromTop(sliderH));
    y += sliderH + gap + 10;

    // Buttons
    auto btnArea = bottomSection.removeFromTop(36);
    applyToAllButton->setBounds(btnArea.removeFromLeft(btnArea.getWidth() / 3 - 4));
    resetPitchButton->setBounds(btnArea.removeFromLeft(btnArea.getWidth() / 2 - 2));
    randomizePitchButton->setBounds(btnArea.removeFromRight(btnArea.getWidth()));
}

void PitchTab::buttonClicked(juce::Button* button)
{
    // Handled by lambdas
}

void PitchTab::sliderValueChanged(juce::Slider* slider)
{
    if (slider == globalPitchSlider || slider == globalFineSlider)
    {
        // Global pitch changes don't automatically apply to hits
        // User must press "Apply to All Hits"
    }
    else if (slider == hitPitchSlider || slider == hitFineSlider)
    {
        // Apply to selected hits
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            // For now, apply to all hits (could be enhanced with selection)
            for (auto& hit : pattern->hits)
            {
                hit.pitch = hitPitchSlider->getValue();
                hit.fine = hitFineSlider->getValue();
            }
        }
    }
}

void PitchTab::refresh()
{
    updateHitControls();
}

void PitchTab::updateHitControls()
{
    Pattern* pattern = patternManager.getCurrentPattern();
    if (pattern && pattern->hits.size() > 0)
    {
        // Show average pitch of hits
        float avgPitch = 0.0f;
        float avgFine = 0.0f;
        for (const auto& hit : pattern->hits)
        {
            avgPitch += hit.pitch;
            avgFine += hit.fine;
        }
        avgPitch /= pattern->hits.size();
        avgFine /= pattern->hits.size();

        hitPitchSlider->setValue(avgPitch, juce::dontSendNotification);
        hitFineSlider->setValue(avgFine, juce::dontSendNotification);
    }
    else
    {
        hitPitchSlider->setValue(0.0, juce::dontSendNotification);
        hitFineSlider->setValue(0.0, juce::dontSendNotification);
    }
}