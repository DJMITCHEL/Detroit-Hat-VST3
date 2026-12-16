#include "PatternManager.h"
#include "Parameters.h"

void Pattern::addHit(const PatternHit& hit)
{
    hits.add(hit);
    sortHitsByPosition();
}

void Pattern::removeHit(int index)
{
    if (index >= 0 && index < hits.size())
        hits.remove(index);
}

void Pattern::clearHits()
{
    hits.clear();
}

void Pattern::sortHitsByPosition()
{
    hits.sort([](const PatternHit& a, const PatternHit& b) {
        return a.position < b.position;
    });
}

void Pattern::quantize(float gridResolution)
{
    for (auto& hit : hits)
    {
        float quantized = std::round(hit.position / gridResolution) * gridResolution;
        // Clamp to pattern length
        quantized = juce::jlimit(0.0f, lengthInBeats - 0.001f, quantized);
        hit.position = quantized;
    }
    sortHitsByPosition();
}

void Pattern::correctNotesTo(int targetNote)
{
    for (auto& hit : hits)
    {
        hit.noteNumber = targetNote;
    }
}

void Pattern::transpose(int semitones)
{
    for (auto& hit : hits)
    {
        hit.noteNumber = juce::jlimit(0, 127, hit.noteNumber + semitones);
    }
    rootNote = juce::jlimit(0, 127, rootNote + semitones);
}

void Pattern::humanize(float amount)
{
    for (auto& hit : hits)
    {
        float variation = (juce::Random::getSystemRandom().nextFloat() * 2.0f - 1.0f) * amount;
        hit.position = juce::jmax(0.0f, hit.position + variation);
        hit.velocity = juce::jlimit(0.0f, 1.0f, hit.velocity + variation * 0.5f);
    }
    sortHitsByPosition();
}

const PatternHit* Pattern::getHitAtPosition(float position, float tolerance) const
{
    for (const auto& hit : hits)
    {
        if (std::abs(hit.position - position) < tolerance)
            return &hit;
    }
    return nullptr;
}

juce::ValueTree Pattern::toValueTree() const
{
    juce::ValueTree tree("PATTERN");
    tree.setProperty("name", patternName, nullptr);
    tree.setProperty("length", lengthInBeats, nullptr);
    tree.setProperty("swing", swingAmount, nullptr);
    tree.setProperty("rootNote", rootNote, nullptr);

    for (const auto& hit : hits)
    {
        juce::ValueTree hitTree("HIT");
        hitTree.setProperty("position", hit.position, nullptr);
        hitTree.setProperty("note", hit.noteNumber, nullptr);
        hitTree.setProperty("velocity", hit.velocity, nullptr);
        hitTree.setProperty("sampleIndex", hit.sampleIndex, nullptr);
        hitTree.setProperty("sampleStart", hit.sampleStart, nullptr);
        hitTree.setProperty("sampleLength", hit.sampleLength, nullptr);
        hitTree.setProperty("sampleReverse", hit.sampleReverse, nullptr);
        hitTree.setProperty("volume", hit.volume, nullptr);
        hitTree.setProperty("pan", hit.pan, nullptr);
        hitTree.setProperty("pitch", hit.pitch, nullptr);
        hitTree.setProperty("fine", hit.fine, nullptr);
        hitTree.setProperty("start", hit.start, nullptr);
        hitTree.setProperty("length", hit.length, nullptr);
        hitTree.setProperty("mute", hit.mute, nullptr);
        hitTree.setProperty("solo", hit.solo, nullptr);
        hitTree.setProperty("fxBypass", hit.fxBypass, nullptr);
        tree.addChild(hitTree, -1, nullptr);
    }

    return tree;
}

Pattern Pattern::fromValueTree(const juce::ValueTree& tree)
{
    Pattern pattern;
    if (!tree.hasType("PATTERN"))
        return pattern;

    pattern.patternName = tree.getProperty("name", "Untitled").toString();
    pattern.lengthInBeats = tree.getProperty("length", 16.0f);
    pattern.swingAmount = tree.getProperty("swing", 0.0f);
    pattern.rootNote = tree.getProperty("rootNote", 42);

    for (const auto& hitTree : tree)
    {
        if (hitTree.hasType("HIT"))
        {
            PatternHit hit;
            hit.position = hitTree.getProperty("position", 0.0f);
            hit.noteNumber = hitTree.getProperty("note", 42);
            hit.velocity = hitTree.getProperty("velocity", 1.0f);
            hit.sampleIndex = hitTree.getProperty("sampleIndex", 0);
            hit.sampleStart = hitTree.getProperty("sampleStart", 0.0f);
            hit.sampleLength = hitTree.getProperty("sampleLength", 1.0f);
            hit.sampleReverse = hitTree.getProperty("sampleReverse", false);
            hit.volume = hitTree.getProperty("volume", 0.0f);
            hit.pan = hitTree.getProperty("pan", 0.0f);
            hit.pitch = hitTree.getProperty("pitch", 0.0f);
            hit.fine = hitTree.getProperty("fine", 0.0f);
            hit.start = hitTree.getProperty("start", 0.0f);
            hit.length = hitTree.getProperty("length", 1.0f);
            hit.mute = hitTree.getProperty("mute", false);
            hit.solo = hitTree.getProperty("solo", false);
            hit.fxBypass = hitTree.getProperty("fxBypass", false);
            pattern.hits.add(hit);
        }
    }

    pattern.sortHitsByPosition();
    return pattern;
}

