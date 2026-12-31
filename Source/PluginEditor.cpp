#include "PluginEditor.h"

using namespace juce;
namespace sc = srui::colours;
namespace sd = srui::draw;

static constexpr float kStartAngle = -MathConstants<float>::pi * 0.75f;
static constexpr float kEndAngle   =  MathConstants<float>::pi * 0.75f;

// Layout (design coordinates, 600 x 656)
// Four equal columns (36 ... 564): GAIN | VOLUME | BASS | TREBLE. VOLUME is the larger knob.
static const Point<float> gainC   { 102.0f, 362.0f };
static const Point<float> volumeC { 234.0f, 360.0f };
static const Point<float> bassC   { 366.0f, 362.0f };
static const Point<float> trebleC { 498.0f, 362.0f };
static constexpr float knobR = 44.0f, volR = 49.0f;
// Footer: INPUT on the left, OUTPUT on the right, each with its level LED.
static const Point<float> inputC  {  70.0f, 550.0f };
static const Point<float> outputC { 530.0f, 550.0f };
static constexpr float trimR = 18.0f;

//==============================================================================
ValueBox::ValueBox (RangedAudioParameter& p, std::function<String (float)> fmt) : param (p), format (std::move (fmt))
{
    setEditable (false, true, false);
    setJustificationType (Justification::centred);
    setFont (srui::Fonts::labelFont (18.0f));
    setTooltip ("Double-click to type a value");
    refresh();
}

void ValueBox::refresh()
{
    if (! isBeingEdited())
        setText (format (param.convertFrom0to1 (param.getValue())), dontSendNotification);
}

void ValueBox::textWasEdited()
{
    if (auto v = sractive::params::parseDb (getText()))
    {
        param.beginChangeGesture();
        param.setValueNotifyingHost (param.convertTo0to1 (param.getNormalisableRange().snapToLegalValue (*v)));
        param.endChangeGesture();
    }
    refresh();
}

void ValueBox::paint (Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (1.0f);
    g.setColour (Colour (0xff0a0a0b));
    g.fillRoundedRectangle (r, r.getHeight() * 0.5f);
    g.setColour (sc::lineLight.withAlpha (0.9f));
    g.drawRoundedRectangle (r, r.getHeight() * 0.5f, 1.0f);
    if (! isBeingEdited())
    {
        g.setColour (sc::text);
        g.setFont (getFont());
        g.drawText (getText(), getLocalBounds(), Justification::centred);
    }
}

//==============================================================================
void Led::paint (Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (1.0f);
    const auto c = r.getCentre();
    g.setColour (Colours::black);
    g.fillEllipse (r);
    const Colour on = lit ? colour : colour.withMultipliedBrightness (0.28f).withMultipliedSaturation (0.7f);
    if (lit)
    {
        ColourGradient glow (colour.withAlpha (0.55f), c.x, c.y, colour.withAlpha (0.0f), c.x + r.getWidth(), c.y, true);
        g.setGradientFill (glow);
        g.fillEllipse (r.expanded (r.getWidth() * 0.6f));
    }
    ColourGradient body (on.brighter (0.6f), c.x - r.getWidth() * 0.2f, c.y - r.getHeight() * 0.25f, on.darker (0.6f), c.x, c.y + r.getHeight() * 0.5f, true);
    g.setGradientFill (body);
    g.fillEllipse (r.reduced (1.2f));
    g.setColour (Colours::white.withAlpha (lit ? 0.7f : 0.25f));
    g.fillEllipse (Rectangle<float> (r.getWidth() * 0.25f, r.getHeight() * 0.18f).withCentre (c.translated (-r.getWidth() * 0.12f, -r.getHeight() * 0.2f)));
}

