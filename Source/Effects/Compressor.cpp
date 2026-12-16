#include "Compressor.h"
#include <cmath>

void Compressor::prepare(double sampleRate)
{
    this->sampleRate = sampleRate;
    updateCoefficients();
    envelope = 0.0f;
}

void Compressor::reset()
{
    envelope = 0.0f;
    currentGRDb.store(0.0f);
    currentInputDb.store(-60.0f);
    currentOutputDb.store(-60.0f);
}

void Compressor::updateCoefficients()
{
    // Convert ms to coefficient for exponential smoothing
    // coeff = exp(-1 / (timeInSeconds * sampleRate))
    float attackSec = attackMs / 1000.0f;
    float releaseSec = releaseMs / 1000.0f;

    attackCoeff = std::exp(-1.0f / (attackSec * static_cast<float>(sampleRate)));
    releaseCoeff = std::exp(-1.0f / (releaseSec * static_cast<float>(sampleRate)));
}

void Compressor::setThreshold(float thresholdDb)
{
    threshold = juce::jlimit(-60.0f, 0.0f, thresholdDb);
}

void Compressor::setRatio(float ratioValue)
{
    ratio = juce::jlimit(1.0f, 20.0f, ratioValue);
}

void Compressor::setAttack(float attackMsValue)
{
    attackMs = juce::jlimit(0.1f, 100.0f, attackMsValue);
    updateCoefficients();
}

void Compressor::setRelease(float releaseMsValue)
{
    releaseMs = juce::jlimit(10.0f, 1000.0f, releaseMsValue);
    updateCoefficients();
}

void Compressor::setKnee(float kneeDbValue)
{
    kneeDb = juce::jlimit(0.0f, 24.0f, kneeDbValue);
}

void Compressor::setMakeupGain(float makeupDb)
{
    makeupGain = juce::Decibels::decibelsToGain(juce::jlimit(0.0f, 24.0f, makeupDb));
}

void Compressor::setMix(float mixValue)
{
    mix = juce::jlimit(0.0f, 1.0f, mixValue);
}

void Compressor::setEnabled(bool enabledValue)
{
    enabled = enabledValue;
    if (!enabled)
    {
        envelope = 0.0f;
        currentGRDb.store(0.0f);
    }
}

float Compressor::processSample(float x)
{
    if (!enabled)
        return x;

    // Detect level (RMS with peak hold)
    float absX = std::abs(x);
    float inputLevel = absX;

    // Peak detector with smoothing
    if (inputLevel > envelope)
        envelope = inputLevel + (envelope - inputLevel) * attackCoeff;
    else
        envelope = inputLevel + (envelope - inputLevel) * releaseCoeff;

    // Convert to dB
    float envDb = juce::Decibels::gainToDecibels(envelope, -60.0f);

    // Calculate gain reduction with soft knee
    float grDb = 0.0f;

    if (kneeDb > 0.0f && envDb > threshold - kneeDb && envDb < threshold + kneeDb)
    {
        // Soft knee region
        float kneeStart = threshold - kneeDb;
        float kneeEnd = threshold + kneeDb;
        float kneeRange = kneeEnd - kneeStart;
        float posInKnee = (envDb - kneeStart) / kneeRange; // 0 to 1

        // Smooth transition using cosine
        float smoothPos = 0.5f - 0.5f * std::cos(posInKnee * juce::MathConstants<float>::pi);
        float ratioAtPoint = 1.0f + (ratio - 1.0f) * smoothPos;

        grDb = (envDb - threshold) * (1.0f - 1.0f / ratioAtPoint);
        grDb = juce::jmin(0.0f, grDb);
    }
    else if (envDb >= threshold + kneeDb)
    {
        // Hard knee / above knee region
        grDb = (envDb - threshold) * (1.0f - 1.0f / ratio);
        grDb = juce::jmin(0.0f, grDb);
    }

    // Apply gain reduction + makeup gain
    float gainLinear = juce::Decibels::decibelsToGain(grDb) * makeupGain;

    // Dry/wet mix
    float out = x * (gainLinear * mix + (1.0f - mix));

    // Update monitoring
    currentGRDb.store(grDb);
    currentInputDb.store(juce::Decibels::gainToDecibels(std::abs(x), -60.0f));
    currentOutputDb.store(juce::Decibels::gainToDecibels(std::abs(out), -60.0f));

    return out;
}

