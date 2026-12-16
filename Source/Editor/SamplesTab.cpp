#include "SamplesTab.h"
#include "ComponentFactory.h"

SamplesTab::SamplesTab(Parameters& params, SampleManager& sampleMgr)
    : parameters(params), sampleManager(sampleMgr)
{
    setupListBox();
    setupControls();

    // Listen for sample changes
    sampleManager.onSamplesChanged = [this]() {
        juce::MessageManager::callAsync([this]() { refresh(); });
    };

    addAndMakeVisible(*sampleList);
    addAndMakeVisible(*addSampleButton);
    addAndMakeVisible(*removeSampleButton);
    addAndMakeVisible(*testSamplesButton);
    addAndMakeVisible(*sampleInfoLabel);
    addAndMakeVisible(*sampleStartSlider);
    addAndMakeVisible(*sampleLengthSlider);
    addAndMakeVisible(*reverseButton);

    refresh();
}

void SamplesTab::setupListBox()
{
    sampleList = std::make_unique<juce::ListBox>("samples", this);
    sampleList->setOutlineThickness(1);
    sampleList->setColour(juce::ListBox::outlineColourId, DetroitLookAndFeel::borderColor);
    sampleList->setRowHeight(28);
    sampleList->setMultipleSelectionEnabled(false);
}

void SamplesTab::setupControls()
{
    // Add sample button
    addSampleButton = ComponentFactory::createTextButton("Add Sample...", [this](juce::Button*) {
        juce::FileChooser chooser("Select audio files",
                                  juce::File::getSpecialLocation(juce::File::userHomeDirectory),
                                  "*.wav;*.aiff;*.aif;*.flac;*.ogg");
        if (chooser.browseForMultipleFilesToOpen())
        {
            sampleManager.importSamples(chooser.getResults());
        }
    });

    // Remove sample button
    removeSampleButton = ComponentFactory::createTextButton("Remove", [this](juce::Button*) {
        if (selectedSampleIndex >= 0)
        {
            sampleManager.removeSample(selectedSampleIndex);
            selectedSampleIndex = -1;
            refresh();
        }
    });
    removeSampleButton->setEnabled(false);

    // Test samples button
    testSamplesButton = ComponentFactory::createTextButton("Generate Test Samples", [this](juce::Button*) {
        sampleManager.generateTestSamples();
    });

    // Sample info label
    sampleInfoLabel = ComponentFactory::createLabel("No sample selected", juce::Justification::centredLeft);
    sampleInfoLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));

    // Sample start slider
    sampleStartSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal,
                                                       juce::Slider::TextBoxRight);
    sampleStartSlider->setRange(0.0, 1.0, 0.001);
    sampleStartSlider->setTextValueSuffix(" %");
    startAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::sampleStart, *sampleStartSlider);

    // Sample length slider
    sampleLengthSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal,
                                                        juce::Slider::TextBoxRight);
    sampleLengthSlider->setRange(0.01, 1.0, 0.001);
    sampleLengthSlider->setTextValueSuffix(" %");
    lengthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::sampleLength, *sampleLengthSlider);

    // Reverse button
    reverseButton = ComponentFactory::createToggleButton("Reverse");
    reverseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        parameters.apvts, ParamID::sampleReverse, *reverseButton);
}

void SamplesTab::paint(juce::Graphics& g)
{
    g.fillAll(DetroitLookAndFeel::backgroundDark);

    // Draw panel background for controls area
    auto controlsArea = getLocalBounds().removeFromRight(300);
    g.setColour(DetroitLookAndFeel::backgroundMedium);
    g.fillRect(controlsArea);

    // Separator
    g.setColour(DetroitLookAndFeel::accentYellow);
    g.drawVerticalLine(controlsArea.getX(), controlsArea.getY(), controlsArea.getBottom());
}

void SamplesTab::resized()
{
    auto bounds = getLocalBounds().reduced(8);
    auto controlsArea = bounds.removeFromRight(280);

    sampleList->setBounds(bounds);

    // Controls layout
    auto c = controlsArea.reduced(12);
    int y = 10;
    int btnH = 32;
    int gap = 8;

    addSampleButton->setBounds(c.removeFromTop(btnH).withTrimmedTop(y));
    y += btnH + gap;
    removeSampleButton->setBounds(c.removeFromTop(btnH));
    y += btnH + gap;
    testSamplesButton->setBounds(c.removeFromTop(btnH));
    y += btnH + gap + 10;

    sampleInfoLabel->setBounds(c.removeFromTop(40));
    y += 50;

    // Start slider
    auto startLabel = c.removeFromTop(18);
    g.setColour(DetroitLookAndFeel::textSecondary);
    // Label drawn in paint
    sampleStartSlider->setBounds(c.removeFromTop(24));
    y += 42;

    // Length slider
    auto lenLabel = c.removeFromTop(18);
    sampleLengthSlider->setBounds(c.removeFromTop(24));
    y += 42;

    // Reverse button
    reverseButton->setBounds(c.removeFromTop(28));
}

int SamplesTab::getNumRows()
{
    return sampleManager.getNumSamples();
}