void BypassButton::paintButton (Graphics& g, bool over, bool down)
{
    auto r = getLocalBounds().toFloat().reduced (2.0f);
    // chrome bezel
    ColourGradient bez (Colour (0xffd8d8dc), r.getX(), r.getY(), Colour (0xff2a2a2c), r.getX(), r.getBottom(), false);
    bez.addColour (0.5, Colour (0xff6a6a70));
    g.setGradientFill (bez);
    g.fillRoundedRectangle (r, 7.0f);
    auto inner = r.reduced (2.5f);
    ColourGradient face (Colour (down ? 0xff111112 : 0xff2a2a2d), inner.getX(), inner.getY(),
                         Colour (0xff0d0d0e), inner.getX(), inner.getBottom(), false);
    g.setGradientFill (face);
    g.fillRoundedRectangle (inner, 5.0f);
    if (over) { g.setColour (Colours::white.withAlpha (0.04f)); g.fillRoundedRectangle (inner, 5.0f); }

    const bool engaged = getToggleState();
    const Colour ic = engaged ? Colour (0xffff6a3d) : sc::text;
    auto iconArea = inner.removeFromLeft (inner.getHeight() + 14.0f).reduced (12.0f, 8.0f);
    if (engaged)
    {
        ColourGradient glow (ic.withAlpha (0.35f), iconArea.getCentreX(), iconArea.getCentreY(), ic.withAlpha (0.0f), iconArea.getCentreX() + 20, iconArea.getCentreY(), true);
        g.setGradientFill (glow); g.fillEllipse (iconArea.expanded (10.0f));
    }
    sd::powerIcon (g, iconArea, ic, 2.4f);
    sd::spacedText (g, "BYPASS", srui::Fonts::labelBoldFont (19.0f), inner.withTrimmedRight (10.0f), 1.6f,
                    engaged ? ic : sc::text);
}

void IconButton::paintButton (Graphics& g, bool over, bool down)
{
    auto r = getLocalBounds().toFloat().reduced (1.5f);
    // raised chrome-edged square
    ColourGradient bez (Colour (0xffa8a8ae), r.getX(), r.getY(), Colour (0xff1e1e20), r.getX(), r.getBottom(), false);
    g.setGradientFill (bez);
    g.fillRoundedRectangle (r, 5.0f);
    auto in = r.reduced (1.6f);
    ColourGradient face (Colour (down ? 0xff0f0f10 : 0xff2b2b2e), in.getX(), in.getY(), Colour (0xff111112), in.getX(), in.getBottom(), false);
    g.setGradientFill (face);
    g.fillRoundedRectangle (in, 4.0f);
    if (over) { g.setColour (Colours::white.withAlpha (0.05f)); g.fillRoundedRectangle (in, 4.0f); }
    switch (icon)
    {
        case Icon::prev: sd::chevron (g, in, false, sc::text, 1.8f); break;
        case Icon::next: sd::chevron (g, in, true,  sc::text, 1.8f); break;
        case Icon::save: sd::saveIcon (g, in, sc::text, 1.5f); break;
    }
}

//==============================================================================
#if SR_ACTIVE_DEV
struct EditorContent::DevPanel : public Component
{
    DevPanel (AudioProcessorValueTreeState& s)
    {
        using APVTS = AudioProcessorValueTreeState;
        cand.addItemList ({ "V1: v1", "C1: wider+drive6", "C2: x1.25+drive9", "C3: x1.5+drive12", "C4: product", "S1: strong", "S2: bolder", "S3: S1-S2 middle" }, 1);
        candAtt = std::make_unique<APVTS::ComboBoxAttachment> (s, sractive::params::devCand.getParamID(), cand);
        addAndMakeVisible (cand);
        proto.addItemList ({ "Proto A: Basic EQ", "Proto B: Interactive" }, 1);
        protoAtt = std::make_unique<APVTS::ComboBoxAttachment> (s, sractive::params::devProto.getParamID(), proto);
        for (auto* sl : { &depth, &q })
        {
            sl->setSliderStyle (Slider::LinearHorizontal);
            sl->setTextBoxStyle (Slider::TextBoxRight, false, 56, 20);
            sl->setColour (Slider::textBoxTextColourId, sc::text);
            addAndMakeVisible (*sl);
        }
        depthAtt = std::make_unique<APVTS::SliderAttachment> (s, sractive::params::devMidDepth.getParamID(), depth);
        qAtt     = std::make_unique<APVTS::SliderAttachment> (s, sractive::params::devMidQ.getParamID(), q);
        sat.setButtonText ("Saturation");
        sat.setColour (ToggleButton::textColourId, sc::text);
        satAtt = std::make_unique<APVTS::ButtonAttachment> (s, sractive::params::devSat.getParamID(), sat);
        addAndMakeVisible (proto); addAndMakeVisible (sat);
    }
    void paint (Graphics& g) override
    {
        g.setColour (Colour (0xf0101012)); g.fillRoundedRectangle (getLocalBounds().toFloat(), 6.0f);
        g.setColour (Colour (0xffff6a3d)); g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (0.5f), 6.0f, 1.0f);
        g.setFont (srui::Fonts::labelBoldFont (15.0f));
        g.drawText ("DEV VOICING (not in release)", 10, 4, getWidth() - 20, 18, Justification::centredLeft);
        g.setColour (sc::textDim); g.setFont (srui::Fonts::labelFont (15.0f));
        g.drawText ("MID (-9=cand)", 10, 58, 90, 22, Justification::centredLeft);
        g.drawText ("MID Q (2=cand)", 10, 84, 90, 22, Justification::centredLeft);
        g.drawText ("Candidate", 10, 110, 90, 26, Justification::centredLeft);
    }
    void resized() override
    {
        proto.setBounds (10, 26, 180, 26); sat.setBounds (196, 26, 110, 26);
        depth.setBounds (100, 58, getWidth() - 110, 22); q.setBounds (100, 84, getWidth() - 110, 22);
        cand.setBounds (100, 110, getWidth() - 110, 26);
    }
    ComboBox proto, cand; Slider depth, q; ToggleButton sat;
    std::unique_ptr<AudioProcessorValueTreeState::ComboBoxAttachment> protoAtt, candAtt;
    std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> depthAtt, qAtt;
    std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment> satAtt;
};
#endif

