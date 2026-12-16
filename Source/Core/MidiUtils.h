#pragma once

#include <JuceHeader.h>

namespace MidiUtils
{
    // Convert MIDI note number to note name (e.g., 60 -> "C3")
    juce::String noteNumberToName(int noteNumber, bool useSharps = true);

    // Convert note name to MIDI note number (e.g., "C3" -> 60)
    int noteNameToNumber(const juce::String& noteName);

    // Get all note names for a combo box
    juce::StringArray getAllNoteNames(bool useSharps = true);

    // Get note name for display (with octave)
    juce::String getDisplayNoteName(int noteNumber);

    // Quantize position to grid
    float quantizePosition(float position, float gridSize);

    // Apply swing to position
    float applySwing(float position, float swingAmount, float gridSize = 0.25f);

    // Convert beats to samples
    int64_t beatsToSamples(float beats, double bpm, double sampleRate);

    // Convert samples to beats
    float samplesToBeats(int64_t samples, double bpm, double sampleRate);

    // Create MIDI file from pattern
    juce::MidiFile createMidiFromPattern(const juce::Array<float>& positions,
                                         const juce::Array<int>& notes,
                                         const juce::Array<float>& velocities,
                                         float patternLengthBeats,
                                         int ticksPerQuarter = 480);
}