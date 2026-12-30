#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class ValiantLookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 11;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class BarloValiantAudioProcessorEditor : public juce::AudioProcessorEditor,
                                         private juce::Timer
{
public:
    explicit BarloValiantAudioProcessorEditor (BarloValiantAudioProcessor&);
    ~BarloValiantAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void configureAmpKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix,
                           juce::Colour capCol, int numDetents = 0);
    void configureEqSlider (juce::Slider& slider);
    void stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText = juce::Colours::white);
    void syncFromParams();
    void resetGe7Flat();
    void resetShelfFlat();

    BarloValiantAudioProcessor& audioProcessor;
    ValiantLookAndFeel lnf;

    // Top Bar
    juce::TextButton os2xBtn   { "2x" };
    juce::TextButton os4xBtn   { "4x" };
    juce::TextButton os8xBtn   { "8x" };
    juce::TextButton autoHqBtn { "AUTO 8x MIXDOWN" };
    juce::TextButton activeBtn { "ACTIVE" };

    // Bay 1: CH1 EF86 Pentode (NO TMB)
    juce::TextButton ch1Btn { "CH1: EF86" };
    juce::Slider efVolKnob;
    juce::Slider efRotaryKnob;

    // Bay 2: CH2 2204 Cascade
    juce::TextButton ch2Btn      { "CH2: 2204 CASCADE" };
    juce::TextButton stg3Btn     { "3 STG" };
    juce::TextButton stg4Btn     { "4 STG" };
    juce::TextButton brtOffBtn   { "OFF" };
    juce::TextButton brt250Btn   { "250p" };
    juce::TextButton brt1nBtn    { "1n" };
    juce::Slider gainKnob;
    juce::Slider bassKnob;
    juce::Slider midKnob;
    juce::Slider trebKnob;

    // Bay 3: Power & Master (SS Cathode-Bias)
    juce::TextButton el84Btn    { "EL84" };
    juce::TextButton t5881Btn   { "5881" };
    juce::TextButton el34Btn    { "EL34" };
    juce::TextButton bVintBtn   { "B+ VINT" };
    juce::TextButton bHighBtn   { "B+ HIGH" };
    juce::TextButton nfbOffBtn  { "NFB OFF" };
    juce::TextButton nfbLgtBtn  { "NFB LIGHT" };
    juce::Slider masterKnob;
    juce::Slider hiCutKnob;
    juce::Slider outKnob;

    // Independent Bottom Sub-Bay A: GE-7 Graphic EQ (OFF / PRE / POST + FLAT)
    juce::TextButton ge7OffBtn  { "OFF" };
    juce::TextButton ge7PreBtn  { "PRE" };
    juce::TextButton ge7PostBtn { "POST" };
    juce::TextButton ge7FlatBtn { "FLAT" };
    std::array<juce::Slider, 7> ge7Sliders;

    // Independent Bottom Sub-Bay B: 666 Hz Complementary Split Shelf (OFF / PRE / POST + FLAT)
    juce::TextButton shOffBtn   { "OFF" };
    juce::TextButton shPreBtn   { "PRE" };
    juce::TextButton shPostBtn  { "POST" };
    juce::TextButton shFlatBtn  { "FLAT" };
    juce::Slider shelfLowSlider;
    juce::Slider shelfHighSlider;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> efVolAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> efRotaryAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> midAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> trebAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> hiCutAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outAttach;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 7> ge7Attach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfLowAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfHighAttach;

    // Cached UI state
    int   channel    = 1;
    int   efRotary   = 2;
    bool  fourStage  = true;
    int   brightMode = 1;
    int   tubeType   = 2;
    bool  highVolt   = false;
    bool  nfbLight   = true;
    int   ge7Mode    = 2; // 0=OFF, 1=PRE, 2=POST
    int   shelfMode  = 2; // 0=OFF, 1=PRE, 2=POST
    bool  isActive   = true;
    int   osMode     = 0;
    bool  autoHq     = true;
    float peakHold   = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloValiantAudioProcessorEditor)
};
