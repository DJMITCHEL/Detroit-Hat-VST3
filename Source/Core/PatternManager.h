#pragma once

#include <JuceHeader.h>
#include "Parameters.h"
#include "MidiUtils.h"

struct PatternHit
{
    // Timing (in beats, 0 = start of pattern)
    float position = 0.0f;

    // Note
    int noteNumber = 42; // F#1 default closed hi-hat
    float velocity = 1.0f;

    // Sample
    int sampleIndex = 0;
    float sampleStart = 0.0f;  // 0.0 - 1.0
    float sampleLength = 1.0f; // 0.0 - 1.0
    bool sampleReverse = false;

    // Per-hit parameters
    float volume = 0.0f;    // dB, -60 to +12
    float pan = 0.0f;       // -1 to 1
    float pitch = 0.0f;     // semitones, -24 to +24
    float fine = 0.0f;      // cents, -50 to +50
    float start = 0.0f;     // sample start offset 0-1
    float length = 1.0f;    // sample length 0-1
    bool mute = false;
    bool solo = false;
    bool fxBypass = false;

    // Runtime (not saved)
    mutable int64_t lastTriggerSample = -1;

    PatternHit() = default;
    PatternHit(float pos, int note, float vel)
        : position(pos), noteNumber(note), velocity(vel) {}

    bool operator==(const PatternHit& other) const
    {
        return position == other.position && noteNumber == other.noteNumber;
    }
};

class Pattern
{
public:
    Pattern() = default;
    explicit Pattern(const juce::String& name) : patternName(name) {}

    juce::String patternName = "Untitled";
    juce::Array<PatternHit> hits;
    float lengthInBeats = 16.0f;
    float swingAmount = 0.0f;
    int rootNote = 42;

    void addHit(const PatternHit& hit);
    void removeHit(int index);
    void clearHits();
    void sortHitsByPosition();

    // Quantize all hits to grid
    void quantize(float gridResolution = 0.25f); // 1/16 note default

    // Correct all hits to root note
    void correctNotesTo(int targetNote);

    // Transpose all hits
    void transpose(int semitones);

    // Humanize (add slight random variation)
    void humanize(float amount = 0.02f);

    // Get hit at position (for playback)
    const PatternHit* getHitAtPosition(float position, float tolerance = 0.001f) const;

    // Serialization
    juce::ValueTree toValueTree() const;
    static Pattern fromValueTree(const juce::ValueTree& tree);

    // Deep copy
    Pattern createCopy() const;
};

class PatternManager
{
public:
    PatternManager(Parameters& params);
    ~PatternManager() = default;

    // Pattern management
    void addPattern(std::unique_ptr<Pattern> pattern);
    void removePattern(int index);
    void clearPatterns();
    int getNumPatterns() const { return patterns.size(); }
    Pattern* getPattern(int index);
    const Pattern* getPattern(int index) const;
    Pattern* getCurrentPattern();
    const Pattern* getCurrentPattern() const;
    void setCurrentPattern(int index);
    int getCurrentPatternIndex() const { return currentPatternIndex; }

    // Pattern operations
    void duplicateCurrentPattern();
    void createNewPattern(const juce::String& name = "New Pattern");
    void importMidiFile(const juce::File& file);
    void importMidiData(const juce::MidiFile& midiFile);

    // MIDI export
    juce::MidiFile exportCurrentPatternToMidi() const;

    // Parameter sync
    void updateParametersFromPattern();
    void updatePatternFromParameters();

    // Swing processing
    float applySwing(float position, float swingAmount) const;

    // Quantization grid
    float getQuantizeGrid(float patternLength) const;

    // Serialization
    juce::ValueTree toValueTree() const;
    void fromValueTree(const juce::ValueTree& tree);

    // Callbacks
    std::function<void()> onPatternChanged;
    std::function<void(int)> onCurrentPatternChanged;

private:
    Parameters& parameters;
    juce::OwnedArray<Pattern> patterns;
    int currentPatternIndex = 0;

    // Default patterns
    void createDefaultPatterns();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PatternManager)
};