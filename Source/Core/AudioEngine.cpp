#include "AudioEngine.h"

AudioEngine::AudioEngine(Parameters& params, PatternManager& patternMgr, SampleManager& sampleMgr)
    : parameters(params), patternManager(patternMgr), sampleManager(sampleMgr)
{
}

void AudioEngine::prepare(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    this->samplesPerBlock = samplesPerBlock;

    saturation.prepare(sampleRate);
    compressor.prepare(sampleRate);
    eq.prepare(sampleRate);

    // Reset voices
    for (auto& voice : voices)
        voice.stop();

    patternPositionBeats = 0.0;
    lastProcessTime = 0.0;
    wasPlaying = false;

    refreshParameterCache();
}

void AudioEngine::reset()
{
    for (auto& voice : voices)
        voice.stop();

    saturation.reset();
    compressor.reset();
    eq.reset();

    patternPositionBeats = 0.0;
    lastProcessTime = 0.0;
    wasPlaying = false;
}

void AudioEngine::refreshParameterCache()
{
    // Called from message thread - update atomic values
    cachedMasterVolume.store(juce::Decibels::decibelsToGain(parameters.apvts.getRawParameterValue(ParamID::masterVolume)->load()));
    cachedMasterPan.store(parameters.apvts.getRawParameterValue(ParamID::masterPan)->load());
    cachedSwingAmount.store(parameters.apvts.getRawParameterValue(ParamID::swingAmount)->load());
    cachedPatternLengthBeats.store(static_cast<int>(1.0f + parameters.apvts.getRawParameterValue(ParamID::patternLength)->load() * 31.0f));
    cachedRootNote.store(static_cast<int>(parameters.apvts.getRawParameterValue(ParamID::noteNumber)->load() * 127.0f));
    cachedQuantizeEnabled.store(parameters.apvts.getRawParameterValue(ParamID::quantizeEnabled)->load() > 0.5f);
    cachedCorrectNotesEnabled.store(parameters.apvts.getRawParameterValue(ParamID::correctNotes)->load() > 0.5f);
    cachedSampleIndex.store(static_cast<int>(parameters.apvts.getRawParameterValue(ParamID::sampleIndex)->load() * 127.0f));
    cachedSampleStart.store(parameters.apvts.getRawParameterValue(ParamID::sampleStart)->load());
    cachedSampleLength.store(parameters.apvts.getRawParameterValue(ParamID::sampleLength)->load());
    cachedSampleReverse.store(parameters.apvts.getRawParameterValue(ParamID::sampleReverse)->load() > 0.5f);

    // Saturation
    cachedSaturationEnabled.store(parameters.apvts.getRawParameterValue(ParamID::saturationEnabled)->load() > 0.5f);
    cachedSaturationDrive.store(parameters.apvts.getRawParameterValue(ParamID::saturationDrive)->load());
    cachedSaturationMix.store(parameters.apvts.getRawParameterValue(ParamID::saturationMix)->load());
    cachedSaturationType.store(static_cast<int>(parameters.apvts.getRawParameterValue(ParamID::saturationType)->load()));

    // Update effects
    saturation.setDrive(parameters.apvts.getRawParameterValue(ParamID::saturationDrive)->load());
    saturation.setMix(parameters.apvts.getRawParameterValue(ParamID::saturationMix)->load());
    saturation.setType(static_cast<Saturation::Type>(static_cast<int>(parameters.apvts.getRawParameterValue(ParamID::saturationType)->load())));

    compressor.setThreshold(parameters.apvts.getRawParameterValue(ParamID::compThreshold)->load());
    compressor.setRatio(parameters.apvts.getRawParameterValue(ParamID::compRatio)->load());
    compressor.setAttack(parameters.apvts.getRawParameterValue(ParamID::compAttack)->load());
    compressor.setRelease(parameters.apvts.getRawParameterValue(ParamID::compRelease)->load());
    compressor.setKnee(parameters.apvts.getRawParameterValue(ParamID::compKnee)->load());
    compressor.setMakeupGain(parameters.apvts.getRawParameterValue(ParamID::compMakeup)->load());
    compressor.setMix(parameters.apvts.getRawParameterValue(ParamID::compMix)->load());
    compressor.setEnabled(parameters.apvts.getRawParameterValue(ParamID::compEnabled)->load() > 0.5f);

    eq.setLowFreq(parameters.apvts.getRawParameterValue(ParamID::eqLowFreq)->load());
    eq.setLowGain(parameters.apvts.getRawParameterValue(ParamID::eqLowGain)->load());
    eq.setMidFreq(parameters.apvts.getRawParameterValue(ParamID::eqMidFreq)->load());
    eq.setMidGain(parameters.apvts.getRawParameterValue(ParamID::eqMidGain)->load());
    eq.setMidQ(parameters.apvts.getRawParameterValue(ParamID::eqMidQ)->load());
    eq.setHighFreq(parameters.apvts.getRawParameterValue(ParamID::eqHighFreq)->load());
    eq.setHighGain(parameters.apvts.getRawParameterValue(ParamID::eqHighGain)->load());
    eq.setEnabled(parameters.apvts.getRawParameterValue(ParamID::eqEnabled)->load() > 0.5f);
}

