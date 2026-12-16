#include "SampleManager.h"

void SampleManager::prepare(double sampleRate)
{
    currentSampleRate = sampleRate;

    // Reload all samples at new sample rate if needed
    for (auto* sample : samples)
    {
        if (sample->sampleRate != sampleRate && sample->file.existsAsFile())
        {
            sample->load();
        }
    }
}

void SampleManager::release()
{
    for (auto* sample : samples)
    {
        sample->buffer.setSize(0, 0);
    }
}

int SampleManager::addSample(const juce::File& file)
{
    if (!file.existsAsFile())
        return -1;

    auto sample = std::make_unique<SampleData>(file);
    sample->name = file.getFileNameWithoutExtension();

    if (sample->load())
    {
        int index = samples.size();
        samples.add(sample.release());
        if (onSamplesChanged)
            onSamplesChanged();
        return index;
    }

    return -1;
}

int SampleManager::addSampleFromMemory(const void* data, size_t sizeInBytes, const juce::String& name)
{
    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats();

    juce::MemoryInputStream stream(data, sizeInBytes, false);
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(stream));

    if (reader == nullptr)
        return -1;

    auto sample = std::make_unique<SampleData>();
    sample->name = name;
    sample->sampleRate = reader->sampleRate;
    sample->numChannels = reader->numChannels;
    sample->numSamples = static_cast<int>(reader->lengthInSamples);
    sample->lengthInSeconds = static_cast<float>(sample->numSamples / sample->sampleRate);

    sample->buffer.setSize(sample->numChannels, sample->numSamples);
    reader->read(&sample->buffer, 0, sample->numSamples, 0, true, true);

    int index = samples.size();
    samples.add(sample.release());

    if (onSamplesChanged)
        onSamplesChanged();

    return index;
}

void SampleManager::removeSample(int index)
{
    if (index >= 0 && index < samples.size())
    {
        samples.remove(index);
        if (onSamplesChanged)
            onSamplesChanged();
    }
}

void SampleManager::clearSamples()
{
    samples.clear();
    if (onSamplesChanged)
        onSamplesChanged();
}

SampleData* SampleManager::getSample(int index)
{
    if (index >= 0 && index < samples.size())
        return samples[index];
    return nullptr;
}

const SampleData* SampleManager::getSample(int index) const
{
    if (index >= 0 && index < samples.size())
        return samples[index];
    return nullptr;
}

SampleData* SampleManager::getSampleByName(const juce::String& name)
{
    for (auto* sample : samples)
    {
        if (sample->name == name)
            return sample;
    }
    return nullptr;
}

int SampleManager::getSampleIndexByName(const juce::String& name) const
{
    for (int i = 0; i < samples.size(); ++i)
    {
        if (samples[i]->name == name)
            return i;
    }
    return -1;
}

void SampleManager::importSamples(const juce::Array<juce::File>& files)
{
    for (const auto& file : files)
    {
        if (file.existsAsFile())
        {
            juce::String ext = file.getFileExtension().toLowerCase();
            if (ext == "wav" || ext == "aiff" || ext == "aif" || ext == "flac" || ext == "ogg")
            {
                addSample(file);
            }
        }
    }
}

void SampleManager::generateTestSamples()
{
    // Generate a few synthetic test samples
    // These are clearly marked as test/synthetic

    // Test 1: Short closed hat click
    {
        const int sr = 44100;
        const int len = sr / 100; // 10ms
        juce::AudioBuffer<float> buf(1, len);
        float* data = buf.getWritePointer(0);

        juce::Random rnd;
        for (int i = 0; i < len; ++i)
        {
            float t = static_cast<float>(i) / len;
            // Short noise burst with exponential decay
            float env = std::exp(-t * 30.0f);
            data[i] = (rnd.nextFloat() * 2.0f - 1.0f) * env * 0.3f;
        }

        auto sample = std::make_unique<SampleData>();
        sample->name = "TEST: Closed Hat (Synthetic)";
        sample->sampleRate = sr;
        sample->numChannels = 1;
        sample->numSamples = len;
        sample->lengthInSeconds = static_cast<float>(len) / sr;
        sample->buffer = std::move(buf);

        samples.add(sample.release());
    }

    // Test 2: Longer open hat
    {
        const int sr = 44100;
        const int len = sr / 10; // 100ms
        juce::AudioBuffer<float> buf(1, len);
        float* data = buf.getWritePointer(0);

        juce::Random rnd;
        for (int i = 0; i < len; ++i)
        {
            float t = static_cast<float>(i) / len;
            // Longer noise with slower decay
            float env = std::exp(-t * 8.0f);
            // Add some tonal character
            float tone = std::sin(t * 200.0f) * 0.1f;
            data[i] = ((rnd.nextFloat() * 2.0f - 1.0f) * 0.9f + tone) * env * 0.2f;
        }

        auto sample = std::make_unique<SampleData>();
        sample->name = "TEST: Open Hat (Synthetic)";
        sample->sampleRate = sr;
        sample->numChannels = 1;
        sample->numSamples = len;
        sample->lengthInSeconds = static_cast<float>(len) / sr;
        sample->buffer = std::move(buf);

        samples.add(sample.release());
    }

    // Test 3: Sharp click
    {
        const int sr = 44100;
        const int len = sr / 200; // 5ms
        juce::AudioBuffer<float> buf(1, len);
        float* data = buf.getWritePointer(0);

        for (int i = 0; i < len; ++i)
        {
            float t = static_cast<float>(i) / len;
            float env = std::exp(-t * 50.0f);
            data[i] = std::sin(t * 5000.0f) * env * 0.5f;
        }

        auto sample = std::make_unique<SampleData>();
        sample->name = "TEST: Sharp Click (Synthetic)";
        sample->sampleRate = sr;
        sample->numChannels = 1;
        sample->numSamples = len;
        sample->lengthInSeconds = static_cast<float>(len) / sr;
        sample->buffer = std::move(buf);

        samples.add(sample.release());
    }

    if (onSamplesChanged)
        onSamplesChanged();
}

const float* SampleManager::getSampleData(int sampleIndex, int channel, int& numSamplesOut) const
{
    const SampleData* sample = getSample(sampleIndex);
    if (sample == nullptr || channel >= sample->numChannels)
    {
        numSamplesOut = 0;
        return nullptr;
    }

    numSamplesOut = sample->numSamples;
    return sample->buffer.getReadPointer(channel);
}

juce::ValueTree SampleManager::toValueTree() const
{
    juce::ValueTree tree("SAMPLE_MANAGER");

    for (int i = 0; i < samples.size(); ++i)
    {
        tree.addChild(samples[i]->toValueTree(), -1, nullptr);
    }

    return tree;
}

void SampleManager::fromValueTree(const juce::ValueTree& tree)
{
    if (!tree.hasType("SAMPLE_MANAGER"))
        return;

    samples.clear();

    for (const auto& sampleTree : tree)
    {
        if (sampleTree.hasType("SAMPLE"))
        {
            SampleData sample = SampleData::fromValueTree(sampleTree);
            if (sample.file.existsAsFile())
            {
                sample.load();
                samples.add(new SampleData(std::move(sample)));
            }
        }
    }

    if (onSamplesChanged)
        onSamplesChanged();
}