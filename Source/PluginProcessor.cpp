#include "PluginProcessor.h"
#include "PluginEditor.h"

BarloValiantAudioProcessor::BarloValiantAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    channelParam   = apvts.getRawParameterValue ("channel");
    efVolParam     = apvts.getRawParameterValue ("efVol");
    efRotaryParam  = apvts.getRawParameterValue ("efRotary");

    gainParam      = apvts.getRawParameterValue ("gain");
    stagesParam    = apvts.getRawParameterValue ("stages");
    brightParam    = apvts.getRawParameterValue ("bright");
    bassParam      = apvts.getRawParameterValue ("bass");
    midParam       = apvts.getRawParameterValue ("mid");
    trebParam      = apvts.getRawParameterValue ("treble");

    tubeTypeParam  = apvts.getRawParameterValue ("tubeType");
    bplusTapParam  = apvts.getRawParameterValue ("bplusTap");
    nfbModeParam   = apvts.getRawParameterValue ("nfbMode");
    masterParam    = apvts.getRawParameterValue ("master");
    hiCutParam     = apvts.getRawParameterValue ("hiCut");
    outDbParam     = apvts.getRawParameterValue ("outDb");

    ge7ModeParam   = apvts.getRawParameterValue ("ge7Mode");
    shelfModeParam = apvts.getRawParameterValue ("shelfMode");
    static constexpr std::array<const char*, 7> kGeIds = {
        "ge100", "ge200", "ge400", "ge800", "ge1600", "ge3200", "ge6400"
    };
    for (size_t i = 0; i < 7; ++i)
        ge7Params[i] = apvts.getRawParameterValue (kGeIds[i]);

    shelfLowParam  = apvts.getRawParameterValue ("shelfLow666");
    shelfHighParam = apvts.getRawParameterValue ("shelfHigh666");

    activeParam    = apvts.getRawParameterValue ("active");
    osModeParam    = apvts.getRawParameterValue ("osMode");
    autoHqParam    = apvts.getRawParameterValue ("autoHqRender");
}

juce::AudioProcessorValueTreeState::ParameterLayout BarloValiantAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Channel & CH1 EF86
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("channel", 1),
        "Amp Channel",
        juce::StringArray { "CH1 EF86", "CH2 2204 CASCADE" },
        1));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("efVol", 1), "EF86 Volume",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 4.5f));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("efRotary", 1),
        "EF86 Bass Rotary",
        juce::StringArray { "500 pF", "1 nF", "2.2 nF", "4.7 nF", "10 nF", "22 nF" },
        2));

    // CH2 2204 Cascade
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("gain", 1), "2204 Gain",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 6.0f));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("stages", 1),
        "Cascade Stages",
        juce::StringArray { "3 STAGE", "4 STAGE" },
        1));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("bright", 1),
        "Bright Cap",
        juce::StringArray { "OFF", "250 pF", "1 nF" },
        1));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("bass", 1), "Bass",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 5.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("mid", 1), "Middle",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 6.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("treble", 1), "Treble",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 5.5f));

    // Power Stage & Master
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("tubeType", 1),
        "Power Tubes & OT",
        juce::StringArray { "EL84 (1974 OT)", "5881 (JTM45 OT)", "EL34 (PLEXI OT)" },
        2));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("bplusTap", 1),
        "B+ Voltage Tap",
        juce::StringArray { "VINTAGE", "HIGH" },
        0));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("nfbMode", 1),
        "Negative Feedback",
        juce::StringArray { "OFF", "LIGHT" },
        1));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("master", 1), "Master Volume",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 4.8f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("hiCut", 1), "Hi-Cut",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 0.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("outDb", 1), "Output Level",
        juce::NormalisableRange<float> (-18.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    // Independent GE-7 & 666 Hz Split Shelf Routing (OFF / PRE / POST)
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("ge7Mode", 1),
        "GE-7 Routing",
        juce::StringArray { "OFF", "PRE", "POST" },
        2)); // Default: POST

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("shelfMode", 1),
        "666 Hz Shelf Routing",
        juce::StringArray { "OFF", "PRE", "POST" },
        2)); // Default: POST

    static constexpr std::array<const char*, 7> kGeIds = {
        "ge100", "ge200", "ge400", "ge800", "ge1600", "ge3200", "ge6400"
    };
    static constexpr std::array<const char*, 7> kGeNames = {
        "GE-7 100 Hz", "GE-7 200 Hz", "GE-7 400 Hz", "GE-7 800 Hz",
        "GE-7 1.6 kHz", "GE-7 3.2 kHz", "GE-7 6.4 kHz"
    };
    for (size_t i = 0; i < 7; ++i)
    {
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID (kGeIds[i], 1), kGeNames[i],
            juce::NormalisableRange<float> (-15.0f, 15.0f, 0.1f), 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));
    }

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfLow666", 1), "Low Shelf <666 Hz",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfHigh666", 1), "High Shelf >666 Hz",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    // Utility
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("active", 1), "Amp Active", true));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("osMode", 1),
        "Live Oversampling",
        juce::StringArray { "2x", "4x", "8x" },
        0));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("autoHqRender", 1), "Auto 8x Mixdown", true));

    return { params.begin(), params.end() };
}

