#pragma once

#include <JuceHeader.h>

class EQ
{
public:
    EQ() = default;
    ~EQ() = default;

    void prepare(double sampleRate);
    void reset();

    // Parameters
    void setLowFreq(float freqHz);      // 20-500 Hz
    void setLowGain(float gainDb);      // -24 to +24 dB
    void setMidFreq(float freqHz);      // 200-8000 Hz
    void setMidGain(float gainDb);      // -24 to +24 dB
    void setMidQ(float q);              // 0.1-10
    void setHighFreq(float freqHz);     // 1000-20000 Hz
    void setHighGain(float gainDb);     // -24 to +24 dB
    void setEnabled(bool enabled);

    // Processing
    void processMono(float* samples, int numSamples);
    void processStereo(float* left, float* right, int numSamples);

    // Get frequency response for UI
    void getFrequencyResponse(float* magnitudes, float* frequencies, int numPoints) const;

private:
    double sampleRate = 44100.0;
    bool enabled = true;

    // Filter coefficients (Direct Form II)
    struct BiquadCoeffs
    {
        float b0 = 1, b1 = 0, b2 = 0;
        float a1 = 0, a2 = 0;
    };

    struct BiquadState
    {
        float x1 = 0, x2 = 0;
        float y1 = 0, y2 = 0;
    };

    BiquadCoeffs lowCoeffs, midCoeffs, highCoeffs;
    BiquadState lowStateL, lowStateR;
    BiquadState midStateL, midStateR;
    BiquadState highStateL, highStateR;

    // Parameter values
    float lowFreq = 100.0f, lowGain = 0.0f;
    float midFreq = 2000.0f, midGain = 0.0f, midQ = 1.0f;
    float highFreq = 8000.0f, highGain = 0.0f;

    void updateCoefficients();
    static BiquadCoeffs makeLowShelf(float freq, float gainDb, float sampleRate);
    static BiquadCoeffs makePeaking(float freq, float gainDb, float q, float sampleRate);
    static BiquadCoeffs makeHighShelf(float freq, float gainDb, float sampleRate);

    float processBiquad(float input, BiquadState& state, const BiquadCoeffs& coeffs);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EQ)
};