#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"

class DetroitTabBar : public juce::TabbedComponent
{
public:
    enum TabId
    {
        SamplesTab = 0,
        MidiTab = 1,
        PitchTab = 2,
        MixerTab = 3,
        MasterTab = 4
    };

    DetroitTabBar();
    ~DetroitTabBar() override = default;

    void addCustomTab(int index, const juce::String& name, juce::Component* content);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DetroitTabBar)
};