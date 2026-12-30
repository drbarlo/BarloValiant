#include "PluginEditor.h"

void ValiantLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                           int x, int y, int width, int height,
                                           float sliderPosProportional,
                                           float rotaryStartAngle,
                                           float rotaryEndAngle,
                                           juce::Slider& slider)
{
    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.34f : 1.0f;
    const int detents = static_cast<int> (slider.getProperties().getWithDefault ("numDetents", 0));
    const auto capHex = slider.getProperties().getWithDefault ("capColour", juce::String ("ffd4a644")).toString();
    const juce::Colour capCol = juce::Colour::fromString (capHex);

    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.34f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    if (detents > 1)
    {
        const float dotRing = radius + 6.5f;
        for (int i = 0; i < detents; ++i)
        {
            const float frac = static_cast<float> (i) / static_cast<float> (detents - 1);
            const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
            const float dx = cx + std::cos (a) * dotRing;
            const float dy = cy + std::sin (a) * dotRing;
            const bool active = (std::abs (frac - sliderPosProportional) < (0.45f / static_cast<float> (detents)));
            g.setColour ((active ? juce::Colour (0xffffc64d) : juce::Colour (0xff7c828d)).withAlpha (alpha));
            g.fillEllipse (dx - (active ? 2.8f : 1.7f), dy - (active ? 2.8f : 1.7f),
                           active ? 5.6f : 3.4f, active ? 5.6f : 3.4f);
        }

        g.setColour (juce::Colours::black.withAlpha (0.48f * alpha));
        g.fillEllipse (cx - radius + 1.5f, cy - radius + 2.5f, radius * 2.0f, radius * 2.0f);

        juce::ColourGradient baseGrad (juce::Colour (0xff3c4048).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.5f,
                                       juce::Colour (0xff121418).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.6f, false);
        g.setGradientFill (baseGrad);
        g.fillEllipse (cx - radius * 0.86f, cy - radius * 0.86f, radius * 1.72f, radius * 1.72f);

        const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
        juce::Path head;
        head.startNewSubPath (cx + std::cos (ptrAngle) * (radius * 1.06f),
                              cy + std::sin (ptrAngle) * (radius * 1.06f));
        head.lineTo (cx + std::cos (ptrAngle + 2.25f) * (radius * 0.56f),
                     cy + std::sin (ptrAngle + 2.25f) * (radius * 0.56f));
        head.lineTo (cx + std::cos (ptrAngle + juce::MathConstants<float>::pi) * (radius * 0.74f),
                     cy + std::sin (ptrAngle + juce::MathConstants<float>::pi) * (radius * 0.74f));
        head.lineTo (cx + std::cos (ptrAngle - 2.25f) * (radius * 0.56f),
                     cy + std::sin (ptrAngle - 2.25f) * (radius * 0.56f));
        head.closeSubPath();

        g.setColour (juce::Colour (0xfff4ecd8).withAlpha (alpha));
        g.fillPath (head);
        g.setColour (juce::Colour (0xff23252a).withAlpha (alpha));
        g.strokePath (head, juce::PathStrokeType (1.1f));
        g.setColour (juce::Colour (0xffb52828).withAlpha (alpha));
        g.drawLine (cx, cy, cx + std::cos (ptrAngle) * (radius * 0.96f),
                    cy + std::sin (ptrAngle) * (radius * 0.96f), 2.1f);
        return;
    }

    const int numTicks = 10;
    const float tickInner = radius + 4.0f;
    const float tickOuter = radius + 7.2f;
    for (int i = 0; i <= numTicks; ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (numTicks);
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == numTicks || i == numTicks / 2);
        g.setColour ((major ? juce::Colour (0xffdfd5be) : juce::Colour (0xff6a6e77)).withAlpha (alpha));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 1.6f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 1.6f : tickOuter),
                    major ? 1.5f : 0.95f);
    }

    g.setColour (juce::Colours::black.withAlpha (0.52f * alpha));
    g.fillEllipse (cx - radius + 1.8f, cy - radius + 3.0f, radius * 2.0f, radius * 2.0f);

    juce::ColourGradient skirtGrad (juce::Colour (0xff34363c).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.6f,
                                    juce::Colour (0xff0e1013).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.7f, false);
    g.setGradientFill (skirtGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour (juce::Colour (0xff585c65).withAlpha (alpha));
    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);

    const float capR = radius * 0.68f;
    juce::ColourGradient capGrad (capCol.brighter (0.38f).withAlpha (alpha), cx - capR * 0.45f, cy - capR * 0.55f,
                                  capCol.darker (0.38f).withAlpha (alpha), cx + capR * 0.55f, cy + capR * 0.65f, false);
    g.setGradientFill (capGrad);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
    g.setColour (capCol.darker (0.65f).withAlpha (alpha));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 0.9f);

    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float cosA = std::cos (ptrAngle);
    const float sinA = std::sin (ptrAngle);
    g.setColour (juce::Colour (0xff121316).withAlpha (alpha));
    g.drawLine (cx + cosA * (capR * 0.14f), cy + sinA * (capR * 0.14f),
                cx + cosA * (radius * 0.94f), cy + sinA * (radius * 0.94f), 2.5f);
}

