#include "Visualizers.h"
#include <cmath>

// ============================================================================
// CompressorVisualizer
// ============================================================================

CompressorVisualizer::CompressorVisualizer()
{
    startTimerHz(30);
    rebuildTransferCurve();
    rebuildGridLines();
}

void CompressorVisualizer::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced(8.0f);

    // Background
    g.setColour(DetroitLookAndFeel::backgroundDark);
    g.fillRect(bounds);
    g.setColour(DetroitLookAndFeel::borderColor);
    g.drawRect(bounds, 1.0f);

    // Draw grid
    g.setColour(DetroitLookAndFeel::borderColor.withAlpha(0.3f));
    g.strokePath(gridLines, juce::PathStrokeType(0.5f));

    // Draw transfer curve
    g.setColour(DetroitLookAndFeel::accentYellow);
    g.strokePath(transferCurve, juce::PathStrokeType(2.0f));

    // Draw threshold line
    float threshX = juce::jmap(threshold, -60.0f, 0.0f, bounds.getX(), bounds.getRight());
    g.setColour(DetroitLookAndFeel::accentYellow.withAlpha(0.5f));
    g.drawVerticalLine(threshX, bounds.getY(), bounds.getBottom(), 1.0f);

    // Draw knee region
    if (kneeDb > 0)
    {
        float kneeStartX = juce::jmap(threshold - kneeDb, -60.0f, 0.0f, bounds.getX(), bounds.getRight());
        float kneeEndX = juce::jmap(threshold + kneeDb, -60.0f, 0.0f, bounds.getX(), bounds.getRight());
        g.setColour(DetroitLookAndFeel::accentYellow.withAlpha(0.15f));
        g.fillRect(kneeStartX, bounds.getY(), kneeEndX - kneeStartX, bounds.getHeight());
    }

    // Draw current operating point
    float inX = juce::jmap(currentIn, -60.0f, 0.0f, bounds.getX(), bounds.getRight());
    float outY = juce::jmap(currentOut, -60.0f, 0.0f, bounds.getBottom(), bounds.getY());

    g.setColour(DetroitLookAndFeel::accentYellow);
    g.fillEllipse(inX - 4, outY - 4, 8, 8);

    // GR meter on the right
    float grHeight = juce::jmap(currentGR, 0.0f, -24.0f, 0.0f, bounds.getHeight());
    juce::Rectangle<float> grRect(bounds.getRight() + 10, bounds.getBottom() - grHeight, 8, grHeight);
    g.setColour(currentGR < -10.0f ? juce::Colours::red : DetroitLookAndFeel::accentYellow);
    g.fillRect(grRect);
    g.setColour(DetroitLookAndFeel::textSecondary);
    g.setFont(DetroitLookAndFeel::getMonoFont(9.0f));
    g.drawText(juce::String(currentGR, 1) + " dB",
               juce::Rectangle<int>(static_cast<int>(bounds.getRight() + 6), bounds.getY(), 24, bounds.getHeight()),
               juce::Justification::centredRight, true);

    // Labels
    g.setColour(DetroitLookAndFeel::textSecondary);
    g.setFont(DetroitLookAndFeel::getDefaultFont(10.0f));
    g.drawText("IN (dB)", bounds.removeFromBottom(16), juce::Justification::centred, true);
    g.drawText("OUT (dB)", juce::Rectangle<int>(bounds.getX() - 50, bounds.getY(), 48, bounds.getHeight()),
               juce::Justification::centredRight, true);
}

void CompressorVisualizer::resized()
{
    rebuildTransferCurve();
    rebuildGridLines();
}

void CompressorVisualizer::timerCallback()
{
    repaint();
}

void CompressorVisualizer::setCompressorData(float thresholdDb, float ratioValue, float attackMs, float releaseMs,
                                             float kneeDbValue, float makeupDbValue, float grDb, float inDb, float outDb)
{
    threshold = thresholdDb;
    ratio = ratioValue;
    kneeDb = kneeDbValue;
    makeupDb = makeupDbValue;
    currentGR = grDb;
    currentIn = inDb;
    currentOut = outDb;
    rebuildTransferCurve();
}

void CompressorVisualizer::rebuildTransferCurve()
{
    transferCurve.clear();
    auto bounds = getLocalBounds().toFloat().reduced(8.0f);

    const int numPoints = 100;
    for (int i = 0; i <= numPoints; ++i)
    {
        float inDb = -60.0f + (60.0f * i / numPoints);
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

        outDb += makeupDb;

        float x = juce::jmap(inDb, -60.0f, 0.0f, bounds.getX(), bounds.getRight());
        float y = juce::jmap(outDb, -60.0f, 0.0f, bounds.getBottom(), bounds.getY());

        if (i == 0)
            transferCurve.startNewSubPath(x, y);
        else
            transferCurve.lineTo(x, y);
    }
}

