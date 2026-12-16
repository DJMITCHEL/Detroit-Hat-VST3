#include "TabBar.h"

DetroitTabBar::DetroitTabBar()
    : TabbedComponent(juce::TabbedButtonBar::TabsAtTop)
{
    setOutline(0);
    getTabbedButtonBar()->setBackgroundColour(DetroitLookAndFeel::backgroundDark);
    getTabbedButtonBar()->setOutline(0);
    getTabbedButtonBar()->setIndent(0);
    getTabbedButtonBar()->setDepth(36);
    getTabbedButtonBar()->setTabBarWidth(0); // Auto

    // Add default tabs
    addTab("SAMPLES", DetroitLookAndFeel::textSecondary, nullptr, false, SamplesTab);
    addTab("MIDI", DetroitLookAndFeel::textSecondary, nullptr, false, MidiTab);
    addTab("PITCH", DetroitLookAndFeel::textSecondary, nullptr, false, PitchTab);
    addTab("MIXER", DetroitLookAndFeel::textSecondary, nullptr, false, MixerTab);
    addTab("MASTER", DetroitLookAndFeel::textSecondary, nullptr, false, MasterTab);

    setCurrentTabIndex(SamplesTab);
}

void DetroitTabBar::addCustomTab(int index, const juce::String& name, juce::Component* content)
{
    if (content != nullptr)
    {
        insertTab(index, name, DetroitLookAndFeel::textSecondary, content, false, index);
    }
}