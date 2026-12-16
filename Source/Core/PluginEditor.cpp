#include "PluginEditor.h"

DetroitHatAudioProcessorEditor::DetroitHatAudioProcessorEditor(DetroitHatAudioProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    // Set global look and feel
    setLookAndFeel(&lookAndFeel);

    // Set initial size
    setSize(1000, 640);
    setResizable(true, true);
    setResizeLimits(800, 500, 1600, 1000);

    // Title label
    titleLabel = std::make_unique<juce::Label>();
    titleLabel->setText("DETROIT HAT", juce::dontSendNotification);
    titleLabel->setFont(DetroitLookAndFeel::getBoldFont(20.0f));
    titleLabel->setColour(juce::Label::textColourId, DetroitLookAndFeel::accentYellow);
    titleLabel->setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(*titleLabel);

    // Setup tabs
    setupTabs();

    // Add tabs to editor
    addAndMakeVisible(*tabBar);
    addAndMakeVisible(*samplesTab);
    addAndMakeVisible(*midiTab);
    addAndMakeVisible(*pitchTab);
    addAndMakeVisible(*mixerTab);
    addAndMakeVisible(*masterTab);

    // Initial tab content update
    updateTabContent();
}

DetroitHatAudioProcessorEditor::~DetroitHatAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void DetroitHatAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(DetroitLookAndFeel::backgroundDark);

    // Top bar background
    auto topBar = getLocalBounds().removeFromTop(44);
    g.setColour(DetroitLookAndFeel::backgroundMedium);
    g.fillRect(topBar);
    g.setColour(DetroitLookAndFeel::borderColor);
    g.drawHorizontalLine(topBar.getBottom(), topBar.getX(), topBar.getRight());

    // Accent line
    g.setColour(DetroitLookAndFeel::accentYellow);
    g.drawHorizontalLine(topBar.getBottom(), topBar.getX(), topBar.getRight(), 2.0f);
}

void DetroitHatAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();

    // Title bar
    auto titleArea = bounds.removeFromTop(44).reduced(16, 0);
    titleLabel->setBounds(titleArea.removeFromLeft(200));

    // Tab bar
    tabBar->setBounds(bounds.removeFromTop(36));

    // Tab content area
    auto contentArea = bounds.reduced(0, 4);
    samplesTab->setBounds(contentArea);
    midiTab->setBounds(contentArea);
    pitchTab->setBounds(contentArea);
    mixerTab->setBounds(contentArea);
    masterTab->setBounds(contentArea);

    updateTabContent();
}

void DetroitHatAudioProcessorEditor::setupTabs()
{
    tabBar = std::make_unique<DetroitTabBar>();

    samplesTab = std::make_unique<SamplesTab>(processorRef.getParameters(), processorRef.getSampleManager());
    midiTab = std::make_unique<MidiTab>(processorRef.getParameters(), processorRef.getPatternManager());
    pitchTab = std::make_unique<PitchTab>(processorRef.getParameters(), processorRef.getPatternManager());
    mixerTab = std::make_unique<MixerTab>(processorRef.getParameters(), processorRef.getPatternManager());
    masterTab = std::make_unique<MasterTab>(processorRef.getParameters());

    // Initially hide all tabs except samples
    midiTab->setVisible(false);
    pitchTab->setVisible(false);
    mixerTab->setVisible(false);
    masterTab->setVisible(false);

    // Listen for tab changes
    tabBar->onCurrentTabChanged = [this](int newTab) {
        updateTabContent();
    };
}

void DetroitHatAudioProcessorEditor::updateTabContent()
{
    int currentTab = tabBar->getCurrentTabIndex();

    samplesTab->setVisible(currentTab == DetroitTabBar::SamplesTab);
    midiTab->setVisible(currentTab == DetroitTabBar::MidiTab);
    pitchTab->setVisible(currentTab == DetroitTabBar::PitchTab);
    mixerTab->setVisible(currentTab == DetroitTabBar::MixerTab);
    masterTab->setVisible(currentTab == DetroitTabBar::MasterTab);

    // Bring selected tab to front
    if (currentTab == DetroitTabBar::SamplesTab) samplesTab->toFront(true);
    else if (currentTab == DetroitTabBar::MidiTab) midiTab->toFront(true);
    else if (currentTab == DetroitTabBar::PitchTab) pitchTab->toFront(true);
    else if (currentTab == DetroitTabBar::MixerTab) mixerTab->toFront(true);
    else if (currentTab == DetroitTabBar::MasterTab) masterTab->toFront(true);

    // Refresh visible tab
    if (currentTab == DetroitTabBar::SamplesTab) samplesTab->refresh();
    else if (currentTab == DetroitTabBar::MidiTab) midiTab->refresh();
    else if (currentTab == DetroitTabBar::PitchTab) pitchTab->refresh();
    else if (currentTab == DetroitTabBar::MixerTab) mixerTab->refresh();
    else if (currentTab == DetroitTabBar::MasterTab) masterTab->refresh();
}