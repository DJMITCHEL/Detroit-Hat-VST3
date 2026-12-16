#include "EQ.h"
#include <cmath>

void EQ::prepare(double sampleRate)
{
    this->sampleRate = sampleRate;
    updateCoefficients();

    lowStateL = lowStateR = {};
    midStateL = midStateR = {};
    highStateL = highStateR = {};
}

void EQ::reset()
{
    lowStateL = lowStateR = {};
    midStateL = midStateR = {};
    highStateL = highStateR = {};
}

void EQ::updateCoefficients()
{
    lowCoeffs = makeLowShelf(lowFreq, lowGain, static_cast<float>(sampleRate));
    midCoeffs = makePeaking(midFreq, midGain, midQ, static_cast<float>(sampleRate));
    highCoeffs = makeHighShelf(highFreq, highGain, static_cast<float>(sampleRate));
}

void EQ::setLowFreq(float freqHz)
{
    lowFreq = juce::jlimit(20.0f, 500.0f, freqHz);
    updateCoefficients();
}

void EQ::setLowGain(float gainDb)
{
    lowGain = juce::jlimit(-24.0f, 24.0f, gainDb);
    updateCoefficients();
}

void EQ::setMidFreq(float freqHz)
{
    midFreq = juce::jlimit(200.0f, 8000.0f, freqHz);
    updateCoefficients();
}

void EQ::setMidGain(float gainDb)
{
    midGain = juce::jlimit(-24.0f, 24.0f, gainDb);
    updateCoefficients();
}

void EQ::setMidQ(float q)
{
    midQ = juce::jlimit(0.1f, 10.0f, q);
    updateCoefficients();
}

void EQ::setHighFreq(float freqHz)
{
    highFreq = juce::jlimit(1000.0f, 20000.0f, freqHz);
    updateCoefficients();
}

void EQ::setHighGain(float gainDb)
{
    highGain = juce::jlimit(-24.0f, 24.0f, gainDb);
    updateCoefficients();
}

void EQ::setEnabled(bool enabledValue)
{
    enabled = enabledValue;
}

EQ::BiquadCoeffs EQ::makeLowShelf(float freq, float gainDb, float sampleRate)
{
    BiquadCoeffs c;
    float A = std::pow(10.0f, gainDb / 40.0f);
    float w0 = 2.0f * juce::MathConstants<float>::pi * freq / sampleRate;
    float cosw0 = std::cos(w0);
    float sinw0 = std::sin(w0);
    float alpha = sinw0 / 2.0f * std::sqrt((A + 1.0f/A) * (1.0f/A - 1.0f) + 2.0f); // Simplified

    // Using standard RBJ cookbook formulas for low shelf
    float sqrtA = std::sqrt(A);
    float alpha_s = sinw0 / 2.0f * std::sqrt((A + 1.0f/A) * (1.0f/sqrtA - 1.0f) + 2.0f); // Not quite right

    // Proper RBJ low shelf:
    // https://www.w3.org/TR/audio-eq-cookbook/
    float S = 1.0f; // Shelf slope
    float beta = std::sqrt(A) / S;

    c.b0 = A * ((A + 1) - (A - 1) * cosw0 + beta * sinw0);
    c.b1 = 2 * A * ((A - 1) - (A + 1) * cosw0);
    c.b2 = A * ((A + 1) - (A - 1) * cosw0 - beta * sinw0);
    c.a1 = -2 * ((A - 1) + (A + 1) * cosw0);
    c.a2 = (A + 1) + (A - 1) * cosw0 - beta * sinw0;

    float a0 = (A + 1) + (A - 1) * cosw0 + beta * sinw0;

    c.b0 /= a0; c.b1 /= a0; c.b2 /= a0;
    c.a1 /= a0; c.a2 /= a0;

    return c;
}

EQ::BiquadCoeffs EQ::makePeaking(float freq, float gainDb, float q, float sampleRate)
{
    BiquadCoeffs c;
    float A = std::pow(10.0f, gainDb / 40.0f);
    float w0 = 2.0f * juce::MathConstants<float>::pi * freq / sampleRate;
    float cosw0 = std::cos(w0);
    float sinw0 = std::sin(w0);
    float alpha = sinw0 / (2.0f * q);

    c.b0 = 1.0f + alpha * A;
    c.b1 = -2.0f * cosw0;
    c.b2 = 1.0f - alpha * A;
    c.a1 = -2.0f * cosw0;
    c.a2 = 1.0f - alpha / A;

    float a0 = 1.0f + alpha / A;

    c.b0 /= a0; c.b1 /= a0; c.b2 /= a0;
    c.a1 /= a0; c.a2 /= a0;

    return c;
}