//==============================================================================
EditorContent::EditorContent (SRActiveProcessor& p) : proc (p)
{
    auto& s = proc.apvts;
    auto setupKnob = [this] (Slider& k, const String& tip)
    {
        k.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
        k.setRotaryParameters (MathConstants<float>::pi * 1.25f, MathConstants<float>::pi * 2.75f, true);
        k.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        k.setMouseDragSensitivity (220);
        k.setVelocityBasedMode (false);
        k.setPopupDisplayEnabled (false, false, nullptr);
        k.setTooltip (tip);
        addAndMakeVisible (k);
    };
    setupKnob (gain,   "GAIN  -12 ... +12 dB into the preamp: more = denser, a little louder  (double-click: reset to 0 dB)");
    setupKnob (bass,   "BASS  +/-19.2 dB @ 50 Hz  (double-click: reset, drag + Ctrl/Cmd: fine)");
    setupKnob (volume, "VOLUME  -inf ... +12 dB  (double-click: reset to 0 dB)");
    setupKnob (input,  "INPUT  -24 ... +24 dB: level coming into SR-ACTIVE  (double-click: 0 dB)");
    setupKnob (output, "OUTPUT  -24 ... +24 dB: level leaving SR-ACTIVE  (double-click: 0 dB)");
    setupKnob (treble, "TREBLE  +/-20.8 dB @ 6 kHz  (double-click: reset, drag + Ctrl/Cmd: fine)");

    using APVTS = AudioProcessorValueTreeState;
    gainAtt   = std::make_unique<APVTS::SliderAttachment> (s, sractive::params::gain.getParamID(), gain);
    bassAtt   = std::make_unique<APVTS::SliderAttachment> (s, sractive::params::bass.getParamID(), bass);
    volumeAtt = std::make_unique<APVTS::SliderAttachment> (s, sractive::params::volume.getParamID(), volume);
    trebleAtt = std::make_unique<APVTS::SliderAttachment> (s, sractive::params::treble.getParamID(), treble);
    inputAtt  = std::make_unique<APVTS::SliderAttachment> (s, sractive::params::input.getParamID(), input);
    outputAtt = std::make_unique<APVTS::SliderAttachment> (s, sractive::params::output.getParamID(), output);
    input.setDoubleClickReturnValue (true, 0.0);
    output.setDoubleClickReturnValue (true, 0.0);
    gain.setDoubleClickReturnValue (true, 0.0);
    bass.setDoubleClickReturnValue (true, 0.0);
    treble.setDoubleClickReturnValue (true, 0.0);
    volume.setDoubleClickReturnValue (true, 0.0);
    // Fine adjustment: Ctrl / Cmd drag (JUCE velocity-mode modifier)
    for (auto* k : { &gain, &bass, &volume, &treble, &input, &output })
        k->setVelocityModeParameters (0.4, 1, 0.0, true, ModifierKeys::ctrlAltCommandModifiers);

    gainBox   = std::make_unique<ValueBox> (*s.getParameter (sractive::params::gain.getParamID()),   [] (float v) { return sractive::params::gainToText (v); });
    bassBox   = std::make_unique<ValueBox> (*s.getParameter (sractive::params::bass.getParamID()),   [] (float v) { return sractive::params::gainToText (v); });
    volumeBox = std::make_unique<ValueBox> (*s.getParameter (sractive::params::volume.getParamID()), [] (float v) { return sractive::params::volumeToText (v); });
    trebleBox = std::make_unique<ValueBox> (*s.getParameter (sractive::params::treble.getParamID()), [] (float v) { return sractive::params::gainToText (v); });
    inputBox  = std::make_unique<ValueBox> (*s.getParameter (sractive::params::input.getParamID()),  [] (float v) { return sractive::params::gainToText (v); });
    outputBox = std::make_unique<ValueBox> (*s.getParameter (sractive::params::output.getParamID()), [] (float v) { return sractive::params::gainToText (v); });
    for (auto* b : { inputBox.get(), outputBox.get() }) b->setFont (srui::Fonts::labelFont (12.0f));
    for (auto* b : { gainBox.get(), bassBox.get(), volumeBox.get(), trebleBox.get(), inputBox.get(), outputBox.get() }) addAndMakeVisible (*b);

    presetBox.setTooltip ("Factory and user presets");
    presetBox.onChange = [this]
    {
        const int idx = presetBox.getSelectedItemIndex();
        if (idx >= 0) proc.presets.loadByIndex (idx);
        shownPresetText.clear();
    };
    addAndMakeVisible (presetBox);
    rebuildPresetList();

    prevBtn.setTooltip ("Previous preset"); nextBtn.setTooltip ("Next preset"); saveBtn.setTooltip ("Save user preset");
    prevBtn.onClick = [this] { proc.presets.step (-1); shownPresetText.clear(); };
    nextBtn.onClick = [this] { proc.presets.step (+1); shownPresetText.clear(); };
    saveBtn.onClick = [this] { showSaveDialog(); };
    for (auto* b : { &prevBtn, &nextBtn, &saveBtn }) addAndMakeVisible (*b);
    comboPrevHotspot.addMouseListener (this, false);
    comboPrevHotspot.setInterceptsMouseClicks (true, false);
    comboPrevHotspot.setMouseCursor (MouseCursor::PointingHandCursor);
    addAndMakeVisible (comboPrevHotspot);

    bypassBtn.setTooltip ("Bypass: passes the input untouched (click-free crossfade)");
    bypassAtt = std::make_unique<APVTS::ButtonAttachment> (s, sractive::params::bypass.getParamID(), bypassBtn);
    addAndMakeVisible (bypassBtn);

    inLed.setTooltip ("IN (after INPUT): green = signal, yellow = solid level (-12 dBFS), red = peaks near full scale (-3 dBFS). In BYPASS: the raw input.");
    outLed.setTooltip ("OUT: green = signal, yellow = solid level (-12 dBFS), red = peaks near full scale (-3 dBFS) or the output limiter is working. Stays red: lower OUTPUT or VOLUME.");
    addAndMakeVisible (inLed); addAndMakeVisible (outLed);

   #if SR_ACTIVE_DEV
    devPanel = std::make_unique<DevPanel> (s);
    addChildComponent (*devPanel);
   #endif

    setSize (designW, designH);
    timerCallback();   // show preset name / values immediately
    startTimerHz (30);
}