void ValiantLookAndFeel::drawLinearSlider (juce::Graphics& g,
                                           int x, int y, int width, int height,
                                           float sliderPos,
                                           float minSliderPos,
                                           float maxSliderPos,
                                           const juce::Slider::SliderStyle style,
                                           juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.34f : 1.0f;

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 2.0f;
    const float trackBottom = static_cast<float> (y + height) + 2.0f;

    g.setColour (juce::Colour (0xff0a0b0d).withAlpha (alpha));
    g.fillRoundedRectangle (cx - 2.8f, trackTop, 5.6f, trackBottom - trackTop, 2.4f);
    g.setColour (juce::Colour (0xff2e3239).withAlpha (alpha));
    g.drawRoundedRectangle (cx - 2.8f, trackTop, 5.6f, trackBottom - trackTop, 2.4f, 1.0f);

    const float midY = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    g.setColour (juce::Colour (0xffffb84d).withAlpha (alpha));
    g.drawLine (cx - 12.0f, midY, cx - 4.5f, midY, 1.3f);
    g.drawLine (cx + 4.5f,  midY, cx + 12.0f, midY, 1.3f);

    const float capW = 22.0f;
    const float capH = 14.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.55f * alpha));
    g.fillRoundedRectangle (capX + 1.5f, capY + 2.0f, capW, capH, 2.2f);

    juce::ColourGradient capGrad (juce::Colour (0xff3c4047).withAlpha (alpha), capX, capY,
                                  juce::Colour (0xff16181c).withAlpha (alpha), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 2.2f);

    g.setColour (juce::Colour (0xff5c626c).withAlpha (alpha));
    g.drawRoundedRectangle (capX, capY, capW, capH, 2.2f, 1.0f);

    g.setColour (juce::Colour (0xffffc24d).withAlpha (alpha));
    g.fillRect (capX + 2.0f, sliderPos - 1.0f, capW - 4.0f, 2.0f);
}

BarloValiantAudioProcessorEditor::BarloValiantAudioProcessorEditor (BarloValiantAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (960, 588);

    auto& apvts = audioProcessor.getAPVTS();

    const juce::Colour goldCap   (0xffcfa042);
    const juce::Colour creamCap  (0xffdfd3b8);
    const juce::Colour redCap    (0xffa83232);
    const juce::Colour silverCap (0xff8a929e);
    const juce::Colour darkCap   (0xff2c3037);

    // Bay 1: CH1 EF86
    configureAmpKnob (efVolKnob,    4.5, "", creamCap);
    configureAmpKnob (efRotaryKnob, 2.0, "", darkCap, 6);

    // Bay 2: CH2 2204 Cascade
    configureAmpKnob (gainKnob, 6.0, "", redCap);
    configureAmpKnob (bassKnob, 5.0, "", goldCap);
    configureAmpKnob (midKnob,  6.0, "", goldCap);
    configureAmpKnob (trebKnob, 5.5, "", goldCap);

    // Bay 3: Power & Master
    configureAmpKnob (masterKnob, 4.8, "",    goldCap);
    configureAmpKnob (hiCutKnob,  0.0, "",    creamCap);
    configureAmpKnob (outKnob,    0.0, " dB", silverCap);

    for (auto* k : { &efVolKnob, &efRotaryKnob, &gainKnob, &bassKnob, &midKnob, &trebKnob,
                     &masterKnob, &hiCutKnob, &outKnob })
        addAndMakeVisible (*k);

    for (auto& sl : ge7Sliders)
    {
        configureEqSlider (sl);
        addAndMakeVisible (sl);
    }
    configureEqSlider (shelfLowSlider);
    configureEqSlider (shelfHighSlider);
    addAndMakeVisible (shelfLowSlider);
    addAndMakeVisible (shelfHighSlider);

    // Attachments
    efVolAttach    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "efVol",    efVolKnob);
    efRotaryAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "efRotary", efRotaryKnob);
    gainAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "gain",     gainKnob);
    bassAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "bass",     bassKnob);
    midAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "mid",      midKnob);
    trebAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "treble",   trebKnob);
    masterAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "master",   masterKnob);
    hiCutAttach    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "hiCut",    hiCutKnob);
    outAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "outDb",    outKnob);

    static constexpr std::array<const char*, 7> kGeIds = {
        "ge100", "ge200", "ge400", "ge800", "ge1600", "ge3200", "ge6400"
    };
    for (size_t i = 0; i < 7; ++i)
        ge7Attach[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, kGeIds[i], ge7Sliders[i]);

    shelfLowAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfLow666",  shelfLowSlider);
    shelfHighAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfHigh666", shelfHighSlider);

    const juce::Colour amberOn   (0xffb57414);
    const juce::Colour greenOn   (0xff237a45);
    const juce::Colour blueOn    (0xff1e5e94);
    const juce::Colour redOn     (0xffa62626);
    const juce::Colour neutralOn (0xff4f5561);

    stylePillButton (os2xBtn,   amberOn);
    stylePillButton (os4xBtn,   amberOn);
    stylePillButton (os8xBtn,   amberOn);
    stylePillButton (autoHqBtn, greenOn);
    stylePillButton (activeBtn, redOn);

    stylePillButton (ch1Btn,    blueOn);
    stylePillButton (ch2Btn,    redOn);
    stylePillButton (stg3Btn,   amberOn);
    stylePillButton (stg4Btn,   redOn);
    stylePillButton (brtOffBtn, neutralOn);
    stylePillButton (brt250Btn, amberOn);
    stylePillButton (brt1nBtn,  redOn);

    stylePillButton (el84Btn,   amberOn);
    stylePillButton (t5881Btn,  blueOn);
    stylePillButton (el34Btn,   redOn);
    stylePillButton (bVintBtn,  amberOn);
    stylePillButton (bHighBtn,  redOn);
    stylePillButton (nfbOffBtn, amberOn);
    stylePillButton (nfbLgtBtn, greenOn);

    stylePillButton (ge7OffBtn,  neutralOn);
    stylePillButton (ge7PreBtn,  blueOn);
    stylePillButton (ge7PostBtn, greenOn);
    stylePillButton (ge7FlatBtn, neutralOn);

    stylePillButton (shOffBtn,   neutralOn);
    stylePillButton (shPreBtn,   blueOn);
    stylePillButton (shPostBtn,  greenOn);
    stylePillButton (shFlatBtn,  neutralOn);

    auto setChoice = [this] (const char* id, int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncFromParams();
    };
    auto toggleBool = [this] (const char* id)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter (id))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue (id)->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncFromParams();
    };

    os2xBtn.onClick   = [setChoice]()  { setChoice ("osMode", 0); };
    os4xBtn.onClick   = [setChoice]()  { setChoice ("osMode", 1); };
    os8xBtn.onClick   = [setChoice]()  { setChoice ("osMode", 2); };
    autoHqBtn.onClick = [toggleBool]() { toggleBool ("autoHqRender"); };
    activeBtn.onClick = [toggleBool]() { toggleBool ("active"); };

    ch1Btn.onClick    = [setChoice]()  { setChoice ("channel", 0); };
    ch2Btn.onClick    = [setChoice]()  { setChoice ("channel", 1); };
    stg3Btn.onClick   = [setChoice]()  { setChoice ("stages", 0); };
    stg4Btn.onClick   = [setChoice]()  { setChoice ("stages", 1); };
    brtOffBtn.onClick = [setChoice]()  { setChoice ("bright", 0); };
    brt250Btn.onClick = [setChoice]()  { setChoice ("bright", 1); };
    brt1nBtn.onClick  = [setChoice]()  { setChoice ("bright", 2); };

    el84Btn.onClick   = [setChoice]()  { setChoice ("tubeType", 0); };
    t5881Btn.onClick  = [setChoice]()  { setChoice ("tubeType", 1); };
    el34Btn.onClick   = [setChoice]()  { setChoice ("tubeType", 2); };
    bVintBtn.onClick  = [setChoice]()  { setChoice ("bplusTap", 0); };
    bHighBtn.onClick  = [setChoice]()  { setChoice ("bplusTap", 1); };
    nfbOffBtn.onClick = [setChoice]()  { setChoice ("nfbMode", 0); };
    nfbLgtBtn.onClick = [setChoice]()  { setChoice ("nfbMode", 1); };

    ge7OffBtn.onClick  = [setChoice]() { setChoice ("ge7Mode", 0); };
    ge7PreBtn.onClick  = [setChoice]() { setChoice ("ge7Mode", 1); };
    ge7PostBtn.onClick = [setChoice]() { setChoice ("ge7Mode", 2); };
    ge7FlatBtn.onClick = [this]()      { resetGe7Flat(); };

    shOffBtn.onClick   = [setChoice]() { setChoice ("shelfMode", 0); };
    shPreBtn.onClick   = [setChoice]() { setChoice ("shelfMode", 1); };
    shPostBtn.onClick  = [setChoice]() { setChoice ("shelfMode", 2); };
    shFlatBtn.onClick  = [this]()      { resetShelfFlat(); };

    for (auto* b : { &os2xBtn, &os4xBtn, &os8xBtn, &autoHqBtn, &activeBtn,
                     &ch1Btn, &ch2Btn, &stg3Btn, &stg4Btn, &brtOffBtn, &brt250Btn, &brt1nBtn,
                     &el84Btn, &t5881Btn, &el34Btn, &bVintBtn, &bHighBtn, &nfbOffBtn, &nfbLgtBtn,
                     &ge7OffBtn, &ge7PreBtn, &ge7PostBtn, &ge7FlatBtn,
                     &shOffBtn, &shPreBtn, &shPostBtn, &shFlatBtn })
        addAndMakeVisible (*b);

    syncFromParams();
    startTimerHz (30);
}