void CompressorVisualizer::rebuildGridLines()
{
    gridLines.clear();
    auto bounds = getLocalBounds().toFloat().reduced(8.0f);

    // Horizontal grid lines (-60, -48, -36, -24, -12, 0)
    for (int i = 0; i <= 5; ++i)
    {
        float db = -60.0f + i * 12.0f;
        float y = juce::jmap(db, -60.0f, 0.0f, bounds.getBottom(), bounds.getY());
        gridLines.startNewSubPath(bounds.getX(), y);
        gridLines.lineTo(bounds.getRight(), y);
    }

    // Vertical grid lines
    for (int i = 0; i <= 5; ++i)
    {
        float db = -60.0f + i * 12.0f;
        float x = juce::jmap(db, -60.0f, 0.0f, bounds.getX(), bounds.getRight());
        gridLines.startNewSubPath(x, bounds.getY());
        gridLines.lineTo(x, bounds.getBottom());
    }

    // Unity gain line (diagonal)
    gridLines.startNewSubPath(bounds.getX(), bounds.getBottom());
    gridLines.lineTo(bounds.getRight(), bounds.getY());
}

// ============================================================================
// EQVisualizer
// ============================================================================

EQVisualizer::EQVisualizer()
{
    startTimerHz(30);
    rebuildFrequencyResponse();
    rebuildGridLines();
}

void EQVisualizer::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced(8.0f);

    // Background
    g.setColour(DetroitLookAndFeel::backgroundDark);
    g.fillRect(bounds);
    g.setColour(DetroitLookAndFeel::borderColor);
    g.drawRect(bounds, 1.0f);

    if (!enabled)
    {
        g.setColour(DetroitLookAndFeel::textMuted);
        g.setFont(DetroitLookAndFeel::getDefaultFont(12.0f));
        g.drawText("EQ Disabled", bounds, juce::Justification::centred, true);
        return;
    }

    // Draw grid
    g.setColour(DetroitLookAndFeel::borderColor.withAlpha(0.3f));
    g.strokePath(gridLines, juce::PathStrokeType(0.5f));

    // Draw 0 dB line
    float zeroDbY = juce::jmap(0.0f, -24.0f, 24.0f, bounds.getBottom(), bounds.getY());
    g.setColour(DetroitLookAndFeel::textMuted);
    g.drawLine(bounds.getX(), zeroDbY, bounds.getRight(), zeroDbY, 0.5f);

    // Draw frequency response
    g.setColour(DetroitLookAndFeel::accentYellow);
    g.strokePath(frequencyResponse, juce::PathStrokeType(2.0f));

    // Labels
    g.setColour(DetroitLookAndFeel::textSecondary);
    g.setFont(DetroitLookAndFeel::getDefaultFont(10.0f));
    g.drawText("Frequency (Hz)", bounds.removeFromBottom(16), juce::Justification::centred, true);
    g.drawText("Gain (dB)", juce::Rectangle<int>(bounds.getX() - 50, bounds.getY(), 48, bounds.getHeight()),
               juce::Justification::centredRight, true);

    // Frequency markers
    float freqs[] = { 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000 };
    for (float f : freqs)
    {
        float x = juce::jmap(std::log10(f / 20.0f), 0.0f, std::log10(1000.0f), bounds.getX(), bounds.getRight());
        g.setColour(DetroitLookAndFeel::textMuted);
        g.drawVerticalLine(x, bounds.getBottom() - 4, bounds.getBottom(), 0.5f);
        g.setFont(DetroitLookAndFeel::getMonoFont(8.0f));
        g.drawText(juce::String(static_cast<int>(f)), juce::Rectangle<int>(static_cast<int>(x) - 20, static_cast<int>(bounds.getBottom()) - 16, 40, 16),
                   juce::Justification::centred, true);
    }
}

void EQVisualizer::resized()
{
    rebuildFrequencyResponse();
    rebuildGridLines();
}

void EQVisualizer::timerCallback()
{
    repaint();
}

void EQVisualizer::setEQData(float lowFreqValue, float lowGainValue, float midFreqValue, float midGainValue, float midQValue,
                             float highFreqValue, float highGainValue, bool enabledValue)
{
    lowFreq = lowFreqValue;
    lowGain = lowGainValue;
    midFreq = midFreqValue;
    midGain = midGainValue;
    midQ = midQValue;
    highFreq = highFreqValue;
    highGain = highGainValue;
    enabled = enabledValue;
    rebuildFrequencyResponse();
}

