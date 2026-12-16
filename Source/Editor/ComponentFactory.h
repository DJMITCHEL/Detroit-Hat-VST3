#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"

class ComponentFactory
{
public:
    // Create a standard text button with Detroit styling
    static std::unique_ptr<juce::TextButton> createTextButton(const juce::String& text,
                                                               std::function<void(juce::Button*)> onClick = nullptr);

    // Create a standard toggle button
    static std::unique_ptr<juce::ToggleButton> createToggleButton(const juce::String& text);

    // Create a standard slider
    static std::unique_ptr<juce::Slider> createSlider(juce::Slider::SliderStyle style,
                                                       juce::Slider::TextEntryBoxPosition textBoxPos);

    // Create a standard label
    static std::unique_ptr<juce::Label> createLabel(const juce::String& text,
                                                     juce::Justification justification = juce::Justification::centredLeft);

    // Create a standard combo box
    static std::unique_ptr<juce::ComboBox> createComboBox();

    // Create a grouped component with border and title
    static std::unique_ptr<juce::GroupComponent> createGroup(const juce::String& title);

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ComponentFactory)
};