bool BarloValiantAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainOut = layouts.getMainOutputChannelSet();
    const auto mainIn  = layouts.getMainInputChannelSet();

    if (mainOut != juce::AudioChannelSet::mono() && mainOut != juce::AudioChannelSet::stereo())
        return false;

    return mainOut == mainIn;
}

void BarloValiantAudioProcessor::resetSmoothersForRate (double osRate)
{
    smoothEfVol.reset (osRate, 0.015);
    smoothEfVol.setCurrentAndTargetValue (efVolParam->load() * 0.1f);

    smoothGain.reset (osRate, 0.015);
    smoothGain.setCurrentAndTargetValue (gainParam->load() * 0.1f);

    smoothBass.reset (osRate, 0.015);
    smoothBass.setCurrentAndTargetValue (bassParam->load() * 0.1f);

    smoothMid.reset (osRate, 0.015);
    smoothMid.setCurrentAndTargetValue (midParam->load() * 0.1f);

    smoothTreb.reset (osRate, 0.015);
    smoothTreb.setCurrentAndTargetValue (trebParam->load() * 0.1f);

    smoothMaster.reset (osRate, 0.015);
    smoothMaster.setCurrentAndTargetValue (masterParam->load() * 0.1f);

    smoothHiCut.reset (osRate, 0.015);
    smoothHiCut.setCurrentAndTargetValue (hiCutParam->load() * 0.1f);

    smoothOutGain.reset (osRate, 0.015);
    smoothOutGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (outDbParam->load()));

    for (size_t i = 0; i < 7; ++i)
    {
        smoothGe7[i].reset (osRate, 0.015);
        smoothGe7[i].setCurrentAndTargetValue (ge7Params[i]->load());
    }

    smoothShelfLow.reset (osRate, 0.015);
    smoothShelfLow.setCurrentAndTargetValue (shelfLowParam->load());

    smoothShelfHigh.reset (osRate, 0.015);
    smoothShelfHigh.setCurrentAndTargetValue (shelfHighParam->load());
}

void BarloValiantAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const int numChInt = juce::jlimit (1, 2, getTotalNumInputChannels());
    const auto numCh = static_cast<size_t> (numChInt);
    const int maxBlock = std::max (1, samplesPerBlock);

    dryBuffer.setSize (numChInt, maxBlock, false, true, true);

    for (int idx = 0; idx < 3; ++idx)
    {
        const auto stages = static_cast<size_t> (idx + 1);
        oversamplers[static_cast<size_t> (idx)] = std::make_unique<juce::dsp::Oversampling<float>> (
            numCh,
            stages,
            juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
            true);
        oversamplers[static_cast<size_t> (idx)]->initProcessing (static_cast<size_t> (maxBlock));

        const double osRate = sampleRate * static_cast<double> (oversamplers[static_cast<size_t> (idx)]->getOversamplingFactor());
        osRates[static_cast<size_t> (idx)] = osRate;
        for (int c = 0; c < 2; ++c)
            engines[static_cast<size_t> (idx)][static_cast<size_t> (c)].prepare (osRate);
    }

    setLatencySamples (static_cast<int> (std::round (oversamplers[1]->getLatencyInSamples())));

    activeOsIndex = juce::jlimit (0, 2, static_cast<int> (std::round (osModeParam->load())));
    if (autoHqParam->load() > 0.5f && isNonRealtime())
        activeOsIndex = 2;

    lastChannel   = juce::jlimit (0, 1, static_cast<int> (std::round (channelParam->load())));
    lastTubeType  = juce::jlimit (0, 2, static_cast<int> (std::round (tubeTypeParam->load())));
    lastHighVolt  = (bplusTapParam->load() > 0.5f);
    lastNfbLight  = (nfbModeParam->load() > 0.5f);
    lastGe7Mode   = juce::jlimit (0, 2, static_cast<int> (std::round (ge7ModeParam->load())));
    lastShelfMode = juce::jlimit (0, 2, static_cast<int> (std::round (shelfModeParam->load())));

    resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);

    smoothBypassMix.reset (sampleRate, 0.010);
    smoothBypassMix.setCurrentAndTargetValue (activeParam->load() > 0.5f ? 1.0f : 0.0f);
    outPeakAtomic.store (0.0f, std::memory_order_relaxed);
}

