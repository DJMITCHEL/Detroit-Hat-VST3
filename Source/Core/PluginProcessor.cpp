#include "PluginProcessor.h"
#include "PluginEditor.h"

DetroitHatAudioProcessor::DetroitHatAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
    ),
    parameters(*this),
    patternManager(parameters),
    sampleManager(),
    audioEngine(parameters, patternManager, sampleManager),
    stateManager(*this, parameters, patternManager, sampleManager)
{
    // Initialize parameters
    parameters.initialize();
}

DetroitHatAudioProcessor::~DetroitHatAudioProcessor()
{
}

void DetroitHatAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    audioEngine.prepare(sampleRate, samplesPerBlock);
    sampleManager.prepare(sampleRate);
}

void DetroitHatAudioProcessor::releaseResources()
{
    audioEngine.reset();
}

void DetroitHatAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    // Clear output buffer (we generate audio, don't process input)
    buffer.clear();

    // Get transport info from DAW
    juce::AudioPlayHead::CurrentPositionInfo posInfo;
    bool hasTransportInfo = false;

    if (currentPlayHead != nullptr)
    {
        std::optional<juce::AudioPlayHead::CurrentPositionInfo> optInfo = currentPlayHead->getPosition();
        if (optInfo.has_value())
        {
            posInfo = optInfo.value();
            hasTransportInfo = true;
        }
    }

    // Update audio engine with transport info
    audioEngine.setTransportInfo(hasTransportInfo ? &posInfo : nullptr);

    // Process MIDI input for pattern triggering
    for (const auto metadata : midiMessages)
    {
        const juce::MidiMessage& msg = metadata.getMessage();
        if (msg.isNoteOn())
        {
            // Handle MIDI input for pattern control (optional)
            int noteNumber = msg.getNoteNumber();
            float velocity = msg.getVelocity() / 127.0f;
            audioEngine.handleMidiNote(noteNumber, velocity, msg.getTimeStamp());
        }
    }

    // Process audio - generate hi-hat patterns
    audioEngine.processBlock(buffer, midiMessages);
}

juce::AudioProcessorEditor* DetroitHatAudioProcessor::createEditor()
{
    return new DetroitHatAudioProcessorEditor (*this);
}

void DetroitHatAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    stateManager.saveState(destData);
}

void DetroitHatAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    stateManager.loadState(data, sizeInBytes);
}

void DetroitHatAudioProcessor::setPlayHead (juce::AudioPlayHead* playHead)
{
    currentPlayHead = playHead;
    AudioProcessor::setPlayHead(playHead);
}