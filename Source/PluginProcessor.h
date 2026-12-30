#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "ValiantDSP.h"
#include <array>
#include <atomic>
#include <memory>

class BarloValiantAudioProcessor : public juce::AudioProcessor
{
public:
    BarloValiantAudioProcessor();
    ~BarloValiantAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.05; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    float getLiveOutPeak() const noexcept { return outPeakAtomic.load (std::memory_order_relaxed); }

private:
    void resetSmoothersForRate (double osRate);

    juce::AudioProcessorValueTreeState apvts;

    // Channel select & CH1 EF86
    std::atomic<float>* channelParam   = nullptr; // 0=EF86, 1=2204 CASCADE
    std::atomic<float>* efVolParam     = nullptr; // 0..10
    std::atomic<float>* efRotaryParam  = nullptr; // 0..5 (500p..22n)

    // CH2 2204 Cascade
    std::atomic<float>* gainParam      = nullptr; // 0..10
    std::atomic<float>* stagesParam    = nullptr; // 0=3-STAGE, 1=4-STAGE
    std::atomic<float>* brightParam    = nullptr; // 0=OFF, 1=250pF, 2=1nF
    std::atomic<float>* bassParam      = nullptr; // 0..10
    std::atomic<float>* midParam       = nullptr; // 0..10
    std::atomic<float>* trebParam      = nullptr; // 0..10

    // Power Stage & Master
    std::atomic<float>* tubeTypeParam  = nullptr; // 0=EL84, 1=5881, 2=EL34
    std::atomic<float>* bplusTapParam  = nullptr; // 0=VINTAGE, 1=HIGH
    std::atomic<float>* nfbModeParam   = nullptr; // 0=OFF, 1=LIGHT
    std::atomic<float>* masterParam    = nullptr; // 0..10
    std::atomic<float>* hiCutParam     = nullptr; // 0..10
    std::atomic<float>* outDbParam     = nullptr; // -18..+12 dB

    // Independent GE-7 & 666 Hz Split Shelf (each OFF / PRE / POST)
    std::atomic<float>* ge7ModeParam   = nullptr; // 0=OFF, 1=PRE, 2=POST
    std::atomic<float>* shelfModeParam = nullptr; // 0=OFF, 1=PRE, 2=POST
    std::array<std::atomic<float>*, 7> ge7Params {};
    std::atomic<float>* shelfLowParam  = nullptr; // -12..+12 dB
    std::atomic<float>* shelfHighParam = nullptr; // -12..+12 dB

    // Utility
    std::atomic<float>* activeParam    = nullptr;
    std::atomic<float>* osModeParam    = nullptr; // 0=2x, 1=4x, 2=8x
    std::atomic<float>* autoHqParam    = nullptr;

    // Smoothers
    juce::SmoothedValue<float> smoothEfVol;
    juce::SmoothedValue<float> smoothGain;
    juce::SmoothedValue<float> smoothBass;
    juce::SmoothedValue<float> smoothMid;
    juce::SmoothedValue<float> smoothTreb;
    juce::SmoothedValue<float> smoothMaster;
    juce::SmoothedValue<float> smoothHiCut;
    juce::SmoothedValue<float> smoothOutGain;
    std::array<juce::SmoothedValue<float>, 7> smoothGe7;
    juce::SmoothedValue<float> smoothShelfLow;
    juce::SmoothedValue<float> smoothShelfHigh;
    juce::SmoothedValue<float> smoothBypassMix;

    // 3 oversampling tiers (2x / 4x / 8x) x 2 stereo channels
    std::array<std::unique_ptr<juce::dsp::Oversampling<float>>, 3> oversamplers;
    std::array<std::array<ValiantChannelEngine, 2>, 3> engines;
    std::array<double, 3> osRates { 88200.0, 176400.0, 352800.0 };

    int  activeOsIndex  = 0;
    int  lastChannel    = 1;
    int  lastTubeType   = 2;
    bool lastHighVolt   = false;
    bool lastNfbLight   = true;
    int  lastGe7Mode    = 2;
    int  lastShelfMode  = 2;

    juce::AudioBuffer<float> dryBuffer;
    std::atomic<float> outPeakAtomic { 0.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloValiantAudioProcessor)
};