void AudioEngine::updateParameters()
{
    refreshParameterCache();
}

void AudioEngine::setTransportInfo(const juce::AudioPlayHead::CurrentPositionInfo* info)
{
    transportInfo = info;
}

void AudioEngine::handleMidiNote(int noteNumber, float velocity, int sampleOffset)
{
    // Optional: Handle MIDI input for live playing
    // For now, we just trigger a hit at the current pattern position
    const Pattern* pattern = patternManager.getCurrentPattern();
    if (pattern && pattern->hits.size() > 0)
    {
        // Find closest hit to trigger
        const PatternHit* hit = pattern->getHitAtPosition(static_cast<float>(patternPositionBeats), 0.125f);
        if (hit)
        {
            triggerHit(*hit, velocity);
        }
    }
}

Voice* AudioEngine::allocateVoice()
{
    // Find inactive voice
    for (int i = 0; i < MAX_VOICES; ++i)
    {
        int idx = (nextVoiceIndex + i) % MAX_VOICES;
        if (!voices[idx].active)
        {
            nextVoiceIndex = (idx + 1) % MAX_VOICES;
            return &voices[idx];
        }
    }

    // All voices busy - steal oldest
    Voice* oldest = &voices[0];
    int oldestTime = INT_MAX;

    for (auto& voice : voices)
    {
        if (voice.active && voice.samplePosition < oldestTime)
        {
            oldestTime = voice.samplePosition;
            oldest = &voice;
        }
    }

    oldest->stop();
    nextVoiceIndex = (static_cast<int>(oldest - voices) + 1) % MAX_VOICES;
    return oldest;
}

void AudioEngine::triggerHit(const PatternHit& hit, float velocity)
{
    // Check mute/solo
    if (hit.mute)
        return;

    // Check solo - if any hit is soloed, only play soloed hits
    const Pattern* pattern = patternManager.getCurrentPattern();
    bool anySolo = false;
    if (pattern)
    {
        for (const auto& h : pattern->hits)
        {
            if (h.solo)
            {
                anySolo = true;
                break;
            }
        }
    }
    if (anySolo && !hit.solo)
        return;

    // Determine sample to use
    int sampleIdx = hit.sampleIndex >= 0 ? hit.sampleIndex : cachedSampleIndex.load();
    const SampleManager::SampleData* sample = sampleManager.getSample(sampleIdx);
    if (!sample || sample->numSamples == 0)
        return;

    // Calculate sample range
    int startSample = static_cast<int>(sample->numSamples * hit.sampleStart);
    int lengthSamples = static_cast<int>(sample->numSamples * hit.sampleLength);
    startSample = juce::jlimit(0, sample->numSamples - 1, startSample);
    lengthSamples = juce::jlimit(1, sample->numSamples - startSample, lengthSamples);

    // Calculate pitch ratio
    float pitchSemitones = hit.pitch + (hit.fine / 100.0f);
    float rateRatio = std::pow(2.0f, pitchSemitones / 12.0f);

    // Calculate volume (dB to linear)
    float volume = juce::Decibels::decibelsToGain(hit.volume) * velocity * hit.velocity;

    // Allocate voice
    Voice* voice = allocateVoice();
    voice->start(sampleIdx, 0, startSample + lengthSamples, rateRatio,
                 hit.sampleReverse, volume, hit.pan);
}