BarloValiantAudioProcessorEditor::~BarloValiantAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void BarloValiantAudioProcessorEditor::configureAmpKnob (juce::Slider& knob, double defaultVal,
                                                         const juce::String& suffix,
                                                         juce::Colour capCol, int numDetents)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    if (suffix.isNotEmpty())
        knob.setTextValueSuffix (suffix);
    knob.getProperties().set ("capColour", capCol.toString());
    if (numDetents > 1)
        knob.getProperties().set ("numDetents", numDetents);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void BarloValiantAudioProcessorEditor::configureEqSlider (juce::Slider& slider)
{
    slider.setSliderStyle (juce::Slider::LinearVertical);
    slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    slider.setDoubleClickReturnValue (true, 0.0);
    slider.setPopupDisplayEnabled (true, true, this);
    slider.setTextValueSuffix (" dB");
    slider.setVelocityBasedMode (false);
}

void BarloValiantAudioProcessorEditor::stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText)
{
    btn.setClickingTogglesState (false);
    btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff21242a));
    btn.setColour (juce::TextButton::buttonOnColourId, onBg);
    btn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffb7bec9));
    btn.setColour (juce::TextButton::textColourOnId, onText);
}

void BarloValiantAudioProcessorEditor::resetGe7Flat()
{
    auto& apvts = audioProcessor.getAPVTS();
    for (const char* id : { "ge100", "ge200", "ge400", "ge800", "ge1600", "ge3200", "ge6400" })
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    syncFromParams();
}

void BarloValiantAudioProcessorEditor::resetShelfFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    for (const char* id : { "shelfLow666", "shelfHigh666" })
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    syncFromParams();
}