void Compressor::processMono(float* samples, int numSamples)
{
    if (!enabled || mix <= 0.0f)
        return;

    for (int i = 0; i < numSamples; ++i)
    {
        samples[i] = processSample(samples[i]);
    }
}

void Compressor::processStereo(float* left, float* right, int numSamples)
{
    if (!enabled || mix <= 0.0f)
        return;

    // Linked stereo - use max of both channels for detection
    for (int i = 0; i < numSamples; ++i)
    {
        float l = left[i];
        float r = right[i];

        // Detect on max channel
        float maxAbs = juce::jmax(std::abs(l), std::abs(r));

        // Process detector
        if (maxAbs > envelope)
            envelope = maxAbs + (envelope - maxAbs) * attackCoeff;
        else
            envelope = maxAbs + (envelope - maxAbs) * releaseCoeff;

        float envDb = juce::Decibels::gainToDecibels(envelope, -60.0f);

        // Calculate gain reduction
        float grDb = 0.0f;

        if (kneeDb > 0.0f && envDb > threshold - kneeDb && envDb < threshold + kneeDb)
        {
            float kneeStart = threshold - kneeDb;
            float kneeEnd = threshold + kneeDb;
            float kneeRange = kneeEnd - kneeStart;
            float posInKnee = (envDb - kneeStart) / kneeRange;
            float smoothPos = 0.5f - 0.5f * std::cos(posInKnee * juce::MathConstants<float>::pi);
            float ratioAtPoint = 1.0f + (ratio - 1.0f) * smoothPos;

            grDb = (envDb - threshold) * (1.0f - 1.0f / ratioAtPoint);
            grDb = juce::jmin(0.0f, grDb);
        }
        else if (envDb >= threshold + kneeDb)
        {
            grDb = (envDb - threshold) * (1.0f - 1.0f / ratio);
            grDb = juce::jmin(0.0f, grDb);
        }

        float gainLinear = juce::Decibels::decibelsToGain(grDb) * makeupGain;
        float wetGain = gainLinear * mix + (1.0f - mix);

        left[i] = l * wetGain;
        right[i] = r * wetGain;

        // Update monitoring (use left channel for display)
        currentGRDb.store(grDb);
        currentInputDb.store(juce::Decibels::gainToDecibels(std::abs(l), -60.0f));
        currentOutputDb.store(juce::Decibels::gainToDecibels(std::abs(left[i]), -60.0f));
    }
}

void Compressor::getTransferCurve(float* xOut, float* yOut, int numPoints) const
{
    for (int i = 0; i < numPoints; ++i)
    {
        // Input from -60 dB to 0 dB
        float inDb = -60.0f + (60.0f * i / (numPoints - 1));
        float inLin = juce::Decibels::decibelsToGain(inDb);

        float outDb = inDb;

        if (kneeDb > 0.0f && inDb > threshold - kneeDb && inDb < threshold + kneeDb)
        {
            float kneeStart = threshold - kneeDb;
            float kneeEnd = threshold + kneeDb;
            float kneeRange = kneeEnd - kneeStart;
            float posInKnee = (inDb - kneeStart) / kneeRange;
            float smoothPos = 0.5f - 0.5f * std::cos(posInKnee * juce::MathConstants<float>::pi);
            float ratioAtPoint = 1.0f + (ratio - 1.0f) * smoothPos;

            outDb = threshold + (inDb - threshold) / ratioAtPoint;
        }
        else if (inDb >= threshold + kneeDb)
        {
            outDb = threshold + (inDb - threshold) / ratio;
        }

        // Apply makeup gain
        outDb += juce::Decibels::gainToDecibels(makeupGain);

        xOut[i] = inDb;
        yOut[i] = outDb;
    }
}