EditorContent::~EditorContent() { stopTimer(); }

void EditorContent::resized()
{
    auto knob = [] (Slider& k, Point<float> c, float r) { k.setBounds (Rectangle<float> (r * 2, r * 2).withCentre (c).toNearestInt()); };
    knob (gain, gainC, knobR);
    knob (bass, bassC, knobR);
    knob (volume, volumeC, volR);
    knob (treble, trebleC, knobR);
    gainBox->setBounds   (Rectangle<int> (86, 24).withCentre ({ (int) gainC.x,   469 }));
    bassBox->setBounds   (Rectangle<int> (86, 24).withCentre ({ (int) bassC.x,   469 }));
    volumeBox->setBounds (Rectangle<int> (86, 24).withCentre ({ (int) volumeC.x, 469 }));
    trebleBox->setBounds (Rectangle<int> (86, 24).withCentre ({ (int) trebleC.x, 469 }));
    knob (input, inputC, trimR);
    knob (output, outputC, trimR);
    inputBox->setBounds  (Rectangle<int> (64, 18).withCentre ({ (int) inputC.x,  585 }));
    outputBox->setBounds (Rectangle<int> (64, 18).withCentre ({ (int) outputC.x, 585 }));

    presetBox.setBounds (110, 201, 234, 33);
    comboPrevHotspot.setBounds (112, 203, 34, 29);
    prevBtn.setBounds (365, 201, 36, 33);
    nextBtn.setBounds (413, 201, 36, 33);
    saveBtn.setBounds (463, 201, 36, 33);

    bypassBtn.setBounds (228, 520, 144, 43);
    inLed.setBounds  ((int) inputC.x + 28, 543, 14, 14);
    outLed.setBounds ((int) outputC.x - 42, 543, 14, 14);
   #if SR_ACTIVE_DEV
    devPanel->setBounds (150, 254, 320, 142);
   #endif
}

