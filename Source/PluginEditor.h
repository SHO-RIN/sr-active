#pragma once
#include "PluginProcessor.h"
#include "ui/SRLookAndFeel.h"

/** Editable value read-out under each knob (double-click to type, e.g. "+4.5", "-inf"). */
class ValueBox : public juce::Label
{
public:
    ValueBox (juce::RangedAudioParameter& p, std::function<juce::String (float)> fmt);
    void refresh();
    void paint (juce::Graphics&) override;
private:
    void textWasEdited() override;
    juce::RangedAudioParameter& param;
    std::function<juce::String (float)> format;
};

/** Small LED. Colour can change at run time (signal LED: green / yellow / red). */
class Led : public juce::Component, public juce::SettableTooltipClient
{
public:
    explicit Led (juce::Colour c) : colour (c) {}
    void setLit (bool b) { if (b != lit) { lit = b; repaint(); } }
    void setState (bool b, juce::Colour c) { if (b != lit || c != colour) { lit = b; colour = c; repaint(); } }
    void paint (juce::Graphics&) override;
private:
    juce::Colour colour; bool lit = false;
};

class BypassButton : public juce::ToggleButton
{
public:
    BypassButton() : juce::ToggleButton ("BYPASS") {}
    void paintButton (juce::Graphics&, bool over, bool down) override;
};

class IconButton : public juce::Button
{
public:
    enum class Icon { prev, next, save };
    IconButton (Icon i) : juce::Button ({}), icon (i) {}
    void paintButton (juce::Graphics&, bool over, bool down) override;
private:
    Icon icon;
};

/** The design is laid out in a fixed 600 x 656 coordinate space and scaled as a whole,
    so every element stays vector-sharp at any size / HiDPI factor. */
class EditorContent : public juce::Component, private juce::Timer
{
public:
    static constexpr int designW = 600, designH = 656;
    explicit EditorContent (SRActiveProcessor&);
    ~EditorContent() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void paintBackground (juce::Graphics&);
    void drawTicks (juce::Graphics&, juce::Point<float> centre, float radius, int numTicks);
    void rebuildPresetList();
    void showSaveDialog();
    void mouseUp (const juce::MouseEvent&) override;

    SRActiveProcessor& proc;
    juce::Slider gain, bass, volume, treble;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAtt, bassAtt, volumeAtt, trebleAtt;
    std::unique_ptr<ValueBox> gainBox, bassBox, volumeBox, trebleBox;
    juce::ComboBox presetBox;
    IconButton prevBtn { IconButton::Icon::prev }, nextBtn { IconButton::Icon::next }, saveBtn { IconButton::Icon::save };
    juce::Component comboPrevHotspot;
    BypassButton bypassBtn;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAtt;
    Led inLed { srui::colours::ledGreen }, outLed { srui::colours::ledGreen };
    juce::uint32 inHoldUntil = 0, outHoldUntil = 0;
    int inShown = 0;    // 0 off, 1 signal (green), 2 hot (yellow), 3 clip (red)
    int outShown = 0;   // 0 off, 1 signal (green), 2 hot (yellow), 3 soft ceiling working (red)
    juce::String shownPresetText;
    juce::Image backgroundCache;
    float backgroundCacheScale = 0;
    std::unique_ptr<juce::AlertWindow> saveDialog;

   #if SR_ACTIVE_DEV
    struct DevPanel;
    std::unique_ptr<DevPanel> devPanel;
   #endif
    juce::Rectangle<int> versionArea { 470, 530, 90, 22 };
};

class SRActiveEditor : public juce::AudioProcessorEditor
{
public:
    explicit SRActiveEditor (SRActiveProcessor&);
    ~SRActiveEditor() override;
    void resized() override;
    void paint (juce::Graphics& g) override { g.fillAll (juce::Colours::black); }

private:
    srui::LookAndFeel lnf;
    juce::TooltipWindow tooltips { this, 600 };
    EditorContent content;
};