Pattern Pattern::createCopy() const
{
    Pattern copy = fromValueTree(toValueTree());
    copy.patternName = patternName + " (Copy)";
    return copy;
}

// ============================================================================
// PatternManager Implementation
// ============================================================================

PatternManager::PatternManager(Parameters& params)
    : parameters(params)
{
    createDefaultPatterns();
    updateParametersFromPattern();
}

void PatternManager::addPattern(std::unique_ptr<Pattern> pattern)
{
    patterns.add(pattern.release());
    if (patterns.size() == 1)
    {
        currentPatternIndex = 0;
        if (onCurrentPatternChanged)
            onCurrentPatternChanged(0);
    }
    if (onPatternChanged)
        onPatternChanged();
}

void PatternManager::removePattern(int index)
{
    if (index >= 0 && index < patterns.size())
    {
        patterns.remove(index);
        if (currentPatternIndex >= patterns.size())
            currentPatternIndex = juce::jmax(0, patterns.size() - 1);

        if (onCurrentPatternChanged)
            onCurrentPatternChanged(currentPatternIndex);
        if (onPatternChanged)
            onPatternChanged();
    }
}

void PatternManager::clearPatterns()
{
    patterns.clear();
    currentPatternIndex = 0;
    if (onPatternChanged)
        onPatternChanged();
}

Pattern* PatternManager::getPattern(int index)
{
    if (index >= 0 && index < patterns.size())
        return patterns[index];
    return nullptr;
}

const Pattern* PatternManager::getPattern(int index) const
{
    if (index >= 0 && index < patterns.size())
        return patterns[index];
    return nullptr;
}

Pattern* PatternManager::getCurrentPattern()
{
    return getPattern(currentPatternIndex);
}

const Pattern* PatternManager::getCurrentPattern() const
{
    return getPattern(currentPatternIndex);
}

void PatternManager::setCurrentPattern(int index)
{
    if (index >= 0 && index < patterns.size() && index != currentPatternIndex)
    {
        currentPatternIndex = index;
        updateParametersFromPattern();
        if (onCurrentPatternChanged)
            onCurrentPatternChanged(index);
        if (onPatternChanged)
            onPatternChanged();
    }
}

void PatternManager::duplicateCurrentPattern()
{
    Pattern* current = getCurrentPattern();
    if (current)
    {
        auto copy = std::make_unique<Pattern>(current->createCopy());
        addPattern(std::move(copy));
        setCurrentPattern(patterns.size() - 1);
    }
}

void PatternManager::createNewPattern(const juce::String& name)
{
    auto pattern = std::make_unique<Pattern>(name);
    pattern->lengthInBeats = parameters.apvts.getRawParameterValue(ParamID::patternLength)->load();
    pattern->swingAmount = parameters.apvts.getRawParameterValue(ParamID::swingAmount)->load();
    pattern->rootNote = parameters.apvts.getRawParameterValue(ParamID::noteNumber)->load();
    addPattern(std::move(pattern));
    setCurrentPattern(patterns.size() - 1);
}

void PatternManager::importMidiFile(const juce::File& file)
{
    juce::MidiFile midiFile;
    if (midiFile.readFrom(file))
    {
        importMidiData(midiFile);
    }
}

