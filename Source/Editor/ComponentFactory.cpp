#include "ComponentFactory.h"

std::unique_ptr<juce::TextButton> ComponentFactory::createTextButton(const juce::String& text,
                                                                      std::function<void(juce::Button*)> onClick)
{
    auto button = std::make_unique<juce::TextButton>(text);
    button->setColour(juce::TextButton::buttonColourId, DetroitLookAndFeel::backgroundMedium);
    button->setColour(juce::TextButton::buttonOnColourId, DetroitLookAndFeel::accentYellow);
    button->setColour(juce::TextButton::textColourOffId, DetroitLookAndFeel::textPrimary);
    button->setColour(juce::TextButton::textColourOnId, DetroitLookAndFeel::backgroundDark);
    button->setColour(juce::TextButton::outlineColourId, DetroitLookAndFeel::borderColor);

    if (onClick)
    {
        button->onClick = onClick;
    }

    return button;
}

std::unique_ptr<juce::ToggleButton> ComponentFactory::createToggleButton(const juce::String& text)
{
    auto button = std::make_unique<juce::ToggleButton>(text);
    button->setColour(juce::ToggleButton::textColourId, DetroitLookAndFeel::textPrimary);
    button->setColour(juce::ToggleButton::tickColourId, DetroitLookAndFeel::accentYellow);
    button->setColour(juce::ToggleButton::tickDisabledColourId, DetroitLookAndFeel::textMuted);
    return button;
}

std::unique_ptr<juce::Slider> ComponentFactory::createSlider(juce::Slider::SliderStyle style,
                                                              juce::Slider::TextEntryBoxPosition textBoxPos)
{
    auto slider = std::make_unique<juce::Slider>(style, textBoxPos);
    slider->setColour(juce::Slider::thumbColourId, DetroitLookAndFeel::accentYellow);
    slider->setColour(juce::Slider::trackColourId, DetroitLookAndFeel::knobTrack);
    slider->setColour(juce::Slider::backgroundColourId, DetroitLookAndFeel::backgroundMedium);
    slider->setColour(juce::Slider::rotarySliderFillColourId, DetroitLookAndFeel::accentYellow);
    slider->setColour(juce::Slider::rotarySliderOutlineColourId, DetroitLookAndFeel::knobOutline);
    slider->setColour(juce::Slider::textBoxTextColourId, DetroitLookAndFeel::textPrimary);
    slider->setColour(juce::Slider::textBoxBackgroundColourId, DetroitLookAndFeel::backgroundLight);
    slider->setColour(juce::Slider::textBoxOutlineColourId, DetroitLookAndFeel::borderColor);
    slider->setTextBoxStyle(textBoxPos, false, 60, 20);
    return slider;
}

std::unique_ptr<juce::Label> ComponentFactory::createLabel(const juce::String& text,
                                                            juce::Justification justification)
{
    auto label = std::make_unique<juce::Label>();
    label->setText(text, juce::dontSendNotification);
    label->setJustificationType(justification);
    label->setColour(juce::Label::textColourId, DetroitLookAndFeel::textSecondary);
    label->setFont(DetroitLookAndFeel::getDefaultFont(11.0f));
    return label;
}

std::unique_ptr<juce::ComboBox> ComponentFactory::createComboBox()
{
    auto combo = std::make_unique<juce::ComboBox>();
    combo->setColour(juce::ComboBox::backgroundColourId, DetroitLookAndFeel::backgroundLight);
    combo->setColour(juce::ComboBox::textColourId, DetroitLookAndFeel::textPrimary);
    combo->setColour(juce::ComboBox::outlineColourId, DetroitLookAndFeel::borderColor);
    combo->setColour(juce::ComboBox::arrowColourId, DetroitLookAndFeel::accentYellow);
    combo->setLookAndFeel(nullptr); // Uses global L&F
    return combo;
}

std::unique_ptr<juce::GroupComponent> ComponentFactory::createGroup(const juce::String& title)
{
    auto group = std::make_unique<juce::GroupComponent>();
    group->setText(title);
    group->setTextLabelPosition(juce::Justification::centredLeft);
    group->setColour(juce::GroupComponent::outlineColourId, DetroitLookAndFeel::borderColor);
    group->setColour(juce::GroupComponent::textColourId, DetroitLookAndFeel::textSecondary);
    return group;
}