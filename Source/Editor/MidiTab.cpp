#include "MidiTab.h"
#include "ComponentFactory.h"
#include "../Core/MidiUtils.h"

MidiTab::MidiTab(Parameters& params, PatternManager& patternMgr)
    : parameters(params), patternManager(patternMgr)
{
    setupPatternList();
    setupControls();

    // Listen for pattern changes
    patternManager.onPatternChanged = [this]() {
        juce::MessageManager::callAsync([this]() { refresh(); });
    };
    patternManager.onCurrentPatternChanged = [this](int index) {
        juce::MessageManager::callAsync([this, index]() {
            patternSelector->setSelectedItemIndex(index, juce::dontSendNotification);
            patternList->selectRow(index);
            loadPattern(index);
        });
    };

    addAndMakeVisible(*patternList);
    addAndMakeVisible(*patternSelector);
    addAndMakeVisible(*newPatternButton);
    addAndMakeVisible(*duplicatePatternButton);
    addAndMakeVisible(*deletePatternButton);
    addAndMakeVisible(*importMidiButton);
    addAndMakeVisible(*exportMidiButton);
    addAndMakeVisible(*quantizeButton);
    addAndMakeVisible(*correctNotesButton);
    addAndMakeVisible(*patternLengthSlider);
    addAndMakeVisible(*swingSlider);
    addAndMakeVisible(*noteSelector);
    addAndMakeVisible(*patternInfoLabel);

    refresh();
}

void MidiTab::setupPatternList()
{
    patternList = std::make_unique<juce::ListBox>("patterns", this);
    patternList->setOutlineThickness(1);
    patternList->setColour(juce::ListBox::outlineColourId, DetroitLookAndFeel::borderColor);
    patternList->setRowHeight(30);
    patternList->setMultipleSelectionEnabled(false);
}

void MidiTab::setupControls()
{
    // Pattern selector combo
    patternSelector = std::make_unique<juce::ComboBox>();
    patternSelector->addListener(this);

    // Buttons
    newPatternButton = ComponentFactory::createTextButton("New Pattern", [this](juce::Button*) {
        patternManager.createNewPattern();
    });

    duplicatePatternButton = ComponentFactory::createTextButton("Duplicate", [this](juce::Button*) {
        patternManager.duplicateCurrentPattern();
    });

    deletePatternButton = ComponentFactory::createTextButton("Delete", [this](juce::Button*) {
        int idx = patternManager.getCurrentPatternIndex();
        if (patternManager.getNumPatterns() > 1)
        {
            patternManager.removePattern(idx);
        }
    });

    importMidiButton = ComponentFactory::createTextButton("Import MIDI...", [this](juce::Button*) {
        juce::FileChooser chooser("Select MIDI file",
                                  juce::File::getSpecialLocation(juce::File::userHomeDirectory),
                                  "*.mid;*.midi");
        if (chooser.browseForFileToOpen())
        {
            patternManager.importMidiFile(chooser.getResult());
        }
    });

    exportMidiButton = ComponentFactory::createTextButton("Export MIDI...", [this](juce::Button*) {
        juce::FileChooser chooser("Export MIDI pattern",
                                  juce::File::getSpecialLocation(juce::File::userDesktopDirectory),
                                  "*.mid");
        chooser.browseForFileToSave(true);
        if (chooser.getResult().exists())
        {
            juce::MidiFile midi = patternManager.exportCurrentPatternToMidi();
            midi.writeTo(chooser.getResult(), 480);
        }
    });

    quantizeButton = ComponentFactory::createTextButton("Quantize", [this](juce::Button*) {
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            pattern->quantize(0.25f); // 1/16 note
            patternManager.updateParametersFromPattern();
            refresh();
        }
    });

    correctNotesButton = ComponentFactory::createTextButton("Correct Notes", [this](juce::Button*) {
        Pattern* pattern = patternManager.getCurrentPattern();
        if (pattern)
        {
            int targetNote = static_cast<int>(parameters.apvts.getRawParameterValue(ParamID::noteNumber)->load() * 127.0f);
            pattern->correctNotesTo(targetNote);
            refresh();
        }
    });

    // Pattern length slider
    patternLengthSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    patternLengthSlider->setRange(1.0, 32.0, 1.0);
    patternLengthSlider->setTextValueSuffix(" beats");
    lengthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::patternLength, *patternLengthSlider);

    // Swing slider
    swingSlider = ComponentFactory::createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    swingSlider->setRange(0.0, 1.0, 0.01);
    swingSlider->setTextValueSuffix("");
    swingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters.apvts, ParamID::swingAmount, *swingSlider);

    // Note selector
    noteSelector = std::make_unique<juce::ComboBox>();
    juce::StringArray noteNames = MidiUtils::getAllNoteNames(true);
    noteSelector->addItemList(noteNames, 1);
    noteAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        parameters.apvts, ParamID::noteNumber, *noteSelector);

    // Pattern info label
    patternInfoLabel = ComponentFactory::createLabel("No pattern selected", juce::Justification::centredLeft);
    patternInfoLabel->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
}

void MidiTab::paint(juce::Graphics& g)
{
    g.fillAll(DetroitLookAndFeel::backgroundDark);

    // Controls panel
    auto controlsArea = getLocalBounds().removeFromRight(320);
    g.setColour(DetroitLookAndFeel::backgroundMedium);
    g.fillRect(controlsArea);

    g.setColour(DetroitLookAndFeel::accentYellow);
    g.drawVerticalLine(controlsArea.getX(), controlsArea.getY(), controlsArea.getBottom());
}