void PatternManager::importMidiData(const juce::MidiFile& midiFile)
{
    auto newPattern = std::make_unique<Pattern>("Imported MIDI");

    // Use first track or merge all tracks
    for (int track = 0; track < midiFile.getNumTracks(); ++track)
    {
        const juce::MidiMessageSequence* sequence = midiFile.getTrack(track);
        if (sequence == nullptr)
            continue;

        for (int i = 0; i < sequence->getNumEvents(); ++i)
        {
            const juce::MidiMessageMetadata& metadata = sequence->getEventPointer(i);
            const juce::MidiMessage& msg = metadata.message;

            if (msg.isNoteOn() && msg.getVelocity() > 0)
            {
                // Convert tick position to beats
                double ticksPerBeat = midiFile.getTimeFormat() == juce::MidiFile::ticksPerBeat
                    ? midiFile.getTicksPerQuarterNote() : 480.0;

                float positionInBeats = static_cast<float>(msg.getTimeStamp() / ticksPerBeat);
                float velocity = msg.getVelocity() / 127.0f;

                PatternHit hit(positionInBeats, msg.getNoteNumber(), velocity);
                newPattern->addHit(hit);
            }
        }
    }

    newPattern->sortHitsByPosition();

    // Set pattern length to encompass all hits
    if (newPattern->hits.size() > 0)
    {
        float lastHit = newPattern->hits.getLast().position;
        newPattern->lengthInBeats = std::ceil(lastHit / 4.0f) * 4.0f; // Round to nearest bar
        newPattern->lengthInBeats = juce::jmax(newPattern->lengthInBeats, 4.0f);
    }

    addPattern(std::move(newPattern));
    setCurrentPattern(patterns.size() - 1);
}

juce::MidiFile PatternManager::exportCurrentPatternToMidi() const
{
    juce::MidiFile midiFile;
    midiFile.setTicksPerQuarterNote(480);

    juce::MidiMessageSequence sequence;
    const Pattern* pattern = getCurrentPattern();

    if (pattern)
    {
        for (const auto& hit : pattern->hits)
        {
            // Convert beats to ticks
            int64_t tickPosition = static_cast<int64_t>(hit.position * 480.0);
            uint8_t velocity = static_cast<uint8_t>(hit.velocity * 127.0f);

            juce::MidiMessage noteOn = juce::MidiMessage::noteOn(1, hit.noteNumber, velocity);
            noteOn.setTimeStamp(tickPosition);
            sequence.addEvent(noteOn);

            // Note off after a short duration
            juce::MidiMessage noteOff = juce::MidiMessage::noteOff(1, hit.noteNumber, 0);
            noteOff.setTimeStamp(tickPosition + 120); // 1/4 beat
            sequence.addEvent(noteOff);
        }
    }

    midiFile.addTrack(sequence);
    return midiFile;
}

void PatternManager::updateParametersFromPattern()
{
    Pattern* pattern = getCurrentPattern();
    if (!pattern)
        return;

    // Update pattern-level parameters
    parameters.apvts.getParameter(ParamID::patternLength)
        ->setValueNotifyingHost(pattern->lengthInBeats / 32.0f); // Normalized 0-1 for 1-32 beats
    parameters.apvts.getParameter(ParamID::swingAmount)
        ->setValueNotifyingHost(pattern->swingAmount);
    parameters.apvts.getParameter(ParamID::noteNumber)
        ->setValueNotifyingHost(static_cast<float>(pattern->rootNote) / 127.0f);
}

void PatternManager::updatePatternFromParameters()
{
    Pattern* pattern = getCurrentPattern();
    if (!pattern)
        return;

    pattern->lengthInBeats = 1.0f + parameters.apvts.getRawParameterValue(ParamID::patternLength)->load() * 31.0f;
    pattern->swingAmount = parameters.apvts.getRawParameterValue(ParamID::swingAmount)->load();
    pattern->rootNote = static_cast<int>(parameters.apvts.getRawParameterValue(ParamID::noteNumber)->load() * 127.0f);
}

float PatternManager::applySwing(float position, float swingAmount) const
{
    if (swingAmount <= 0.0f)
        return position;

    // Apply swing to even 16th notes (positions at 0.25, 0.75, 1.25, etc.)
    float sixteenth = std::floor(position * 4.0f) / 4.0f;
    float nextSixteenth = sixteenth + 0.25f;

    // Check if we're on an "even" 16th (2nd, 4th, 6th, etc. in each beat)
    int sixteenthIndex = static_cast<int>(std::round(position * 4.0f));
    if (sixteenthIndex % 2 == 1) // Odd 16th notes get delayed
    {
        float swingOffset = 0.25f * swingAmount * 0.5f; // Max 1/8 note delay
        return position + swingOffset;
    }

    return position;
}

float PatternManager::getQuantizeGrid(float patternLength) const
{
    // Default to 1/16 note grid
    return 0.25f;
}

juce::ValueTree PatternManager::toValueTree() const
{
    juce::ValueTree tree("PATTERN_MANAGER");
    tree.setProperty("currentIndex", currentPatternIndex, nullptr);

    for (int i = 0; i < patterns.size(); ++i)
    {
        tree.addChild(patterns[i]->toValueTree(), -1, nullptr);
    }

    return tree;
}