void EditorContent::mouseUp (const MouseEvent& e)
{
    if (e.eventComponent == &comboPrevHotspot)
    {
        proc.presets.step (-1);
        shownPresetText.clear();
        return;
    }
   #if SR_ACTIVE_DEV
    if (versionArea.contains (e.getPosition()))
        devPanel->setVisible (! devPanel->isVisible());
   #endif
}

void EditorContent::rebuildPresetList()
{
    presetBox.clear (dontSendNotification);
    const auto names = proc.presets.getAllPresetNames();
    const int nf = proc.presets.getNumFactoryPresets();
    for (int i = 0; i < names.size(); ++i)
    {
        if (i == nf) presetBox.addSeparator();
        presetBox.addItem (names[i], i + 1);
    }
    shownPresetText.clear();
}

void EditorContent::showSaveDialog()
{
    saveDialog = std::make_unique<AlertWindow> ("Save Preset", "Name for the user preset (GAIN / BASS / TREBLE / VOLUME are stored):", MessageBoxIconType::NoIcon);
    saveDialog->addTextEditor ("name", proc.presets.getCurrentPresetName() + " 2");
    saveDialog->addButton ("Save", 1, KeyPress (KeyPress::returnKey));
    saveDialog->addButton ("Cancel", 0, KeyPress (KeyPress::escapeKey));
    // The editor can be closed while the dialog is open: the callback only touches us through a SafePointer.
    saveDialog->enterModalState (true, ModalCallbackFunction::create ([safe = Component::SafePointer<EditorContent> (this)] (int result)
    {
        auto* self = safe.getComponent();
        if (self == nullptr) return;
        if (result == 1 && self->saveDialog != nullptr)
        {
            const auto name = self->saveDialog->getTextEditorContents ("name");
            if (! self->proc.presets.saveUserPreset (name))
                AlertWindow::showMessageBoxAsync (MessageBoxIconType::WarningIcon, "Save Preset", "Could not save the preset.");
            self->rebuildPresetList();
        }
        self->saveDialog.reset();
    }), false);
}

void EditorContent::timerCallback()
{
    for (auto* b : { gainBox.get(), bassBox.get(), volumeBox.get(), trebleBox.get(), inputBox.get(), outputBox.get() }) b->refresh();

    auto text = proc.presets.getCurrentPresetName() + (proc.presets.isModified() ? " *" : "");
    if (text != shownPresetText)
    {
        shownPresetText = text;
        presetBox.setText (text, dontSendNotification);
    }

    const auto now = Time::getMillisecondCounter();
    // Both LEDs: off / green >= -40 dBFS / yellow >= -12 dBFS / red >= -3 dBFS. A hard pick or slap
    // on a well-set level flashes yellow, peaks that need backing off flash red. Each colour is held
    // so a single transient stays visible.
    auto ledLevel = [] (float pk) { return pk >= 0.7079f ? 3 : pk >= 0.2512f ? 2 : pk >= 0.01f ? 1 : 0; };
    static constexpr juce::uint32 holdMs[] = { 0, 150, 500, 1500 };

    // IN: level after INPUT (raw input in BYPASS). The peak is read and cleared in one step.
    const float inPk = proc.inputPeak.exchange (0.0f);
    int level = ledLevel (inPk);
    if (proc.inputClipped.exchange (false)) level = 3;
    if (level >= inShown || now >= inHoldUntil) { inShown = level; inHoldUntil = now + holdMs[level]; }
    static const Colour ledColours[] = { srui::colours::ledGreen, srui::colours::ledGreen, srui::colours::ledAmber, srui::colours::ledRed };
    inLed.setState (inShown > 0, ledColours[inShown]);
    // OUT: final output. Also red while the soft ceiling is working.
    const float outPk = proc.outputPeak.exchange (0.0f);
    int outLevel = ledLevel (outPk);
    if (proc.ceilingEngaged.exchange (false)) outLevel = 3;
    if (outLevel >= outShown || now >= outHoldUntil) { outShown = outLevel; outHoldUntil = now + holdMs[outLevel]; }
    outLed.setState (outShown > 0, ledColours[outShown]);
}