void EQVisualizer::rebuildFrequencyResponse()
{
    frequencyResponse.clear();
    auto bounds = getLocalBounds().toFloat().reduced(8.0f);

    const int numPoints = 200;
    for (int i = 0; i <= numPoints; ++i)
    {
        // Logarithmic frequency spacing
        float logFreq = std::log10(20.0f) + (std::log10(20000.0f) - std::log10(20.0f)) * i / numPoints;
        float freq = std::pow(10.0f, logFreq);

        // Calculate combined response of 3 bands
        float w = 2.0f * juce::MathConstants<float>::pi * freq / 44100.0f;
        float cosw = std::cos(w);
        float sinw = std::sin(w);
        float cos2w = std::cos(2.0f * w);
        float sin2w = std::sin(2.0f * w);

        std::complex<float> z1(cosw, -sinw);
        std::complex<float> z2(cos2w, -sin2w);

        // We need the actual filter coefficients - for now approximate
        // This is a simplified version - in production you'd pass the actual coefficients
        float gainDb = 0.0f;

        // Low shelf approximation
        if (freq < lowFreq * 2.0f)
        {
            float ratio = freq / lowFreq;
            gainDb += lowGain * (1.0f - ratio * 0.5f);
        }

        // Mid peaking
        float midRatio = freq / midFreq;
        float midDist = std::abs(std::log10(midRatio));
        if (midDist < 1.0f / midQ)
        {
            gainDb += midGain * (1.0f - midDist * midQ);
        }

        // High shelf approximation
        if (freq > highFreq * 0.5f)
        {
            float ratio = highFreq / freq;
            gainDb += highGain * (1.0f - ratio * 0.5f);
        }

        float x = juce::jmap(logFreq, std::log10(20.0f), std::log10(20000.0f), bounds.getX(), bounds.getRight());
        float y = juce::jmap(gainDb, -24.0f, 24.0f, bounds.getBottom(), bounds.getY());

        if (i == 0)
            frequencyResponse.startNewSubPath(x, y);
        else
            frequencyResponse.lineTo(x, y);
    }
}

void EQVisualizer::rebuildGridLines()
{
    gridLines.clear();
    auto bounds = getLocalBounds().toFloat().reduced(8.0f);

    // Horizontal grid lines (-24, -12, 0, +12, +24)
    for (int i = -2; i <= 2; ++i)
    {
        float db = i * 12.0f;
        float y = juce::jmap(db, -24.0f, 24.0f, bounds.getBottom(), bounds.getY());
        gridLines.startNewSubPath(bounds.getX(), y);
        gridLines.lineTo(bounds.getRight(), y);
    }

    // Vertical grid lines (logarithmic decades)
    float decades[] = { 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000 };
    for (float f : decades)
    {
        float x = juce::jmap(std::log10(f / 20.0f), 0.0f, std::log10(1000.0f), bounds.getX(), bounds.getRight());
        gridLines.startNewSubPath(x, bounds.getY());
        gridLines.lineTo(x, bounds.getBottom());
    }
}

// ============================================================================
// WaveformVisualizer
// ============================================================================

WaveformVisualizer::WaveformVisualizer()
{
}

void WaveformVisualizer::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced(4.0f);

    g.setColour(DetroitLookAndFeel::backgroundDark);
    g.fillRect(bounds);
    g.setColour(DetroitLookAndFeel::borderColor);
    g.drawRect(bounds, 1.0f);

    if (waveformData.getNumSamples() == 0)
        return;

    g.setColour(DetroitLookAndFeel::accentYellow);

    // Draw waveform
    int numSamples = waveformData.getNumSamples();
    int channel = 0;
    const float* data = waveformData.getReadPointer(channel);

    float scale = bounds.getHeight() * 0.4f;
    float centerY = bounds.getCentreY();

    juce::Path path;
    path.startNewSubPath(bounds.getX(), centerY);

    int step = juce::jmax(1, numSamples / bounds.getWidth());
    for (int x = 0; x < bounds.getWidth(); ++x)
    {
        int idx = x * step;
        if (idx < numSamples)
        {
            float y = centerY - data[idx] * scale;
            path.lineTo(bounds.getX() + x, y);
        }
    }

    g.strokePath(path, juce::PathStrokeType(1.0f));
}

void WaveformVisualizer::setWaveform(const juce::AudioBuffer<float>& buffer)
{
    waveformData.makeCopyOf(buffer);
    repaint();
}