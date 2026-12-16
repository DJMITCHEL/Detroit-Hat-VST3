#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"
#include "../Core/SampleManager.h"
#include "../Core/Parameters.h"
#include "ComponentFactory.h"

class SamplesTab : public juce::Component,
                   public juce::ListBoxModel,
                   public juce::Button::Listener,
                   public juce::FileDragAndDropTarget
{
public:
    SamplesTab(Parameters& params, SampleManager& sampleMgr);
    ~SamplesTab() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

    // ListBoxModel
    int getNumRows() override;
    void paintListBoxItem(int rowNumber, juce::Graphics&, int width, int height, bool rowIsSelected) override;
    void listBoxItemClicked(int row, const juce::MouseEvent&) override;
    void listBoxItemDoubleClicked(int row, const juce::MouseEvent&) override;
    juce::var getDragSourceDescription(const juce::SparseSet<int>& selectedRows) override;
    void selectedRowsChanged(int lastRowSelected) override;

    // Button::Listener
    void buttonClicked(juce::Button* button) override;

    // FileDragAndDropTarget
    bool isInterestedInFileDrag(const juce::StringArray& files) override;
    void filesDropped(const juce::StringArray& files, int x, int y) override;

    // Refresh UI
    void refresh();

private:
    Parameters& parameters;
    SampleManager& sampleManager;

    // UI Components
    std::unique_ptr<juce::ListBox> sampleList;
    std::unique_ptr<juce::TextButton> addSampleButton;
    std::unique_ptr<juce::TextButton> removeSampleButton;
    std::unique_ptr<juce::TextButton> testSamplesButton;
    std::unique_ptr<juce::Label> sampleInfoLabel;
    std::unique_ptr<juce::Slider> sampleStartSlider;
    std::unique_ptr<juce::Slider> sampleLengthSlider;
    std::unique_ptr<juce::ToggleButton> reverseButton;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> startAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lengthAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> reverseAttachment;

    int selectedSampleIndex = -1;

    void setupListBox();
    void setupControls();
    void updateSampleInfo();
    void loadSelectedSample(int index);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SamplesTab)
};