void SamplesTab::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowNumber < 0 || rowNumber >= sampleManager.getNumSamples())
        return;

    const auto* sample = sampleManager.getSample(rowNumber);
    if (!sample)
        return;

    juce::Rectangle<int> r(0, 0, width, height);

    // Background
    if (rowIsSelected)
    {
        g.setColour(DetroitLookAndFeel::accentYellow.withAlpha(0.2f));
        g.fillRect(r);
        g.setColour(DetroitLookAndFeel::accentYellow);
        g.drawRect(r, 1);
    }
    else if (rowNumber % 2 == 0)
    {
        g.setColour(DetroitLookAndFeel::backgroundMedium);
        g.fillRect(r);
    }

    // Sample name
    g.setColour(rowIsSelected ? DetroitLookAndFeel::accentYellow : DetroitLookAndFeel::textPrimary);
    g.setFont(DetroitLookAndFeel::getDefaultFont(12.0f));

    juce::String displayName = sample->name;
    if (displayName.startsWith("TEST:"))
    {
        g.setColour(DetroitLookAndFeel::textMuted);
    }

    g.drawText(displayName, r.reduced(10, 2).removeFromLeft(width - 80),
               juce::Justification::centredLeft, true);

    // Duration
    juce::String durStr = juce::String(sample->lengthInSeconds, 2) + "s";
    g.setColour(DetroitLookAndFeel::textSecondary);
    g.setFont(DetroitLookAndFeel::getMonoFont(10.0f));
    g.drawText(durStr, r.reduced(10, 2).removeFromRight(70),
               juce::Justification::centredRight, true);
}

void SamplesTab::listBoxItemClicked(int row, const juce::MouseEvent&)
{
    selectedSampleIndex = row;
    sampleList->selectRow(row);
    loadSelectedSample(row);
    removeSampleButton->setEnabled(true);

    // Update sample index parameter
    parameters.apvts.getParameter(ParamID::sampleIndex)
        ->setValueNotifyingHost(static_cast<float>(row) / 127.0f);
}

void SamplesTab::listBoxItemDoubleClicked(int row, const juce::MouseEvent&)
{
    // Could open sample editor or preview
    const auto* sample = sampleManager.getSample(row);
    if (sample && sample->file.existsAsFile())
    {
        sample->file.startAsProcess();
    }
}

juce::var SamplesTab::getDragSourceDescription(const juce::SparseSet<int>& selectedRows)
{
    if (selectedRows.size() == 1)
    {
        int row = *selectedRows.begin();
        const auto* sample = sampleManager.getSample(row);
        if (sample)
            return sample->file.getFullPathName();
    }
    return juce::var();
}

void SamplesTab::selectedRowsChanged(int lastRowSelected)
{
    selectedSampleIndex = lastRowSelected;
    if (lastRowSelected >= 0)
    {
        loadSelectedSample(lastRowSelected);
        removeSampleButton->setEnabled(true);
    }
    else
    {
        removeSampleButton->setEnabled(false);
    }
}

void SamplesTab::buttonClicked(juce::Button* button)
{
    // Handled by lambdas in setupControls
}

bool SamplesTab::isInterestedInFileDrag(const juce::StringArray& files)
{
    for (const auto& file : files)
    {
        juce::String ext = juce::File(file).getFileExtension().toLowerCase();
        if (ext == "wav" || ext == "aiff" || ext == "aif" || ext == "flac" || ext == "ogg")
            return true;
    }
    return false;
}

void SamplesTab::filesDropped(const juce::StringArray& files, int x, int y)
{
    juce::Array<juce::File> fileArray;
    for (const auto& f : files)
    {
        juce::File file(f);
        juce::String ext = file.getFileExtension().toLowerCase();
        if (ext == "wav" || ext == "aiff" || ext == "aif" || ext == "flac" || ext == "ogg")
        {
            fileArray.add(file);
        }
    }
    if (fileArray.size() > 0)
    {
        sampleManager.importSamples(fileArray);
    }
}

void SamplesTab::refresh()
{
    sampleList->updateContent();
    if (selectedSampleIndex >= 0 && selectedSampleIndex < sampleManager.getNumSamples())
    {
        sampleList->selectRow(selectedSampleIndex);
        loadSelectedSample(selectedSampleIndex);
    }
    else
    {
        updateSampleInfo();
    }
}

void SamplesTab::loadSelectedSample(int index)
{
    const auto* sample = sampleManager.getSample(index);
    if (sample)
    {
        juce::String info = sample->name + "\n";
        info += juce::String(sample->numChannels) + " ch, ";
        info += juce::String(static_cast<int>(sample->sampleRate)) + " Hz, ";
        info += juce::String(sample->lengthInSeconds, 2) + "s";
        sampleInfoLabel->setText(info, juce::dontSendNotification);
    }
    else
    {
        sampleInfoLabel->setText("No sample selected", juce::dontSendNotification);
    }
}

void SamplesTab::updateSampleInfo()
{
    sampleInfoLabel->setText("No sample selected", juce::dontSendNotification);
}