#pragma once

#include <JuceHeader.h>

class Saturation
{
public:
    enum class Type
    {
        SoftClip = 0,
        Tube = 1,
        Tape = 2,
        HardClip = 3
    };

    Saturation() = default;
    ~Saturation() = default;

    void prepare(double sampleRate);
    void reset();

    void setDrive(float driveDb);    // 0 to 24 dB
    void setMix(float mix);           // 0 to 1
    void setType(Type type);
    void setEnabled(bool enabled);

    void processMono(float* samples, int numSamples);
    void processStereo(float* left, float* right, int numSamples);

private:
    double sampleRate = 44100.0;
    float drive = 1.0f;      // Linear gain
    float mix = 0.5f;        // Dry/wet mix
    Type currentType = Type::SoftClip;
    bool enabled = true;

    // Tube emulation state
    float tubeState = 0.0f;

    // Tape emulation state
    float tapeState = 0.0f;

    // Processing functions
    float processSoftClip(float x) const;
    float processTube(float x);
    float processTape(float x);
    float processHardClip(float x) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Saturation)
};