//==============================================================================
void EditorContent::drawTicks (Graphics& g, Point<float> c, float r, int numTicks, float size)
{
    for (int i = 0; i < numTicks; ++i)
    {
        const float t = (float) i / (float) (numTicks - 1);
        const float a = kStartAngle + t * (kEndAngle - kStartAngle);
        const bool centre = (i == numTicks / 2);
        const float r0 = r + (centre ? 0.0f : 3.0f) * size, r1 = r + (centre ? 16.0f : 11.0f) * size;
        const Point<float> p0 (c.x + r0 * std::sin (a), c.y - r0 * std::cos (a));
        const Point<float> p1 (c.x + r1 * std::sin (a), c.y - r1 * std::cos (a));
        g.setColour (Colours::black.withAlpha (0.7f));
        g.drawLine (Line<float> (p0, p1), (centre ? 3.6f : 2.6f) * std::sqrt (size));
        g.setColour (centre ? Colours::white : Colour (0xffd8d8d8));
        g.drawLine (Line<float> (p0, p1), (centre ? 2.4f : 1.6f) * std::sqrt (size));
    }
    if (size < 1.0f) return;   // small knobs: no "0" label
    g.setColour (sc::text);
    g.setFont (srui::Fonts::labelBoldFont (17.0f));
    g.drawText ("0", Rectangle<float> (30, 20).withCentre ({ c.x, c.y - r - 27.0f }), Justification::centred);
}

