#include "Saturation.h"
#include <cmath>

void Saturation::prepare(double sampleRate)
{
    this->sampleRate = sampleRate;
    tubeState = 0.0f;
    tapeState = 0.0f;
}

void Saturation::reset()
{
    tubeState = 0.0f;
    tapeState = 0.0f;
}

void Saturation::setDrive(float driveDb)
{
    // Convert dB to linear gain
    drive = juce::Decibels::decibelsToGain(juce::jlimit(0.0f, 24.0f, driveDb));
}

void Saturation::setMix(float mixValue)
{
    mix = juce::jlimit(0.0f, 1.0f, mixValue);
}

void Saturation::setType(Type type)
{
    currentType = type;
}

void Saturation::setEnabled(bool enabledValue)
{
    enabled = enabledValue;
}

float Saturation::processSoftClip(float x) const
{
    // Soft clipping using tanh
    float driven = x * drive;
    float clipped = std::tanh(driven);
    return x * (1.0f - mix) + clipped * mix;
}

float Saturation::processTube(float x)
{
    // Simple tube emulation: asymmetric waveshaping with state
    float driven = x * drive;

    // Asymmetric distortion (even harmonics)
    float pos = driven > 0 ? driven : driven * 0.5f;

    // Simple first-order filter for "warmth"
    const float alpha = 0.99f;
    tubeState = alpha * tubeState + (1.0f - alpha) * pos;

    float clipped = std::tanh(pos + tubeState * 0.1f);
    return x * (1.0f - mix) + clipped * mix;
}

float Saturation::processTape(float x)
{
    // Tape saturation: soft compression + subtle modulation
    float driven = x * drive;

    // Soft knee compression
    float absX = std::abs(driven);
    float compressed;

    if (absX < 0.5f)
    {
        compressed = driven;
    }
    else
    {
        float sign = driven >= 0 ? 1.0f : -1.0f;
        compressed = sign * (0.5f + (absX - 0.5f) * 0.5f);
    }

    // Add subtle "tape hiss" modulation
    const float modRate = 0.0001f;
    tapeState += modRate;
    if (tapeState > 1.0f) tapeState -= 1.0f;
    float modulation = 1.0f + std::sin(tapeState * juce::MathConstants<float>::twoPi) * 0.001f;

    float result = compressed * modulation;
    return x * (1.0f - mix) + result * mix;
}

float Saturation::processHardClip(float x) const
{
    // Hard clipping at ±1.0
    float driven = x * drive;
    float clipped = juce::jlimit(-1.0f, 1.0f, driven);
    return x * (1.0f - mix) + clipped * mix;
}

void Saturation::processMono(float* samples, int numSamples)
{
    if (!enabled || mix <= 0.0f || drive <= 1.0f)
        return;

    for (int i = 0; i < numSamples; ++i)
    {
        float x = samples[i];
        float y = 0.0f;

        switch (currentType)
        {
            case Type::SoftClip: y = processSoftClip(x); break;
            case Type::Tube:     y = processTube(x);     break;
            case Type::Tape:     y = processTape(x);     break;
            case Type::HardClip: y = processHardClip(x); break;
        }

        samples[i] = y;
    }
}

void Saturation::processStereo(float* left, float* right, int numSamples)
{
    if (!enabled || mix <= 0.0f || drive <= 1.0f)
        return;

    for (int i = 0; i < numSamples; ++i)
    {
        float l = left[i];
        float r = right[i];

        float yl = 0.0f, yr = 0.0f;

        switch (currentType)
        {
            case Type::SoftClip:
                yl = processSoftClip(l);
                yr = processSoftClip(r);
                break;
            case Type::Tube:
                yl = processTube(l);
                yr = processTube(r);
                break;
            case Type::Tape:
                yl = processTape(l);
                yr = processTape(r);
                break;
            case Type::HardClip:
                yl = processHardClip(l);
                yr = processHardClip(r);
                break;
        }

        left[i] = yl;
        right[i] = yr;
    }
}