void BarloValiantAudioProcessor::releaseResources()
{
    for (int idx = 0; idx < 3; ++idx)
    {
        for (int c = 0; c < 2; ++c)
            engines[static_cast<size_t> (idx)][static_cast<size_t> (c)].reset();
        if (oversamplers[static_cast<size_t> (idx)] != nullptr)
            oversamplers[static_cast<size_t> (idx)]->reset();
    }
    outPeakAtomic.store (0.0f, std::memory_order_relaxed);
}

void BarloValiantAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                               juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels  = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, numSamples);

    if (numSamples == 0 || oversamplers[0] == nullptr)
        return;

    const int numChannels = juce::jlimit (1, 2, totalNumInputChannels);

    int desiredOsIndex = juce::jlimit (0, 2, static_cast<int> (std::round (osModeParam->load())));
    if (autoHqParam->load() > 0.5f && isNonRealtime())
        desiredOsIndex = 2;

    if (desiredOsIndex != activeOsIndex)
    {
        activeOsIndex = desiredOsIndex;
        oversamplers[static_cast<size_t> (activeOsIndex)]->reset();
        for (int c = 0; c < 2; ++c)
            engines[static_cast<size_t> (activeOsIndex)][static_cast<size_t> (c)].reset();
        resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);
    }

    const int  channel   = juce::jlimit (0, 1, static_cast<int> (std::round (channelParam->load())));
    const int  efRotary  = juce::jlimit (0, 5, static_cast<int> (std::round (efRotaryParam->load())));
    const bool fourStage = (stagesParam->load() > 0.5f);
    const int  brightMod = juce::jlimit (0, 2, static_cast<int> (std::round (brightParam->load())));
    const int  tubeType  = juce::jlimit (0, 2, static_cast<int> (std::round (tubeTypeParam->load())));
    const bool highVolt  = (bplusTapParam->load() > 0.5f);
    const bool nfbLight  = (nfbModeParam->load() > 0.5f);
    const int  ge7Mode   = juce::jlimit (0, 2, static_cast<int> (std::round (ge7ModeParam->load())));
    const int  shelfMode = juce::jlimit (0, 2, static_cast<int> (std::round (shelfModeParam->load())));
    const bool isActive  = (activeParam->load() > 0.5f);

    auto& activeOs  = *oversamplers[static_cast<size_t> (activeOsIndex)];
    auto& activeEng = engines[static_cast<size_t> (activeOsIndex)];

    if (channel != lastChannel || tubeType != lastTubeType || highVolt != lastHighVolt || nfbLight != lastNfbLight)
    {
        for (int c = 0; c < 2; ++c)
            activeEng[static_cast<size_t> (c)].power.reset();
        lastChannel  = channel;
        lastTubeType = tubeType;
        lastHighVolt = highVolt;
        lastNfbLight = nfbLight;
    }

    if (ge7Mode != lastGe7Mode)
    {
        for (int c = 0; c < 2; ++c)
            activeEng[static_cast<size_t> (c)].ge7.reset();
        lastGe7Mode = ge7Mode;
    }

    if (shelfMode != lastShelfMode)
    {
        for (int c = 0; c < 2; ++c)
            activeEng[static_cast<size_t> (c)].shelf666.reset();
        lastShelfMode = shelfMode;
    }

    const auto vSpec = getValiantVoltages (tubeType, highVolt);

    smoothEfVol.setTargetValue     (juce::jlimit (0.0f, 1.0f, efVolParam->load() * 0.1f));
    smoothGain.setTargetValue      (juce::jlimit (0.0f, 1.0f, gainParam->load() * 0.1f));
    smoothBass.setTargetValue      (juce::jlimit (0.0f, 1.0f, bassParam->load() * 0.1f));
    smoothMid.setTargetValue       (juce::jlimit (0.0f, 1.0f, midParam->load() * 0.1f));
    smoothTreb.setTargetValue      (juce::jlimit (0.0f, 1.0f, trebParam->load() * 0.1f));
    smoothMaster.setTargetValue    (juce::jlimit (0.0f, 1.0f, masterParam->load() * 0.1f));
    smoothHiCut.setTargetValue     (juce::jlimit (0.0f, 1.0f, hiCutParam->load() * 0.1f));
    smoothOutGain.setTargetValue   (juce::Decibels::decibelsToGain (outDbParam->load()));
    for (size_t i = 0; i < 7; ++i)
        smoothGe7[i].setTargetValue (ge7Params[i]->load());
    smoothShelfLow.setTargetValue  (shelfLowParam->load());
    smoothShelfHigh.setTargetValue (shelfHighParam->load());
    smoothBypassMix.setTargetValue (isActive ? 1.0f : 0.0f);

    const bool needsDryMix = (! isActive) || smoothBypassMix.isSmoothing();
    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int ch = 0; ch < numChannels; ++ch)
            dryBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);
    }

    juce::dsp::AudioBlock<float> baseBlock (buffer.getArrayOfWritePointers(),
                                            static_cast<size_t> (numChannels),
                                            static_cast<size_t> (numSamples));
    auto osBlock = activeOs.processSamplesUp (baseBlock);
    const auto osNumSamples = static_cast<int> (osBlock.getNumSamples());

    float* ptr0 = osBlock.getChannelPointer (0);
    float* ptr1 = (numChannels > 1) ? osBlock.getChannelPointer (1) : nullptr;

    for (int s = 0; s < osNumSamples; ++s)
    {
        const float efVol   = smoothEfVol.getNextValue();
        const float gain01  = smoothGain.getNextValue();
        const float bass01  = smoothBass.getNextValue();
        const float mid01   = smoothMid.getNextValue();
        const float treb01  = smoothTreb.getNextValue();
        const float master  = smoothMaster.getNextValue();
        const float hiCut   = smoothHiCut.getNextValue();
        const float outGain = smoothOutGain.getNextValue();

        std::array<float, 7> ge7Db {};
        for (size_t i = 0; i < 7; ++i)
            ge7Db[i] = smoothGe7[i].getNextValue();
        const float shLo = smoothShelfLow.getNextValue();
        const float shHi = smoothShelfHigh.getNextValue();

        for (int c = 0; c < numChannels; ++c)
        {
            float* p = (c == 0) ? ptr0 : ptr1;
            auto& eng = activeEng[static_cast<size_t> (c)];

            float sig = p[s];

            // PRE EQ Blocks (independent routing!)
            if (ge7Mode == ValiantGE7::kModePre)
                sig = eng.ge7.process (sig, ge7Db);
            if (shelfMode == ValiantShelf666::kModePre)
                sig = eng.shelf666.process (sig, shLo, shHi);

            // Preamp & Power Stage
            sig = (channel == 0)
                ? eng.ef86.process (sig, efVol, efRotary, vSpec.preampRailV)
                : eng.ch2204.process (sig, gain01, fourStage, brightMod, bass01, mid01, treb01, vSpec.preampRailV);

            sig = eng.power.process (sig, master, hiCut, tubeType, highVolt, nfbLight);

            // POST EQ Blocks (independent routing!)
            if (ge7Mode == ValiantGE7::kModePost)
                sig = eng.ge7.process (sig, ge7Db);
            if (shelfMode == ValiantShelf666::kModePost)
                sig = eng.shelf666.process (sig, shLo, shHi);

            p[s] = sig * outGain;
        }
    }

    activeOs.processSamplesDown (baseBlock);

    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int s = 0; s < numSamples; ++s)
        {
            const float wet = smoothBypassMix.getNextValue();
            const float dry = 1.0f - wet;
            for (int ch = 0; ch < numChannels; ++ch)
            {
                float* outPtr = buffer.getWritePointer (ch);
                const float* dryPtr = dryBuffer.getReadPointer (ch);
                outPtr[s] = outPtr[s] * wet + dryPtr[s] * dry;
            }
        }
    }
    else
    {
        smoothBypassMix.skip (numSamples);
    }

    float pk = 0.0f;
    for (int ch = 0; ch < numChannels; ++ch)
    {
        const float* r = buffer.getReadPointer (ch);
        for (int s = 0; s < numSamples; ++s)
            pk = std::max (pk, std::abs (r[s]));
    }
    outPeakAtomic.store (pk, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* BarloValiantAudioProcessor::createEditor()
{
    return new BarloValiantAudioProcessorEditor (*this);
}

void BarloValiantAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void BarloValiantAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BarloValiantAudioProcessor();
}
