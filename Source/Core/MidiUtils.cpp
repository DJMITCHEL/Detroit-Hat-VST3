#include "MidiUtils.h"

namespace MidiUtils
{
    juce::String noteNumberToName(int noteNumber, bool useSharps)
    {
        if (noteNumber < 0 || noteNumber > 127)
            return "---";

        static const juce::String sharpNames[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
        static const juce::String flatNames[12] = { "C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B" };

        const juce::String* names = useSharps ? sharpNames : flatNames;
        int octave = (noteNumber / 12) - 1;
        int note = noteNumber % 12;

        return names[note] + juce::String(octave);
    }

    int noteNameToNumber(const juce::String& noteName)
    {
        if (noteName.isEmpty() || noteName.length() < 2)
            return 60;

        juce::String note = noteName.substring(0, noteName.length() - 1).toUpperCase();
        juce::String octaveStr = noteName.substring(noteName.length() - 1);

        static const juce::String sharpNames[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
        static const juce::String flatNames[12] = { "C", "DB", "D", "EB", "E", "F", "GB", "G", "AB", "A", "BB", "B" };

        int noteIndex = -1;
        for (int i = 0; i < 12; ++i)
        {
            if (sharpNames[i] == note || flatNames[i] == note)
            {
                noteIndex = i;
                break;
            }
        }

        if (noteIndex == -1)
            return 60;

        int octave = octaveStr.getIntValue();
        return (octave + 1) * 12 + noteIndex;
    }

    juce::StringArray getAllNoteNames(bool useSharps)
    {
        juce::StringArray names;
        for (int i = 0; i <= 127; ++i)
        {
            names.add(noteNumberToName(i, useSharps));
        }
        return names;
    }

    juce::String getDisplayNoteName(int noteNumber)
    {
        return noteNumberToName(noteNumber, true);
    }

    float quantizePosition(float position, float gridSize)
    {
        if (gridSize <= 0.0f)
            return position;

        return std::round(position / gridSize) * gridSize;
    }

    float applySwing(float position, float swingAmount, float gridSize)
    {
        if (swingAmount <= 0.0f)
            return position;

        // Apply swing to even grid positions (2nd, 4th, 6th, etc. in each beat)
        int gridIndex = static_cast<int>(std::round(position / gridSize));
        if (gridIndex % 2 == 1) // Odd grid positions get delayed
        {
            float swingOffset = gridSize * swingAmount * 0.5f;
            return position + swingOffset;
        }

        return position;
    }

    int64_t beatsToSamples(float beats, double bpm, double sampleRate)
    {
        double secondsPerBeat = 60.0 / bpm;
        return static_cast<int64_t>(beats * secondsPerBeat * sampleRate);
    }

    float samplesToBeats(int64_t samples, double bpm, double sampleRate)
    {
        double secondsPerBeat = 60.0 / bpm;
        return static_cast<float>(samples / (secondsPerBeat * sampleRate));
    }

    juce::MidiFile createMidiFromPattern(const juce::Array<float>& positions,
                                         const juce::Array<int>& notes,
                                         const juce::Array<float>& velocities,
                                         float patternLengthBeats,
                                         int ticksPerQuarter)
    {
        juce::MidiFile midiFile;
        midiFile.setTicksPerQuarterNote(ticksPerQuarter);

        juce::MidiMessageSequence sequence;

        int numHits = juce::jmin(positions.size(), juce::jmin(notes.size(), velocities.size()));

        for (int i = 0; i < numHits; ++i)
        {
            int64_t tickPosition = static_cast<int64_t>(positions[i] * ticksPerQuarter);
            uint8_t velocity = static_cast<uint8_t>(juce::jlimit(1, 127, static_cast<int>(velocities[i] * 127.0f)));
            int note = juce::jlimit(0, 127, notes[i]);

            juce::MidiMessage noteOn = juce::MidiMessage::noteOn(1, note, velocity);
            noteOn.setTimeStamp(tickPosition);
            sequence.addEvent(noteOn);

            // Note off after 1/4 beat (adjustable)
            juce::MidiMessage noteOff = juce::MidiMessage::noteOff(1, note, 0);
            noteOff.setTimeStamp(tickPosition + ticksPerQuarter / 4);
            sequence.addEvent(noteOff);
        }

        midiFile.addTrack(sequence);
        return midiFile;
    }
}