void BarloValiantAudioProcessorEditor::syncFromParams()
{
    auto& apvts = audioProcessor.getAPVTS();

    channel    = juce::jlimit (0, 1, static_cast<int> (std::round (apvts.getRawParameterValue ("channel")->load())));
    efRotary   = juce::jlimit (0, 5, static_cast<int> (std::round (apvts.getRawParameterValue ("efRotary")->load())));
    fourStage  = (apvts.getRawParameterValue ("stages")->load() > 0.5f);
    brightMode = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("bright")->load())));
    tubeType   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("tubeType")->load())));
    highVolt   = (apvts.getRawParameterValue ("bplusTap")->load() > 0.5f);
    nfbLight   = (apvts.getRawParameterValue ("nfbMode")->load() > 0.5f);
    ge7Mode    = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Mode")->load())));
    shelfMode  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfMode")->load())));
    isActive   = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    osMode     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    autoHq     = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);

    os2xBtn.setToggleState   (osMode == 0, juce::dontSendNotification);
    os4xBtn.setToggleState   (osMode == 1, juce::dontSendNotification);
    os8xBtn.setToggleState   (osMode == 2, juce::dontSendNotification);
    autoHqBtn.setToggleState (autoHq,      juce::dontSendNotification);
    activeBtn.setToggleState (isActive,    juce::dontSendNotification);
    activeBtn.setButtonText  (isActive ? "ACTIVE" : "BYPASS");

    ch1Btn.setToggleState    (channel == 0, juce::dontSendNotification);
    ch2Btn.setToggleState    (channel == 1, juce::dontSendNotification);
    efVolKnob.setEnabled     (channel == 0);
    efRotaryKnob.setEnabled  (channel == 0);

    stg3Btn.setToggleState   (! fourStage, juce::dontSendNotification);
    stg4Btn.setToggleState   (fourStage,   juce::dontSendNotification);
    brtOffBtn.setToggleState (brightMode == 0, juce::dontSendNotification);
    brt250Btn.setToggleState (brightMode == 1, juce::dontSendNotification);
    brt1nBtn.setToggleState  (brightMode == 2, juce::dontSendNotification);
    gainKnob.setEnabled      (channel == 1);
    bassKnob.setEnabled      (channel == 1);
    midKnob.setEnabled       (channel == 1);
    trebKnob.setEnabled      (channel == 1);

    el84Btn.setToggleState   (tubeType == 0, juce::dontSendNotification);
    t5881Btn.setToggleState  (tubeType == 1, juce::dontSendNotification);
    el34Btn.setToggleState   (tubeType == 2, juce::dontSendNotification);
    bVintBtn.setToggleState  (! highVolt,    juce::dontSendNotification);
    bHighBtn.setToggleState  (highVolt,      juce::dontSendNotification);
    nfbOffBtn.setToggleState (! nfbLight,    juce::dontSendNotification);
    nfbLgtBtn.setToggleState (nfbLight,      juce::dontSendNotification);

    ge7OffBtn.setToggleState  (ge7Mode == 0, juce::dontSendNotification);
    ge7PreBtn.setToggleState  (ge7Mode == 1, juce::dontSendNotification);
    ge7PostBtn.setToggleState (ge7Mode == 2, juce::dontSendNotification);
    const bool ge7On = (ge7Mode != 0);
    for (auto& sl : ge7Sliders)
        sl.setEnabled (ge7On);

    shOffBtn.setToggleState  (shelfMode == 0, juce::dontSendNotification);
    shPreBtn.setToggleState  (shelfMode == 1, juce::dontSendNotification);
    shPostBtn.setToggleState (shelfMode == 2, juce::dontSendNotification);
    const bool shOn = (shelfMode != 0);
    shelfLowSlider.setEnabled  (shOn);
    shelfHighSlider.setEnabled (shOn);

    repaint();
}

void BarloValiantAudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();

    const int  pCh   = juce::jlimit (0, 1, static_cast<int> (std::round (apvts.getRawParameterValue ("channel")->load())));
    const int  pRot  = juce::jlimit (0, 5, static_cast<int> (std::round (apvts.getRawParameterValue ("efRotary")->load())));
    const bool pStg  = (apvts.getRawParameterValue ("stages")->load() > 0.5f);
    const int  pBrt  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("bright")->load())));
    const int  pTube = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("tubeType")->load())));
    const bool pHv   = (apvts.getRawParameterValue ("bplusTap")->load() > 0.5f);
    const bool pNfb  = (apvts.getRawParameterValue ("nfbMode")->load() > 0.5f);
    const int  pGe7  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Mode")->load())));
    const int  pSh   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfMode")->load())));
    const bool pAct  = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    const int  pOs   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    const bool pHq   = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);

    bool needsRepaint = false;
    if (pCh != channel || pRot != efRotary || pStg != fourStage || pBrt != brightMode ||
        pTube != tubeType || pHv != highVolt || pNfb != nfbLight ||
        pGe7 != ge7Mode || pSh != shelfMode ||
        pAct != isActive || pOs != osMode || pHq != autoHq)
    {
        syncFromParams();
        needsRepaint = true;
    }

    const float rawPk = audioProcessor.getLiveOutPeak();
    const float nextPk = (rawPk > peakHold) ? rawPk : (peakHold * 0.88f);
    if (std::abs (nextPk - peakHold) > 0.005f)
    {
        peakHold = nextPk;
        needsRepaint = true;
    }

    if (needsRepaint)
        repaint();
}

void BarloValiantAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());
    auto& apvts = audioProcessor.getAPVTS();

    // 1. Boutique British Obsidian-Gold Amp Chassis
    juce::ColourGradient bgGrad (juce::Colour (0xff232120), 0.0f, 0.0f,
                                 juce::Colour (0xff101114), 0.0f, h, false);
    g.setGradientFill (bgGrad);
    g.fillAll();

    g.setColour (juce::Colour (0xff07080a));
    g.drawRoundedRectangle (4.0f, 4.0f, w - 8.0f, h - 8.0f, 10.0f, 3.0f);
    g.setColour (juce::Colour (0xffc29644).withAlpha (0.65f));
    g.drawRoundedRectangle (7.0f, 7.0f, w - 14.0f, h - 14.0f, 8.0f, 1.3f);

    // 2. Top Utility Header Bar
    const auto topBar = juce::Rectangle<float> (16.0f, 14.0f, w - 32.0f, 40.0f);
    g.setColour (juce::Colour (0xff15171c));
    g.fillRoundedRectangle (topBar, 7.0f);
    g.setColour (juce::Colour (0xffc29644));
    g.drawRoundedRectangle (topBar, 7.0f, 1.2f);

    g.setColour (juce::Colour (0xfff7e3b2));
    g.setFont (juce::Font (juce::FontOptions (16.8f, juce::Font::bold)));
    g.drawText ("DR. BARLO  VALIANT  v1.2", 28, 14, 240, 40, juce::Justification::centredLeft);

    const auto vSpec = getValiantVoltages (tubeType, highVolt);
    const juce::String tubeName = (tubeType == 0) ? "EL84" : ((tubeType == 1) ? "5881" : "EL34");
    const juce::String otName   = (tubeType == 0) ? "1974 OT" : ((tubeType == 1) ? "JTM45 OT" : "PLEXI OT");
    const juce::String hdrSpec  = tubeName + " " + (highVolt ? "HIGH" : "VINT")
                                + "  |  B+ " + juce::String (static_cast<int> (vSpec.powerIdleV))
                                + "V (PRE " + juce::String (static_cast<int> (vSpec.preampRailV)) + "V)";
    g.setColour (juce::Colour (0xffd8c290));
    g.setFont (juce::Font (juce::FontOptions (10.3f, juce::Font::bold)));
    g.drawText (hdrSpec, 256, 14, 290, 40, juce::Justification::centred);
    g.setColour (juce::Colour (0xff9aa2af));
    g.drawText ("OS:", 556, 14, 26, 40, juce::Justification::centredRight);

    auto drawBay = [&] (juce::Rectangle<float> r, const juce::String& title, juce::Colour accent, bool enabled)
    {
        g.setColour (juce::Colour (0xff191c22));
        g.fillRoundedRectangle (r, 7.0f);
        g.setColour (enabled ? accent.withAlpha (0.76f) : juce::Colour (0xff3c414a));
        g.drawRoundedRectangle (r, 7.0f, 1.4f);

        auto hdr = r.withHeight (30.0f);
        g.setColour (accent.withAlpha (enabled ? 0.24f : 0.08f));
        g.fillRoundedRectangle (hdr, 7.0f);
        g.setColour (juce::Colour (0xff2e333c));
        g.drawHorizontalLine (static_cast<int> (hdr.getBottom()), r.getX() + 4.0f, r.getRight() - 4.0f);

        g.setColour (enabled ? juce::Colour (0xfff4efe4) : juce::Colour (0xff787e88));
        g.setFont (juce::Font (juce::FontOptions (11.2f, juce::Font::bold)));
        g.drawText (title, static_cast<int> (r.getX()) + 10, static_cast<int> (r.getY()),
                    static_cast<int> (r.getWidth()) - 20, 30, juce::Justification::centredLeft);
    };

    const auto bayCh1 = juce::Rectangle<float> (16.0f,  64.0f, 224.0f, 278.0f);
    const auto bayCh2 = juce::Rectangle<float> (250.0f, 64.0f, 358.0f, 278.0f);
    const auto bayPwr = juce::Rectangle<float> (618.0f, 64.0f, 326.0f, 278.0f);
    const auto bayGe7 = juce::Rectangle<float> (16.0f,  352.0f, 602.0f, 192.0f);
    const auto bay666 = juce::Rectangle<float> (628.0f, 352.0f, 316.0f, 192.0f);

    const juce::Colour ge7Accent = (ge7Mode == 1) ? juce::Colour (0xff2d82c4)
                                 : ((ge7Mode == 2) ? juce::Colour (0xff2f9958) : juce::Colour (0xff58606d));
    const juce::Colour shAccent  = (shelfMode == 1) ? juce::Colour (0xff2d82c4)
                                 : ((shelfMode == 2) ? juce::Colour (0xff2f9958) : juce::Colour (0xff58606d));

    const juce::String ge7Title = (ge7Mode == 1) ? "GE-7 GRAPHIC EQ  (PRE)"
                                : ((ge7Mode == 2) ? "GE-7 GRAPHIC EQ  (POST)" : "GE-7 GRAPHIC EQ  (OFF)");

    drawBay (bayCh1, "CH1: EF86 PENTODE",       juce::Colour (0xff2d82c4), channel == 0);
    drawBay (bayCh2, "CH2: 2204 SOLO CASCADE",  juce::Colour (0xffc43838), channel == 1);
    drawBay (bayPwr, "POWER & MASTER (SS CB)",  juce::Colour (0xffd4962a), isActive);
    drawBay (bayGe7, ge7Title,                  ge7Accent, ge7Mode != 0);
    drawBay (bay666, "666 Hz SHELF",            shAccent,  shelfMode != 0);

    auto drawKnobLbl = [&] (const juce::Slider& s, const juce::String& name, const juce::String& valStr, juce::Colour valCol, float alpha = 1.0f)
    {
        g.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
        g.setColour (juce::Colour (0xffe8e4d8).withAlpha (alpha));
        g.drawText (name, s.getX() - 8, s.getBottom() + 1, s.getWidth() + 16, 14, juce::Justification::centred);
        g.setFont (juce::Font (juce::FontOptions (9.2f, juce::Font::bold)));
        g.setColour (valCol.withAlpha (alpha));
        g.drawText (valStr, s.getX() - 8, s.getBottom() + 14, s.getWidth() + 16, 13, juce::Justification::centred);
    };

    const juce::Colour goldVal (0xffffcb74);
    const juce::Colour blueVal (0xff9bc8f0);
    const juce::Colour redVal  (0xffff9696);

    // --- BAY 1: EF86 LABELS & INFO ---
    const float ch1A = (channel == 0) ? 1.0f : 0.38f;
    static constexpr std::array<const char*, 6> kRotLabels = { "500 pF", "1 nF", "2.2 nF", "4.7 nF", "10 nF", "22 nF" };
    drawKnobLbl (efVolKnob,    "EF86 VOL", juce::String (apvts.getRawParameterValue ("efVol")->load(), 1), blueVal, ch1A);
    drawKnobLbl (efRotaryKnob, "BASS CAP", kRotLabels[static_cast<size_t> (efRotary)], goldVal, ch1A);

    const auto efBox = juce::Rectangle<float> (28.0f, 286.0f, 200.0f, 44.0f);
    g.setColour (juce::Colour (0xff12151a));
    g.fillRoundedRectangle (efBox, 5.0f);
    g.setColour (juce::Colour (0xff2d82c4).withAlpha (0.45f * ch1A));
    g.drawRoundedRectangle (efBox, 5.0f, 1.0f);
    g.setFont (juce::Font (juce::FontOptions (9.2f, juce::Font::bold)));
    g.setColour (juce::Colour (0xfff6e2b8).withAlpha (ch1A));
    g.drawText ("PURE PENTODE (NO TMB CHOKE)",
                juce::Rectangle<float> (efBox.getX(), efBox.getY() + 6.0f, efBox.getWidth(), 14.0f), juce::Justification::centred);
    g.setColour (juce::Colour (0xff9bc8f0).withAlpha (ch1A));
    g.drawText ("PRE RAIL: " + juce::String (static_cast<int> (vSpec.preampRailV)) + " V  (" + (highVolt ? "HIGH CHIME" : "VINTAGE WARM") + ")",
                juce::Rectangle<float> (efBox.getX(), efBox.getY() + 23.0f, efBox.getWidth(), 14.0f), juce::Justification::centred);

    // --- BAY 2: 2204 CASCADE LABELS & INFO ---
    const float ch2A = (channel == 1) ? 1.0f : 0.38f;
    g.setFont (juce::Font (juce::FontOptions (9.4f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffa8b0bc).withAlpha (ch2A));
    g.drawText ("BRIGHT:", 410, 102, 48, 22, juce::Justification::centredRight);

    drawKnobLbl (gainKnob, "GAIN",   juce::String (apvts.getRawParameterValue ("gain")->load(), 1),   redVal,  ch2A);
    drawKnobLbl (bassKnob, "BASS",   juce::String (apvts.getRawParameterValue ("bass")->load(), 1),   goldVal, ch2A);
    drawKnobLbl (midKnob,  "MIDDLE", juce::String (apvts.getRawParameterValue ("mid")->load(), 1),    goldVal, ch2A);
    drawKnobLbl (trebKnob, "TREBLE", juce::String (apvts.getRawParameterValue ("treble")->load(), 1), goldVal, ch2A);

    const auto c2Box = juce::Rectangle<float> (262.0f, 286.0f, 334.0f, 44.0f);
    g.setColour (juce::Colour (0xff12151a));
    g.fillRoundedRectangle (c2Box, 5.0f);
    g.setColour (juce::Colour (0xffc43838).withAlpha (0.45f * ch2A));
    g.drawRoundedRectangle (c2Box, 5.0f, 1.0f);
    g.setFont (juce::Font (juce::FontOptions (9.3f, juce::Font::bold)));
    g.setColour (juce::Colour (0xfff6e2b8).withAlpha (ch2A));
    g.drawText (fourStage ? "4-STAGE SOLO CASCADE -> 10k COLD CLIP -> DC-CF"
                          : "3-STAGE CLASSIC 2204 -> 10k COLD CLIP -> DC-CF",
                juce::Rectangle<float> (c2Box.getX(), c2Box.getY() + 6.0f, c2Box.getWidth(), 14.0f), juce::Justification::centred);
    g.setColour (juce::Colour (0xffa8b0bc).withAlpha (ch2A));
    g.drawText (fourStage ? "MARSHALL 33k/500pF TMB  |  125/110 Hz SOLO TRIM"
                          : "MARSHALL 33k/500pF TMB  |  65 Hz CLASSIC SUB TRIM",
                juce::Rectangle<float> (c2Box.getX(), c2Box.getY() + 23.0f, c2Box.getWidth(), 14.0f), juce::Justification::centred);

    // --- BAY 3: POWER & VOLTAGE TELEMETRY ---
    const float outVal = apvts.getRawParameterValue ("outDb")->load();
    drawKnobLbl (masterKnob, "MASTER", juce::String (apvts.getRawParameterValue ("master")->load(), 1), goldVal);
    drawKnobLbl (hiCutKnob,  "HI-CUT", juce::String (apvts.getRawParameterValue ("hiCut")->load(), 1),  blueVal);
    drawKnobLbl (outKnob,    "OUT LVL", (outVal >= 0.0f ? "+" : "") + juce::String (outVal, 1) + " dB", juce::Colour (0xffd5dbe4));

    const bool clipping = (peakHold >= 0.98f);
    g.setColour (clipping ? juce::Colour (0xffff2c2c) : juce::Colour (0xff2c3038));
    g.fillEllipse (924.0f, 74.0f, 10.0f, 10.0f);
    g.setColour (juce::Colour (0xff5c6470));
    g.drawEllipse (924.0f, 74.0f, 10.0f, 10.0f, 1.0f);

    const auto pwrBox = juce::Rectangle<float> (630.0f, 286.0f, 302.0f, 44.0f);
    g.setColour (juce::Colour (0xff12151a));
    g.fillRoundedRectangle (pwrBox, 5.0f);
    g.setColour (juce::Colour (0xffd4962a).withAlpha (0.50f));
    g.drawRoundedRectangle (pwrBox, 5.0f, 1.0f);
    const int effVak = static_cast<int> (std::round (vSpec.powerIdleV - vSpec.cathodeVk));
    const juce::String pwrLine1 = tubeName + "  +  " + otName + "  |  SS CATHODE-BIAS";
    const juce::String pwrLine2 = "B+: " + juce::String (static_cast<int> (vSpec.powerIdleV))
                                + "V->" + juce::String (static_cast<int> (vSpec.powerLoadV))
                                + "V  |  Va-k: " + juce::String (effVak) + "V  |  NFB: "
                                + (nfbLight ? "LIGHT" : "OFF");
    g.setFont (juce::Font (juce::FontOptions (9.3f, juce::Font::bold)));
    g.setColour (juce::Colour (0xfff6e2b8));
    g.drawText (pwrLine1, juce::Rectangle<float> (pwrBox.getX(), pwrBox.getY() + 6.0f, pwrBox.getWidth(), 14.0f), juce::Justification::centred);
    g.setColour (juce::Colour (0xffffcb74));
    g.drawText (pwrLine2, juce::Rectangle<float> (pwrBox.getX(), pwrBox.getY() + 23.0f, pwrBox.getWidth(), 14.0f), juce::Justification::centred);

    // --- BOTTOM SUB-BAY A: GE-7 GRAPHIC EQ (+-15 dB) ---
    const float ge7A = (ge7Mode != 0) ? 1.0f : 0.34f;
    const float ge7Top = static_cast<float> (ge7Sliders[0].getY() + ValiantLookAndFeel::kThumbRadius);
    const float ge7Bot = static_cast<float> (ge7Sliders[0].getBottom() - ValiantLookAndFeel::kThumbRadius);
    const std::array<int, 5> ge7Marks = { 15, 7, 0, -7, -15 };
    g.setFont (juce::Font (juce::FontOptions (8.8f, juce::Font::bold)));
    for (size_t i = 0; i < ge7Marks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (ge7Marks.size() - 1);
        const float yPos = ge7Top + frac * (ge7Bot - ge7Top);
        g.setColour ((ge7Marks[i] == 0 ? juce::Colour (0xff7e8591) : juce::Colour (0xff2b3038)).withAlpha (ge7A));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), 56.0f, 606.0f);
        g.setColour ((ge7Marks[i] == 0 ? juce::Colour (0xfff4f1e6) : juce::Colour (0xff8c939f)).withAlpha (ge7A));
        g.drawText ((ge7Marks[i] > 0 ? "+" : "") + juce::String (ge7Marks[i]),
                    22, static_cast<int> (std::round (yPos)) - 6, 28, 12, juce::Justification::centredRight);
    }

    static constexpr std::array<const char*, 7> kGeLabels = { "100", "200", "400", "800", "1.6k", "3.2k", "6.4k" };
    g.setFont (juce::Font (juce::FontOptions (9.6f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffe8e4d8).withAlpha (ge7A));
    for (size_t i = 0; i < 7; ++i)
    {
        const auto& sl = ge7Sliders[i];
        g.drawText (kGeLabels[i], sl.getX() - 6, sl.getBottom() + 2, sl.getWidth() + 12, 14, juce::Justification::centred);
    }

    // --- BOTTOM SUB-BAY B: 666 Hz COMPLEMENTARY SPLIT SHELF (+-12 dB) ---
    const float shA = (shelfMode != 0) ? 1.0f : 0.34f;
    const float shTop = static_cast<float> (shelfLowSlider.getY() + ValiantLookAndFeel::kThumbRadius);
    const float shBot = static_cast<float> (shelfLowSlider.getBottom() - ValiantLookAndFeel::kThumbRadius);
    const std::array<int, 5> shMarks = { 12, 6, 0, -6, -12 };
    g.setFont (juce::Font (juce::FontOptions (8.8f, juce::Font::bold)));
    for (size_t i = 0; i < shMarks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (shMarks.size() - 1);
        const float yPos = shTop + frac * (shBot - shTop);
        g.setColour ((shMarks[i] == 0 ? juce::Colour (0xff7e8591) : juce::Colour (0xff2b3038)).withAlpha (shA));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), 672.0f, 930.0f);
        g.setColour ((shMarks[i] == 0 ? juce::Colour (0xfff4f1e6) : juce::Colour (0xff8c939f)).withAlpha (shA));
        g.drawText ((shMarks[i] > 0 ? "+" : "") + juce::String (shMarks[i]),
                    636, static_cast<int> (std::round (yPos)) - 6, 30, 12, juce::Justification::centredRight);
    }

    g.setFont (juce::Font (juce::FontOptions (9.8f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffffc24d).withAlpha (shA));
    g.drawText ("<666", shelfLowSlider.getX() - 6,  shelfLowSlider.getBottom() + 2,  shelfLowSlider.getWidth() + 12, 14, juce::Justification::centred);
    g.drawText ("666>", shelfHighSlider.getX() - 6, shelfHighSlider.getBottom() + 2, shelfHighSlider.getWidth() + 12, 14, juce::Justification::centred);

    // 3. Bottom Live Signal Flow Footer Bar (reflects independent PRE / POST placement!)
    const auto flowBar = juce::Rectangle<float> (16.0f, 552.0f, w - 32.0f, 24.0f);
    g.setColour (juce::Colour (0xff15171c));
    g.fillRoundedRectangle (flowBar, 6.0f);
    g.setColour (juce::Colour (0xffc29644));
    g.drawRoundedRectangle (flowBar, 6.0f, 1.0f);

    juce::String flowStr = "FLOW:  IN";
    if (ge7Mode == 1)   flowStr += " -> [GE-7]";
    if (shelfMode == 1) flowStr += " -> [666 Hz]";
    flowStr += " -> [";
    if (channel == 0)
        flowStr += "EF86 + " + juce::String (kRotLabels[static_cast<size_t> (efRotary)]);
    else
        flowStr += juce::String (fourStage ? "2204 4-STG" : "2204 3-STG") + " + 10k + TMB";
    flowStr += "] -> [MASTER + HI-CUT] -> [" + tubeName + " " + (highVolt ? "HIGH" : "VINT") + " + " + otName + "]";
    if (ge7Mode == 2)   flowStr += " -> [GE-7]";
    if (shelfMode == 2) flowStr += " -> [666 Hz]";
    flowStr += " -> OUT";

    g.setColour (isActive ? juce::Colour (0xfff7e3b2) : juce::Colour (0xff8a8372));
    g.setFont (juce::Font (juce::FontOptions (9.6f, juce::Font::bold)));
    g.drawText (isActive ? flowStr : "TRUE BYPASS  (CLICK ACTIVE TO ENGAGE)",
                flowBar.toNearestInt(), juce::Justification::centred);
}