void MidiTab::resized()
{
    auto bounds = getLocalBounds().reduced(8);
    auto controlsArea = bounds.removeFromRight(300);

    patternList->setBounds(bounds);

    auto c = controlsArea.reduced(12);
    int y = 10;
    int btnH = 28;
    int gap = 6;

    // Pattern selector
    patternSelector->setBounds(c.removeFromTop(28));
    y += 34;

    // Buttons row 1
    auto row1 = c.removeFromTop(btnH);
    newPatternButton->setBounds(row1.removeFromLeft(row1.getWidth() / 2 - 2));
    duplicatePatternButton->setBounds(row1.removeFromRight(row1.getWidth()));
    y += btnH + gap;

    // Buttons row 2
    auto row2 = c.removeFromTop(btnH);
    deletePatternButton->setBounds(row2.removeFromLeft(row2.getWidth() / 2 - 2));
    importMidiButton->setBounds(row2.removeFromRight(row2.getWidth()));
    y += btnH + gap;

    // Buttons row 3
    auto row3 = c.removeFromTop(btnH);
    exportMidiButton->setBounds(row3.removeFromLeft(row3.getWidth() / 2 - 2));
    quantizeButton->setBounds(row3.removeFromRight(row3.getWidth() / 2));
    y += btnH + gap;

    // Buttons row 4
    auto row4 = c.removeFromTop(btnH);
    correctNotesButton->setBounds(row4);
    y += btnH + gap + 10;

    // Pattern length
    patternLengthSlider->setBounds(c.removeFromTop(28));
    y += 34;

    // Swing
    swingSlider->setBounds(c.removeFromTop(28));
    y += 34;

    // Note selector
    noteSelector->setBounds(c.removeFromTop(28));
    y += 34;

    // Info
    patternInfoLabel->setBounds(c.removeFromTop(60));
}

int MidiTab::getNumRows()
{
    return patternManager.getNumPatterns();
}

void MidiTab::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowNumber < 0 || rowNumber >= patternManager.getNumPatterns())
        return;

    const Pattern* pattern = patternManager.getPattern(rowNumber);
    if (!pattern)
        return;

    juce::Rectangle<int> r(0, 0, width, height);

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

    // Pattern name
    g.setColour(rowIsSelected ? DetroitLookAndFeel::accentYellow : DetroitLookAndFeel::textPrimary);
    g.setFont(DetroitLookAndFeel::getDefaultFont(12.0f));
    g.drawText(pattern->patternName, r.reduced(10, 2).removeFromLeft(width - 120),
               juce::Justification::centredLeft, true);

    // Hit count and length
    juce::String info = juce::String(pattern->hits.size()) + " hits, " +
                        juce::String(pattern->lengthInBeats, 1) + " beats";
    g.setColour(DetroitLookAndFeel::textSecondary);
    g.setFont(DetroitLookAndFeel::getMonoFont(10.0f));
    g.drawText(info, r.reduced(10, 2).removeFromRight(110),
               juce::Justification::centredRight, true);
}

void MidiTab::listBoxItemClicked(int row, const juce::MouseEvent&)
{
    patternManager.setCurrentPattern(row);
}

void MidiTab::selectedRowsChanged(int lastRowSelected)
{
    if (lastRowSelected >= 0)
    {
        patternManager.setCurrentPattern(lastRowSelected);
    }
}

void MidiTab::comboBoxChanged(juce::ComboBox* comboBox)
{
    if (comboBox == patternSelector.get())
    {
        int index = comboBox->getSelectedItemIndex();
        patternManager.setCurrentPattern(index);
    }
}

void MidiTab::buttonClicked(juce::Button* button)
{
    // Handled by lambdas
}

bool MidiTab::isInterestedInFileDrag(const juce::StringArray& files)
{
    for (const auto& file : files)
    {
        juce::String ext = juce::File(file).getFileExtension().toLowerCase();
        if (ext == "mid" || ext == "midi")
            return true;
    }
    return false;
}

void MidiTab::filesDropped(const juce::StringArray& files, int x, int y)
{
    for (const auto& f : files)
    {
        juce::File file(f);
        juce::String ext = file.getFileExtension().toLowerCase();
        if (ext == "mid" || ext == "midi")
        {
            patternManager.importMidiFile(file);
            break;
        }
    }
}

void MidiTab::refresh()
{
    // Update pattern selector
    patternSelector->clear(juce::dontSendNotification);
    for (int i = 0; i < patternManager.getNumPatterns(); ++i)
    {
        const Pattern* p = patternManager.getPattern(i);
        if (p)
            patternSelector->addItem(p->patternName, i + 1);
    }

    int currentIdx = patternManager.getCurrentPatternIndex();
    patternSelector->setSelectedItemIndex(currentIdx, juce::dontSendNotification);
    patternList->selectRow(currentIdx);

    patternList->updateContent();
    if (currentIdx >= 0)
    {
        loadPattern(currentIdx);
    }
}

void MidiTab::loadPattern(int index)
{
    const Pattern* pattern = patternManager.getPattern(index);
    if (pattern)
    {
        juce::String info = pattern->patternName + "\n";
        info += juce::String(pattern->hits.size()) + " hits, ";
        info += juce::String(pattern->lengthInBeats, 1) + " beats, ";
        info += "Swing: " + juce::String(pattern->swingAmount, 2);
        patternInfoLabel->setText(info, juce::dontSendNotification);
    }
    else
    {
        patternInfoLabel->setText("No pattern selected", juce::dontSendNotification);
    }
}