void EditorContent::paintBackground (Graphics& g)
{
    const auto W = (float) designW, H = (float) designH;
    const auto full = Rectangle<float> (W, H);

    // --- outer metal frame -------------------------------------------------
    g.setColour (Colours::black);
    g.fillRoundedRectangle (full, 22.0f);
    auto frame = full.reduced (4.0f);
    ColourGradient metal (Colour (0xff3c3c3f), 0, 0, Colour (0xff121213), W, H, false);
    metal.addColour (0.25, Colour (0xff1b1b1c));
    metal.addColour (0.5, Colour (0xff2e2e30));
    metal.addColour (0.75, Colour (0xff161617));
    g.setGradientFill (metal);
    g.fillRoundedRectangle (frame, 19.0f);
    sd::textureNoise (g, frame, 0.35f, 11);
    // chrome rim
    ColourGradient rim (Colour (0xffc9c9cd), 0, 0, Colour (0xff2c2c2e), 0, H, false);
    rim.addColour (0.45, Colour (0xff6b6b70));
    rim.addColour (0.55, Colour (0xffa9a9ae));
    g.setGradientFill (rim);
    g.drawRoundedRectangle (frame.reduced (1.0f), 19.0f, 2.0f);

    // --- inner panel -----------------------------------------------------------
    auto inner = full.reduced (22.0f, 22.0f).withTrimmedBottom (32.0f);
    g.setColour (Colours::black);
    g.fillRoundedRectangle (inner.expanded (2.0f), 10.0f);
    ColourGradient panel (Colour (0xff1a1a1b), inner.getCentreX(), inner.getY() + 120, Colour (0xff0b0b0c), inner.getX(), inner.getBottom(), true);
    g.setGradientFill (panel);
    g.fillRoundedRectangle (inner, 9.0f);
    sd::textureNoise (g, inner, 0.18f, 23);
    ColourGradient innerRim (Colour (0xff8d8d92), 0, inner.getY(), Colour (0xff3a3a3d), 0, inner.getBottom(), false);
    g.setGradientFill (innerRim);
    g.drawRoundedRectangle (inner, 9.0f, 1.6f);

    // --- corner brackets with screws ----------------------------------------
    auto bracket = [&] (bool right, bool bottom)
    {
        Path p;
        const float s = 64.0f, t = 20.0f;
        p.startNewSubPath (0, 0); p.lineTo (s, 0); p.lineTo (s - t, t); p.lineTo (t, t); p.lineTo (t, s - t); p.lineTo (0, s); p.closeSubPath();
        auto tf = AffineTransform::scale (right ? -1.0f : 1.0f, bottom ? -1.0f : 1.0f)
                      .translated (right ? W - 6.0f : 6.0f, bottom ? H - 6.0f : 6.0f);
        p.applyTransform (tf);
        const auto b = p.getBounds();
        ColourGradient cg (Colour (0xffb8b8bc), b.getX(), b.getY(), Colour (0xff3a3a3d), b.getRight(), b.getBottom(), false);
        cg.addColour (0.5, Colour (0xff76767b));
        g.setGradientFill (cg);
        g.fillPath (p);
        {
            Graphics::ScopedSaveState ss (g);
            g.reduceClipRegion (p);
            sd::textureNoise (g, b, 0.6f, (uint32) (right * 2 + bottom + 31));
        }
        g.setColour (Colours::black.withAlpha (0.8f));
        g.strokePath (p, PathStrokeType (1.0f));
    };
    bracket (false, false); bracket (true, false); bracket (false, true); bracket (true, true);
    sd::screw (g, { 38.0f, 38.0f }, 7.5f);
    sd::screw (g, { W - 38.0f, 38.0f }, 7.5f);
    sd::screw (g, { 38.0f, H - 38.0f }, 7.5f);
    sd::screw (g, { W - 38.0f, H - 38.0f }, 7.5f);

    // --- bottom bar slashes ------------------------------------------------------
    auto slashes = [&] (float x)
    {
        for (int i = 0; i < 3; ++i)
        {
            Path s;
            const float x0 = x + (float) i * 14.0f;
            s.addQuadrilateral (x0 + 8, H - 48, x0 + 16, H - 48, x0 + 8, H - 30, x0, H - 30);
            g.setColour (Colour (0xff080808)); g.fillPath (s);
            g.setColour (Colours::white.withAlpha (0.12f)); g.strokePath (s, PathStrokeType (0.7f));
        }
    };
    slashes (104.0f); slashes (448.0f);

    // --- header -------------------------------------------------------------
    {
        // logo: "SR | SR-AUDIO"
        sd::chromeText (g, "SR", srui::Fonts::displayFont (27.0f), { 198.0f, 22.0f, 70.0f, 32.0f }, -0.30f, -1.5f, true);
        g.setColour (sc::silver.withAlpha (0.8f));
        g.drawLine (277.0f, 28.0f, 272.0f, 50.0f, 1.2f);
        sd::spacedText (g, "SR-AUDIO", srui::Fonts::displayFont (15.0f), { 284.0f, 26.0f, 120.0f, 26.0f }, 0.5f, sc::silver, Justification::left);
        g.setColour (sc::lineLight.withAlpha (0.8f));
        g.drawLine (105.0f, 39.0f, 188.0f, 39.0f, 1.0f);
        g.drawLine (412.0f, 39.0f, 495.0f, 39.0f, 1.0f);

        sd::chromeText (g, "SR-ACTIVE", srui::Fonts::displayFont (66.0f), { 40.0f, 66.0f, 520.0f, 70.0f }, -0.30f, -3.0f, true);
        sd::spacedText (g, "VINTAGE BASS PREAMP", srui::Fonts::displayFont (12.5f), { 100.0f, 130.0f, 400.0f, 18.0f }, 6.2f, sc::silver);

        // chamfered header outline
        Path hdr;
        hdr.startNewSubPath (34.0f, 128.0f); hdr.lineTo (70.0f, 150.0f); hdr.lineTo (150.0f, 150.0f);
        hdr.lineTo (162.0f, 160.0f); hdr.lineTo (438.0f, 160.0f); hdr.lineTo (450.0f, 150.0f);
        hdr.lineTo (530.0f, 150.0f); hdr.lineTo (566.0f, 128.0f);
        g.setColour (Colours::black.withAlpha (0.8f));
        g.strokePath (hdr, PathStrokeType (2.2f), AffineTransform::translation (0, 1.0f));
        ColourGradient hl (Colour (0x00ffffff), 34, 0, Colour (0x00ffffff), 566, 0, false);
        hl.addColour (0.5, Colour (0xd0ffffff));
        hl.addColour (0.15, Colour (0x50ffffff)); hl.addColour (0.85, Colour (0x50ffffff));
        g.setGradientFill (hl);
        g.strokePath (hdr, PathStrokeType (1.0f));
    }

    // --- preset strip ----------------------------------------------------------
    {
        auto strip = Rectangle<float> (36.0f, 172.0f, 528.0f, 78.0f);
        g.setColour (Colours::black.withAlpha (0.25f)); g.fillRect (strip);
        g.setColour (sc::line); g.drawLine (36.0f, 172.0f, 564.0f, 172.0f, 1.0f);
        sd::spacedText (g, "PRESET", srui::Fonts::displayFont (10.5f), { 110.0f, 180.0f, 100.0f, 14.0f }, 3.4f, sc::silver, Justification::left);
    }

    // --- control section ------------------------------------------------------
    {
        auto sec = Rectangle<float> (36.0f, 254.0f, 528.0f, 246.0f);
        Path box;
        box.addRoundedRectangle (sec, 4.0f);
        g.setColour (Colour (0xff111112).withAlpha (0.7f)); g.fillPath (box);
        g.setColour (sc::line); g.strokePath (box, PathStrokeType (1.0f));
        g.setColour (Colours::white.withAlpha (0.05f)); g.drawLine (sec.getX() + 4, sec.getY() + 1, sec.getRight() - 4, sec.getY() + 1, 1.0f);
        // separators (fade at ends)
        for (float x : { 168.0f, 300.0f, 432.0f })
        {
            ColourGradient sg (Colour (0x00444448), x, 270.0f, Colour (0x00444448), x, 490.0f, false);
            sg.addColour (0.5, Colour (0xff4a4a4e));
            g.setGradientFill (sg);
            g.fillRect (x, 270.0f, 1.0f, 220.0f);
        }
        drawTicks (g, gainC, knobR + 6.0f, 11);
        drawTicks (g, bassC, knobR + 6.0f, 11);
        drawTicks (g, volumeC, volR + 6.0f, 11);
        drawTicks (g, trebleC, knobR + 6.0f, 11);
        const auto nameFont = srui::Fonts::displayFont (17.0f);
        sd::spacedText (g, "GAIN",   nameFont, Rectangle<float> (128, 24).withCentre ({ gainC.x,   441.0f }), 3.0f, sc::text);
        sd::spacedText (g, "BASS",   nameFont, Rectangle<float> (128, 24).withCentre ({ bassC.x,   441.0f }), 3.0f, sc::text);
        sd::spacedText (g, "VOLUME", nameFont, Rectangle<float> (128, 24).withCentre ({ volumeC.x, 441.0f }), 3.0f, sc::text);
        sd::spacedText (g, "TREBLE", nameFont, Rectangle<float> (128, 24).withCentre ({ trebleC.x, 441.0f }), 3.0f, sc::text);
    }

    // --- footer ---------------------------------------------------------------
    {
        g.setColour (sc::line); g.drawLine (36.0f, 505.0f, 564.0f, 505.0f, 1.0f);
        const auto trimFont = srui::Fonts::displayFont (10.0f);
        sd::spacedText (g, "INPUT",  trimFont, Rectangle<float> (80, 14).withCentre ({ inputC.x,  515.0f }), 2.0f, sc::silver);
        sd::spacedText (g, "OUTPUT", trimFont, Rectangle<float> (80, 14).withCentre ({ outputC.x, 515.0f }), 2.0f, sc::silver);
        drawTicks (g, inputC, trimR + 3.0f, 11, 0.45f);
        drawTicks (g, outputC, trimR + 3.0f, 11, 0.45f);
        g.setColour (sc::textDim); g.setFont (srui::Fonts::labelFont (9.0f));
        g.drawText ("IN",  (int) inputC.x + 23, 559, 24, 10, Justification::centred);
        g.drawText ("OUT", (int) outputC.x - 47, 559, 24, 10, Justification::centred);
        ColourGradient l1 (Colour (0x00808085), 150, 0, Colour (0xff808085), 214, 0, false);
        g.setGradientFill (l1); g.fillRect (150.0f, 540.0f, 64.0f, 1.0f);
        ColourGradient l2 (Colour (0xff808085), 386, 0, Colour (0x00808085), 450, 0, false);
        g.setGradientFill (l2); g.fillRect (386.0f, 540.0f, 64.0f, 1.0f);
        const String verText = String ("v" SR_ACTIVE_VERSION_STRING) + (SR_ACTIVE_VOICING_INDEX != SR_ACTIVE_PRODUCT_VOICING_INDEX && ! SR_ACTIVE_DEV ? String (" " SR_ACTIVE_VOICING_NAME) : String());
        sd::spacedText (g, verText, srui::Fonts::displayFont (10.5f), versionArea.toFloat(), 1.4f, sc::silver, Justification::centred);
    }
}