void BarloValiantAudioProcessorEditor::resized()
{
    // Top Utility Bar
    os2xBtn.setBounds   (588, 22, 34, 24);
    os4xBtn.setBounds   (624, 22, 34, 24);
    os8xBtn.setBounds   (660, 22, 34, 24);
    autoHqBtn.setBounds (702, 22, 146, 24);
    activeBtn.setBounds (858, 22, 74, 24);

    // Bay 1: CH1 EF86
    ch1Btn.setBounds       (28,  102, 200, 24);
    efVolKnob.setBounds    (40,  154, 82, 82);
    efRotaryKnob.setBounds (138, 154, 82, 82);

    // Bay 2: CH2 2204 Cascade
    ch2Btn.setBounds    (262, 102, 144, 24);
    brtOffBtn.setBounds (462, 102, 42,  24);
    brt250Btn.setBounds (506, 102, 44,  24);
    brt1nBtn.setBounds  (552, 102, 42,  24);

    stg3Btn.setBounds   (262, 132, 68,  22);
    stg4Btn.setBounds   (334, 132, 72,  22);

    const int kSz = 74;
    gainKnob.setBounds  (264, 174, kSz, kSz);
    bassKnob.setBounds  (349, 174, kSz, kSz);
    midKnob.setBounds   (434, 174, kSz, kSz);
    trebKnob.setBounds  (519, 174, kSz, kSz);

    // Bay 3: Power & Master
    el84Btn.setBounds   (630, 102, 96,  24);
    t5881Btn.setBounds  (732, 102, 98,  24);
    el34Btn.setBounds   (836, 102, 96,  24);

    bVintBtn.setBounds  (630, 132, 72,  22);
    bHighBtn.setBounds  (705, 132, 72,  22);
    nfbOffBtn.setBounds (784, 132, 70,  22);
    nfbLgtBtn.setBounds (857, 132, 75,  22);

    masterKnob.setBounds (642, 174, kSz, kSz);
    hiCutKnob.setBounds  (744, 174, kSz, kSz);
    outKnob.setBounds    (846, 174, kSz, kSz);

    // Bottom Sub-Bay A: Independent GE-7 Graphic EQ (OFF / PRE / POST + FLAT)
    ge7OffBtn.setBounds  (408, 356, 44, 22);
    ge7PreBtn.setBounds  (456, 356, 44, 22);
    ge7PostBtn.setBounds (504, 356, 48, 22);
    ge7FlatBtn.setBounds (560, 356, 48, 22);

    for (size_t i = 0; i < 7; ++i)
        ge7Sliders[i].setBounds (72 + static_cast<int> (i) * 78, 392, 44, 128);

    // Bottom Sub-Bay B: Independent 666 Hz Split Shelf (OFF / PRE / POST + FLAT)
    shOffBtn.setBounds  (736, 356, 44, 22);
    shPreBtn.setBounds  (784, 356, 44, 22);
    shPostBtn.setBounds (832, 356, 48, 22);
    shFlatBtn.setBounds (886, 356, 48, 22);

    shelfLowSlider.setBounds  (716, 392, 56, 128);
    shelfHighSlider.setBounds (826, 392, 56, 128);
}
