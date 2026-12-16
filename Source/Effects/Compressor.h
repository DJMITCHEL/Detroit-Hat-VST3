#pragma once

#include <JuceHeader.h>

class Compressor
{
public:
    Compressor() = default;
    ~Compressor() = default;

    void prepare(double sampleRate);
    void reset();

    // Parameters
    void setThreshold(float thresholdDb);   // -60 to 0 dB
    void setRatio(float ratio);              // 1 to 20
    void setAttack(float attackMs);          // 0.1 to 100 ms
    void setRelease(float releaseMs);        // 10 to 1000 ms
    void setKnee(float kneeDb);              // 0 to 24 dB
    void setMakeupGain(float makeupDb);      // 0 to 24 dB
    void setMix(float mix);                  // 0 to 1
    void setEnabled(bool enabled);

    // Processing
    void processMono(float* samples, int numSamples);
    void processStereo(float* left, float* right, int numSamples);

    // Real-time monitoring (for UI)
    float getCurrentGainReductionDb() const { return currentGRDb.load(); }
    float getCurrentInputLevelDb() const { return currentInputDb.load(); }
    float getCurrentOutputLevelDb() const { return currentOutputDb.load(); }

    // Get transfer curve points for UI drawing
    void getTransferCurve(float* xOut, float* yOut, int numPoints) const;

private:
    double sampleRate = 44100.0;

    // Parameters
    float threshold = -12.0f;
    float ratio = 4.0f;
    float attackMs = 10.0f;
    float releaseMs = 100.0f;
    float kneeDb = 6.0f;
    float makeupGain = 1.0f;
    float mix = 1.0f;
    bool enabled = true;

    // Derived coefficients
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;

    // Detector state
    float envelope = 0.0f;

    // Monitoring (atomic for thread-safe UI access)
    std::atomic<float> currentGRDb { 0.0f };
    std::atomic<float> currentInputDb { -60.0f };
    std::atomic<float> currentOutputDb { -60.0f };

    // Update coefficients
    void updateCoefficients();

    // Process one sample
    float processSample(float x);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Compressor)
};