void AudioEngine::processPattern(juce::AudioBuffer<float>& buffer, int numSamples)
{
    if (!transportInfo || !transportInfo->getIsPlaying())
    {
        wasPlaying = false;
        return;
    }

    const Pattern* pattern = patternManager.getCurrentPattern();
    if (!pattern || pattern->hits.size() == 0)
    {
        wasPlaying = true;
        return;
    }

    // Get tempo from transport
    double bpm = 120.0;
    if (transportInfo->getBpm().has_value())
        bpm = transportInfo->getBpm().value();

    // Get position in beats from transport
    double currentPositionBeats = 0.0;
    if (transportInfo->getPositionInBeats().has_value())
    {
        currentPositionBeats = transportInfo->getPositionInBeats().value();
    }
    else if (transportInfo->getTimeInSeconds().has_value())
    {
        // Fallback: calculate from time
        currentPositionBeats = transportInfo->getTimeInSeconds().value() * (bpm / 60.0);
    }

    // Handle loop - pattern position wraps at pattern length
    int patternLengthBeats = cachedPatternLengthBeats.load();
    double patternPosition = std::fmod(currentPositionBeats, static_cast<double>(patternLengthBeats));
    if (patternPosition < 0)
        patternPosition += patternLengthBeats;

    // Calculate swing
    float swingAmount = cachedSwingAmount.load();

    // Check for hits at current position (within one block)
    double samplesPerBeat = (currentSampleRate * 60.0) / bpm;
    double blockDurationBeats = numSamples / samplesPerBeat;

    double checkStart = patternPosition;
    double checkEnd = patternPosition + blockDurationBeats;

    // Handle wrap-around
    if (checkEnd > patternLengthBeats)
    {
        // Check hits in [checkStart, patternLengthBeats) and [0, checkEnd - patternLengthBeats)
        for (const auto& hit : pattern->hits)
        {
            float hitPos = hit.position;
            if (hitPos >= checkStart || hitPos < checkEnd - patternLengthBeats)
            {
                // Apply swing
                float swungPos = patternManager.applySwing(hitPos, swingAmount);
                if ((swungPos >= checkStart && swungPos < patternLengthBeats) ||
                    (swungPos < checkEnd - patternLengthBeats))
                {
                    // Check if we haven't triggered this hit recently
                    if (hit.lastTriggerSample < 0 ||
                        std::abs(lastProcessTime - hit.lastTriggerSample) > numSamples * 2)
                    {
                        const_cast<PatternHit&>(hit).lastTriggerSample = static_cast<int64_t>(lastProcessTime);
                        triggerHit(hit, hit.velocity);
                    }
                }
            }
        }
    }
    else
    {
        // Normal case - no wrap
        for (const auto& hit : pattern->hits)
        {
            float hitPos = hit.position;
            if (hitPos >= checkStart && hitPos < checkEnd)
            {
                // Apply swing
                float swungPos = patternManager.applySwing(hitPos, swingAmount);
                if (swungPos >= checkStart && swungPos < checkEnd)
                {
                    if (hit.lastTriggerSample < 0 ||
                        std::abs(lastProcessTime - hit.lastTriggerSample) > numSamples * 2)
                    {
                        const_cast<PatternHit&>(hit).lastTriggerSample = static_cast<int64_t>(lastProcessTime);
                        triggerHit(hit, hit.velocity);
                    }
                }
            }
        }
    }

    // Apply correct notes if enabled
    if (cachedCorrectNotesEnabled.load() && pattern->hits.size() > 0)
    {
        int targetNote = cachedRootNote.load();
        // This is handled in triggerHit by using the pattern's hit note
        // But we could override here if needed
    }

    patternPositionBeats = patternPosition;
    lastProcessTime += numSamples;
    wasPlaying = true;
}

void AudioEngine::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    int numSamples = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    // Clear output buffer
    buffer.clear();

    // Process pattern playback (transport-synced)
    processPattern(buffer, numSamples);

    // Process active voices
    float masterVol = cachedMasterVolume.load();
    float masterPan = cachedMasterPan.load();

    // Master pan gains
    float masterAngle = (masterPan + 1.0f) * juce::MathConstants<float>::halfPi * 0.5f;
    float masterGainL = std::cos(masterAngle);
    float masterGainR = std::sin(masterAngle);

    // Mix voices into buffer
    for (int i = 0; i < MAX_VOICES; ++i)
    {
        Voice& voice = voices[i];
        if (!voice.active)
            continue;

        for (int sample = 0; sample < numSamples; ++sample)
        {
            float left = 0.0f, right = 0.0f;
            bool stillActive = voice.process(left, right, sampleManager);

            if (numChannels >= 2)
            {
                buffer.addSample(0, sample, left * masterVol * masterGainL);
                buffer.addSample(1, sample, right * masterVol * masterGainR);
            }
            else
            {
                buffer.addSample(0, sample, (left + right) * 0.5f * masterVol);
            }

            if (!stillActive)
            {
                voice.stop();
                break;
            }
        }
    }

    // Apply effects chain: Saturation -> Compressor -> EQ
    // Process stereo
    if (numChannels >= 2)
    {
        float* leftPtr = buffer.getWritePointer(0);
        float* rightPtr = buffer.getWritePointer(1);

        if (cachedSaturationEnabled.load())
        {
            saturation.processStereo(leftPtr, rightPtr, numSamples);
        }
        compressor.processStereo(leftPtr, rightPtr, numSamples);
        eq.processStereo(leftPtr, rightPtr, numSamples);
    }
    else if (numChannels == 1)
    {
        float* monoPtr = buffer.getWritePointer(0);
        if (cachedSaturationEnabled.load())
        {
            saturation.processMono(monoPtr, numSamples);
        }
        compressor.processMono(monoPtr, numSamples);
        eq.processMono(monoPtr, numSamples);
    }
}