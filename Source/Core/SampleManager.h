#pragma once

#include <JuceHeader.h>

struct SampleData
{
    juce::String name;
    juce::File file;
    juce::AudioBuffer<float> buffer;
    double sampleRate = 44100.0;
    int numChannels = 1;
    int numSamples = 0;
    float lengthInSeconds = 0.0f;

    SampleData() = default;
    SampleData(const juce::File& f) : file(f) {}

    bool load()
    {
        juce::AudioFormatManager formatManager;
        formatManager.registerBasicFormats();

        std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
        if (reader == nullptr)
            return false;

        sampleRate = reader->sampleRate;
        numChannels = reader->numChannels;
        numSamples = static_cast<int>(reader->lengthInSamples);
        lengthInSeconds = static_cast<float>(numSamples / sampleRate);

        buffer.setSize(numChannels, numSamples);
        reader->read(&buffer, 0, numSamples, 0, true, true);

        return true;
    }

    juce::ValueTree toValueTree() const
    {
        juce::ValueTree tree("SAMPLE");
        tree.setProperty("name", name, nullptr);
        tree.setProperty("filePath", file.getFullPathName(), nullptr);
        return tree;
    }

    static SampleData fromValueTree(const juce::ValueTree& tree)
    {
        SampleData sample;
        if (tree.hasType("SAMPLE"))
        {
            sample.name = tree.getProperty("name", "Unknown").toString();
            sample.file = juce::File(tree.getProperty("filePath", "").toString());
        }
        return sample;
    }
};

class SampleManager
{
public:
    SampleManager() = default;
    ~SampleManager() = default;

    void prepare(double sampleRate);
    void release();

    // Sample management
    int addSample(const juce::File& file);
    int addSampleFromMemory(const void* data, size_t sizeInBytes, const juce::String& name);
    void removeSample(int index);
    void clearSamples();
    int getNumSamples() const { return samples.size(); }
    SampleData* getSample(int index);
    const SampleData* getSample(int index) const;

    // Get sample by name
    SampleData* getSampleByName(const juce::String& name);
    int getSampleIndexByName(const juce::String& name) const;

    // Import from file chooser
    void importSamples(const juce::Array<juce::File>& files);

    // Generate test samples (synthetic)
    void generateTestSamples();

    // Get sample audio data for playback
    const float* getSampleData(int sampleIndex, int channel, int& numSamplesOut) const;

    // Serialization
    juce::ValueTree toValueTree() const;
    void fromValueTree(const juce::ValueTree& tree);

    // Callbacks
    std::function<void()> onSamplesChanged;

private:
    juce::OwnedArray<SampleData> samples;
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SampleManager)
};