void PatternManager::fromValueTree(const juce::ValueTree& tree)
{
    if (!tree.hasType("PATTERN_MANAGER"))
        return;

    patterns.clear();
    currentPatternIndex = tree.getProperty("currentIndex", 0);

    for (const auto& patternTree : tree)
    {
        if (patternTree.hasType("PATTERN"))
        {
            auto pattern = std::make_unique<Pattern>(Pattern::fromValueTree(patternTree));
            patterns.add(pattern.release());
        }
    }

    // Clamp current index
    currentPatternIndex = juce::jlimit(0, patterns.size() - 1, currentPatternIndex);

    if (onPatternChanged)
        onPatternChanged();
    if (onCurrentPatternChanged)
        onCurrentPatternChanged(currentPatternIndex);
}

void PatternManager::createDefaultPatterns()
{
    // Pattern 1: Basic 16th note closed hat
    {
        auto pattern = std::make_unique<Pattern>("Basic 16th");
        pattern->lengthInBeats = 16.0f;
        pattern->rootNote = 42;

        for (int bar = 0; bar < 4; ++bar)
        {
            for (int i = 0; i < 16; ++i)
            {
                float pos = bar * 4.0f + i * 0.25f;
                float vel = (i % 4 == 0) ? 1.0f : 0.7f; // Accent on downbeats
                PatternHit hit(pos, 42, vel);
                pattern->addHit(hit);
            }
        }
        addPattern(std::move(pattern));
    }

    // Pattern 2: Trap style with 32nd notes
    {
        auto pattern = std::make_unique<Pattern>("Trap 32nd");
        pattern->lengthInBeats = 8.0f;
        pattern->rootNote = 42;

        for (int bar = 0; bar < 2; ++bar)
        {
            float barStart = bar * 4.0f;
            // Downbeats
            for (int i = 0; i < 4; ++i)
            {
                PatternHit hit(barStart + i * 1.0f, 42, 1.0f);
                pattern->addHit(hit);
            }
            // Fast 32nd roll on beat 4
            for (int i = 0; i < 8; ++i)
            {
                PatternHit hit(barStart + 3.0f + i * 0.125f, 42, 0.5f + i * 0.05f);
                pattern->addHit(hit);
            }
        }
        addPattern(std::move(pattern));
    }

    // Pattern 3: Detroit style - open/closed alternating
    {
        auto pattern = std::make_unique<Pattern>("Detroit Groove");
        pattern->lengthInBeats = 16.0f;
        pattern->rootNote = 42;

        for (int bar = 0; bar < 4; ++bar)
        {
            float barStart = bar * 4.0f;
            // Closed hats on 16ths
            for (int i = 0; i < 16; ++i)
            {
                float pos = barStart + i * 0.25f;
                float vel = (i % 4 == 0) ? 0.9f : (i % 2 == 0) ? 0.6f : 0.4f;
                PatternHit hit(pos, 42, vel);
                pattern->addHit(hit);
            }
            // Open hat on beat 3
            PatternHit openHit(barStart + 2.0f, 46, 0.8f); // A#1 open hat
            openHit.length = 0.5f;
            pattern->addHit(openHit);
        }
        addPattern(std::move(pattern));
    }

    // Pattern 4: Minimal - just downbeats
    {
        auto pattern = std::make_unique<Pattern>("Minimal");
        pattern->lengthInBeats = 16.0f;
        pattern->rootNote = 42;

        for (int bar = 0; bar < 4; ++bar)
        {
            for (int i = 0; i < 4; ++i)
            {
                PatternHit hit(bar * 4.0f + i * 1.0f, 42, 1.0f);
                pattern->addHit(hit);
            }
        }
        addPattern(std::move(pattern));
    }

    // Pattern 5: Half-time feel
    {
        auto pattern = std::make_unique<Pattern>("Half-Time");
        pattern->lengthInBeats = 16.0f;
        pattern->rootNote = 42;

        for (int bar = 0; bar < 4; ++bar)
        {
            float barStart = bar * 4.0f;
            // Hits on 1 and 3
            PatternHit hit1(barStart, 42, 1.0f);
            PatternHit hit3(barStart + 2.0f, 42, 0.8f);
            pattern->addHit(hit1);
            pattern->addHit(hit3);

            // 16th notes on beat 4
            for (int i = 0; i < 4; ++i)
            {
                PatternHit hit(barStart + 3.0f + i * 0.25f, 42, 0.6f);
                pattern->addHit(hit);
            }
        }
        addPattern(std::move(pattern));
    }
}