void EditorContent::paint (Graphics& g)
{
    // Background is static: render once per physical scale into a cache.
    const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
    if (backgroundCache.isNull() || std::abs (scale - backgroundCacheScale) > 0.01f)
    {
        backgroundCacheScale = scale;
        backgroundCache = Image (Image::ARGB, roundToInt (designW * scale), roundToInt (designH * scale), true);
        Graphics bg (backgroundCache);
        bg.addTransform (AffineTransform::scale (scale));
        paintBackground (bg);
    }
    g.drawImage (backgroundCache, Rectangle<float> ((float) designW, (float) designH), RectanglePlacement::stretchToFit);
}

//==============================================================================
SRActiveEditor::SRActiveEditor (SRActiveProcessor& p) : AudioProcessorEditor (p), content (p)
{
    setLookAndFeel (&lnf);
    content.setLookAndFeel (&lnf);
    addAndMakeVisible (content);
    setResizable (true, true);
    setResizeLimits (450, 492, 1200, 1312);
    if (auto* c = getConstrainer()) c->setFixedAspectRatio ((double) EditorContent::designW / EditorContent::designH);
    setSize (EditorContent::designW, EditorContent::designH);
}

SRActiveEditor::~SRActiveEditor()
{
    content.setLookAndFeel (nullptr);
    setLookAndFeel (nullptr);
}

void SRActiveEditor::resized()
{
    const float s = (float) getWidth() / (float) EditorContent::designW;
    content.setTransform (AffineTransform::scale (s));
}
