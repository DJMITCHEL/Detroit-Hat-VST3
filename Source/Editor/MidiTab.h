#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"
#include "../Core/PatternManager.h"
#include "../Core/Parameters.h"
#include "ComponentFactory.h"

class MidiTab : public juce::Component,
                public juce::ListBoxModel,
                public juce::Button::Listener,
                public juce::ComboBox::Listener,
                public juce::FileDragAndDropTarget
{
public:
    MidiTab(Parameters& params, PatternManager& patternMgr);
    ~MidiTab() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

    // ListBoxModel (for pattern list)
    int getNumRows() override;
    void paintListBoxItem(int rowNumber, juce::Graphics&, int width, int height, bool rowIsSelected) override;
    void listBoxItemClicked(int row, const juce::MouseEvent&) override;
    void selectedRowsChanged(int lastRowSelected) override;

    // Button::Listener
    void buttonClicked(juce::Button* button) override;

    // ComboBox::Listener
    void comboBoxChanged(juce::ComboBox* comboBox) override;

    // FileDragAndDropTarget
    bool isInterestedInFileDrag(const juce::StringArray& files) override;
    void filesDropped(const juce::StringArray& files, int x, int y) override;

    void refresh();

private:
    Parameters& parameters;
    PatternManager& patternManager;

    // UI Components
    std::unique_ptr<juce::ListBox> patternList;
    std::unique_ptr<juce::ComboBox> patternSelector;

    std::unique_ptr<juce::TextButton> newPatternButton;
    std::unique_ptr<juce::TextButton> duplicatePatternButton;
    std::unique_ptr<juce::TextButton> deletePatternButton;
    std::unique_ptr<juce::TextButton> importMidiButton;
    std::unique_ptr<juce::TextButton> exportMidiButton;
    std::unique_ptr<juce::TextButton> quantizeButton;
    std::unique_ptr<juce::TextButton> correctNotesButton;

    std::unique_ptr<juce::Slider> patternLengthSlider;
    std::unique_ptr<juce::Slider> swingSlider;
    std::unique_ptr<juce::ComboBox> noteSelector;

    std::unique_ptr<juce::Label> patternInfoLabel;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lengthAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> swingAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> noteAttachment;

    void setupPatternList();
    void setupControls();
    void updatePatternInfo();
    void loadPattern(int index);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiTab)
};