EQ::BiquadCoeffs EQ::makeHighShelf(float freq, float gainDb, float sampleRate)
{
    BiquadCoeffs c;
    float A = std::pow(10.0f, gainDb / 40.0f);
    float w0 = 2.0f * juce::MathConstants<float>::pi * freq / sampleRate;
    float cosw0 = std::cos(w0);
    float sinw0 = std::sin(w0);
    float S = 1.0f;
    float beta = std::sqrt(A) / S;

    c.b0 = A * ((A + 1) + (A - 1) * cosw0 + beta * sinw0);
    c.b1 = -2 * A * ((A - 1) + (A + 1) * cosw0);
    c.b2 = A * ((A + 1) + (A - 1) * cosw0 - beta * sinw0);
    c.a1 = 2 * ((A - 1) - (A + 1) * cosw0);
    c.a2 = (A + 1) - (A - 1) * cosw0 - beta * sinw0;

    float a0 = (A + 1) - (A - 1) * cosw0 + beta * sinw0;

    c.b0 /= a0; c.b1 /= a0; c.b2 /= a0;
    c.a1 /= a0; c.a2 /= a0;

    return c;
}

float EQ::processBiquad(float input, BiquadState& state, const BiquadCoeffs& coeffs)
{
    float y = coeffs.b0 * input + coeffs.b1 * state.x1 + coeffs.b2 * state.x2
            - coeffs.a1 * state.y1 - coeffs.a2 * state.y2;

    state.x2 = state.x1;
    state.x1 = input;
    state.y2 = state.y1;
    state.y1 = y;

    return y;
}

void EQ::processMono(float* samples, int numSamples)
{
    if (!enabled)
        return;

    for (int i = 0; i < numSamples; ++i)
    {
        float x = samples[i];
        x = processBiquad(x, lowStateL, lowCoeffs);
        x = processBiquad(x, midStateL, midCoeffs);
        x = processBiquad(x, highStateL, highCoeffs);
        samples[i] = x;
    }
}

void EQ::processStereo(float* left, float* right, int numSamples)
{
    if (!enabled)
        return;

    for (int i = 0; i < numSamples; ++i)
    {
        float l = left[i];
        float r = right[i];

        l = processBiquad(l, lowStateL, lowCoeffs);
        l = processBiquad(l, midStateL, midCoeffs);
        l = processBiquad(l, highStateL, highCoeffs);

        r = processBiquad(r, lowStateR, lowCoeffs);
        r = processBiquad(r, midStateR, midCoeffs);
        r = processBiquad(r, highStateR, highCoeffs);

        left[i] = l;
        right[i] = r;
    }
}

void EQ::getFrequencyResponse(float* magnitudes, float* frequencies, int numPoints) const
{
    for (int i = 0; i < numPoints; ++i)
    {
        // Logarithmic frequency spacing from 20 Hz to 20 kHz
        float freq = 20.0f * std::pow(1000.0f, static_cast<float>(i) / (numPoints - 1));
        frequencies[i] = freq;

        // Compute response at this frequency
        float w = 2.0f * juce::MathConstants<float>::pi * freq / static_cast<float>(sampleRate);
        float cosw = std::cos(w);
        float sinw = std::sin(w);
        float cos2w = std::cos(2.0f * w);
        float sin2w = std::sin(2.0f * w);

        // Low shelf response
        std::complex<float> z1(cosw, -sinw);
        std::complex<float> z2(cos2w, -sin2w);

        std::complex<float> numLow = lowCoeffs.b0 + lowCoeffs.b1 * z1 + lowCoeffs.b2 * z2;
        std::complex<float> denLow = 1.0f + lowCoeffs.a1 * z1 + lowCoeffs.a2 * z2;
        std::complex<float> respLow = numLow / denLow;

        // Mid peaking response
        std::complex<float> numMid = midCoeffs.b0 + midCoeffs.b1 * z1 + midCoeffs.b2 * z2;
        std::complex<float> denMid = 1.0f + midCoeffs.a1 * z1 + midCoeffs.a2 * z2;
        std::complex<float> respMid = numMid / denMid;

        // High shelf response
        std::complex<float> numHigh = highCoeffs.b0 + highCoeffs.b1 * z1 + highCoeffs.b2 * z2;
        std::complex<float> denHigh = 1.0f + highCoeffs.a1 * z1 + highCoeffs.a2 * z2;
        std::complex<float> respHigh = numHigh / denHigh;

        // Combined response
        std::complex<float> total = respLow * respMid * respHigh;
        magnitudes[i] = 20.0f * std::log10(std::abs(total) + 1e-10f);
    }
}