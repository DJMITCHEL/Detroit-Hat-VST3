#include "StateManager.h"

StateManager::StateManager(juce::AudioProcessor& proc, Parameters& params,
                           PatternManager& patternMgr, SampleManager& sampleMgr)
    : processor(proc), parameters(params), patternManager(patternMgr), sampleManager(sampleMgr)
{
    // Create preset directory
    presetDirectory = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
        .getChildFile("DJ MICHEL")
        .getChildFile("Detroit Hat")
        .getChildFile("Presets");

    if (!presetDirectory.exists())
        presetDirectory.createDirectory();
}

void StateManager::saveState(juce::MemoryBlock& destData)
{
    juce::ValueTree state("DETROIT_HAT_STATE");
    state.setProperty("version", 1, nullptr);

    // Save parameters
    juce::ValueTree paramsTree("PARAMETERS");
    for (const auto& param : parameters.apvts.getAllParameters())
    {
        juce::ValueTree paramTree("PARAM");
        paramTree.setProperty("id", param->getParameterID(), nullptr);
        paramTree.setProperty("value", param->getValue(), nullptr);
        paramsTree.addChild(paramTree, -1, nullptr);
    }
    state.addChild(paramsTree, -1, nullptr);

    // Save patterns
    state.addChild(patternManager.toValueTree(), -1, nullptr);

    // Save samples (only references, not audio data)
    state.addChild(sampleManager.toValueTree(), -1, nullptr);

    // Write to memory block
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    juce::MemoryOutputStream stream(destData, false);
    xml->writeTo(stream);
}

void StateManager::loadState(const void* data, int sizeInBytes)
{
    juce::MemoryInputStream stream(data, static_cast<size_t>(sizeInBytes), false);
    std::unique_ptr<juce::XmlElement> xml(juce::XmlDocument::parse(stream));

    if (xml == nullptr || !xml->hasTagName("DETROIT_HAT_STATE"))
        return;

    juce::ValueTree state = juce::ValueTree::fromXml(*xml);
    if (!state.isValid())
        return;

    // Load parameters
    if (auto paramsTree = state.getChildWithName("PARAMETERS"))
    {
        for (const auto& paramTree : paramsTree)
        {
            if (paramTree.hasType("PARAM"))
            {
                juce::String paramID = paramTree.getProperty("id", "").toString();
                float value = paramTree.getProperty("value", 0.0f);

                if (auto* param = parameters.apvts.getParameter(paramID))
                {
                    param->setValueNotifyingHost(value);
                }
            }
        }
    }

    // Load patterns
    if (auto patternTree = state.getChildWithName("PATTERN_MANAGER"))
    {
        patternManager.fromValueTree(patternTree);
    }

    // Load samples
    if (auto sampleTree = state.getChildWithName("SAMPLE_MANAGER"))
    {
        sampleManager.fromValueTree(sampleTree);
    }

    // Refresh parameter cache in audio engine
    parameters.prepareToPlay(processor.getSampleRate());
}

void StateManager::savePreset(const juce::File& file)
{
    juce::ValueTree state("DETROIT_HAT_PRESET");
    state.setProperty("version", 1, nullptr);
    state.setProperty("pluginVersion", JucePlugin_VersionString, nullptr);

    // Save parameters
    juce::ValueTree paramsTree("PARAMETERS");
    for (const auto& param : parameters.apvts.getAllParameters())
    {
        juce::ValueTree paramTree("PARAM");
        paramTree.setProperty("id", param->getParameterID(), nullptr);
        paramTree.setProperty("value", param->getValue(), nullptr);
        paramsTree.addChild(paramTree, -1, nullptr);
    }
    state.addChild(paramsTree, -1, nullptr);

    // Save patterns
    state.addChild(patternManager.toValueTree(), -1, nullptr);

    // Save samples (references only)
    state.addChild(sampleManager.toValueTree(), -1, nullptr);

    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    if (xml)
    {
        xml->writeTo(file);
    }
}

void StateManager::loadPreset(const juce::File& file)
{
    if (!file.existsAsFile())
        return;

    std::unique_ptr<juce::XmlElement> xml(juce::XmlDocument::parse(file));
    if (xml == nullptr || !xml->hasTagName("DETROIT_HAT_PRESET"))
        return;

    juce::ValueTree state = juce::ValueTree::fromXml(*xml);
    if (!state.isValid())
        return;

    // Load parameters
    if (auto paramsTree = state.getChildWithName("PARAMETERS"))
    {
        for (const auto& paramTree : paramsTree)
        {
            if (paramTree.hasType("PARAM"))
            {
                juce::String paramID = paramTree.getProperty("id", "").toString();
                float value = paramTree.getProperty("value", 0.0f);

                if (auto* param = parameters.apvts.getParameter(paramID))
                {
                    param->setValueNotifyingHost(value);
                }
            }
        }
    }

    // Load patterns
    if (auto patternTree = state.getChildWithName("PATTERN_MANAGER"))
    {
        patternManager.fromValueTree(patternTree);
    }

    // Load samples
    if (auto sampleTree = state.getChildWithName("SAMPLE_MANAGER"))
    {
        sampleManager.fromValueTree(sampleTree);
    }

    parameters.prepareToPlay(processor.getSampleRate());
}

void StateManager::saveUserPreset(const juce::String& name)
{
    juce::File file = presetDirectory.getChildFile(name + ".dhpreset");
    savePreset(file);
}

void StateManager::loadUserPreset(const juce::String& name)
{
    juce::File file = presetDirectory.getChildFile(name + ".dhpreset");
    loadPreset(file);
}

juce::StringArray StateManager::getUserPresetNames() const
{
    juce::StringArray names;
    juce::Array<juce::File> files;
    presetDirectory.findChildFiles(files, juce::File::findFiles, false, "*.dhpreset");

    for (const auto& file : files)
    {
        names.add(file.getFileNameWithoutExtension());
    }

    return names;
}

void StateManager::deleteUserPreset(const juce::String& name)
{
    juce::File file = presetDirectory.getChildFile(name + ".dhpreset");
    if (file.existsAsFile())
        file.deleteFile();
}

juce::File StateManager::getPresetDirectory() const
{
    return presetDirectory;
}