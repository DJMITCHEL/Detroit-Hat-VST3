#pragma once

#include <JuceHeader.h>
#include "PatternManager.h"
#include "SampleManager.h"
#include "Parameters.h"
#include "Saturation.h"
#include "Compressor.h"
#include "EQ.h"

struct Voice
{
    // Sample playback
    int sampleIndex = -1;
    int sampleChannel = 0;
    int samplePosition = 0;
    int sampleLength = 0;
    float sampleRateRatio = 1.0f; // For pitch shifting
    bool reverse = false;

    // Envelope
    float volume = 1.0f; // Linear gain
    float pan = 0.0f;    // -1 to 1
    float gainLeft = 1.0f;
    float gainRight = 1.0f;

    // State
    bool active = false;
    bool mute = false;
    bool solo = false;
    bool fxBypass = false;

    Voice() = default;

    void start(int sampleIdx, int ch, int len, float rateRatio, bool rev, float vol, float pn)
    {
        sampleIndex = sampleIdx;
        sampleChannel = ch;
        samplePosition = 0;
        sampleLength = len;
        sampleRateRatio = rateRatio;
        reverse = rev;
        volume = vol;
        pan = pn;
        active = true;

        // Calculate pan gains (equal power)
        float angle = (pan + 1.0f) * juce::MathConstants<float>::halfPi * 0.5f;
        gainLeft = std::cos(angle);
        gainRight = std::sin(angle);
    }

    void stop()
    {
        active = false;
    }

    // Process one sample frame
    bool process(float& leftOut, float& rightOut, const SampleManager& sampleManager)
    {
        if (!active || mute || sampleIndex < 0)
            return false;

        const SampleManager::SampleData* sample = sampleManager.getSample(sampleIndex);
        if (sample == nullptr || sample->numSamples == 0)
        {
            active = false;
            return false;
        }

        int channel = juce::jmin(sampleChannel, sample->numChannels - 1);
        const float* sampleData = sample->buffer.getReadPointer(channel);

        float sampleValue = 0.0f;

        if (reverse)
        {
            int reversePos = sampleLength - 1 - samplePosition;
            if (reversePos >= 0 && reversePos < sampleLength)
            {
                sampleValue = sampleData[reversePos];
            }
            else
            {
                active = false;
                return false;
            }
        }
        else
        {
            if (samplePosition >= 0 && samplePosition < sampleLength)
            {
                sampleValue = sampleData[samplePosition];
            }
            else
            {
                active = false;
                return false;
            }
        }

        samplePosition += static_cast<int>(sampleRateRatio);

        if ((!reverse && samplePosition >= sampleLength) ||
            (reverse && samplePosition >= sampleLength))
        {
            active = false;
        }

        // Apply volume and pan
        leftOut += sampleValue * volume * gainLeft;
        rightOut += sampleValue * volume * gainRight;

        return active;
    }
};

class AudioEngine
{
public:
    AudioEngine(Parameters& params, PatternManager& patternMgr, SampleManager& sampleMgr);
    ~AudioEngine() = default;

    void prepare(double sampleRate, int samplesPerBlock);
    void reset();
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages);

    void setTransportInfo(const juce::AudioPlayHead::CurrentPositionInfo* info);
    void handleMidiNote(int noteNumber, float velocity, int sampleOffset);

    // Parameter updates from UI (called on message thread)
    void updateParameters();

private:
    Parameters& parameters;
    PatternManager& patternManager;
    SampleManager& sampleManager;

    // Effects
    Saturation saturation;
    Compressor compressor;
    EQ eq;

    // Voice management
    static constexpr int MAX_VOICES = 64;
    Voice voices[MAX_VOICES];
    int nextVoiceIndex = 0;

    // Transport sync
    const juce::AudioPlayHead::CurrentPositionInfo* transportInfo = nullptr;
    double currentSampleRate = 44100.0;
    int samplesPerBlock = 512;

    // Pattern playback state
    double patternPositionBeats = 0.0; // Current position in pattern (beats)
    double lastProcessTime = 0.0;
    bool wasPlaying = false;

    // Parameter cache (updated from message thread, read on audio thread)
    std::atomic<float> cachedMasterVolume { 1.0f };
    std::atomic<float> cachedMasterPan { 0.0f };
    std::atomic<float> cachedSwingAmount { 0.0f };
    std::atomic<int> cachedPatternLengthBeats { 16 };
    std::atomic<int> cachedRootNote { 42 };
    std::atomic<bool> cachedQuantizeEnabled { false };
    std::atomic<bool> cachedCorrectNotesEnabled { false };
    std::atomic<int> cachedSampleIndex { 0 };
    std::atomic<float> cachedSampleStart { 0.0f };
    std::atomic<float> cachedSampleLength { 1.0f };
    std::atomic<bool> cachedSampleReverse { false };

    // Saturation
    std::atomic<bool> cachedSaturationEnabled { true };
    std::atomic<float> cachedSaturationDrive { 0.0f };
    std::atomic<float> cachedSaturationMix { 0.5f };
    std::atomic<int> cachedSaturationType { 0 };

    // Find free voice
    Voice* allocateVoice();

    // Trigger pattern hit
    void triggerHit(const PatternHit& hit, float velocity);

    // Process pattern playback
    void processPattern(juce::AudioBuffer<float>& buffer, int numSamples);

    // Update parameter cache (called from message thread)
    void refreshParameterCache();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioEngine)
};