// SR-AUDIO shared UI kit — LookAndFeel and drawing helpers.
// Written to be product-independent so it can move into the shared SR-AUDIO UI library
// (SR-ZONE / GRIP COMP) once those repositories are available. Nothing here is SR-ACTIVE specific.
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <map>

namespace srui
{
namespace colours
{
    const juce::Colour bg        { 0xff0e0e0f };
    const juce::Colour panel     { 0xff141415 };
    const juce::Colour line      { 0xff2c2c2e };
    const juce::Colour lineLight { 0xff5a5a5e };
    const juce::Colour text      { 0xffe6e6e6 };
    const juce::Colour textDim   { 0xff9a9a9e };
    const juce::Colour silver    { 0xffd0d0d4 };
    const juce::Colour ledRed    { 0xffff2a1a };
    const juce::Colour ledAmber  { 0xffffb020 };
    const juce::Colour ledGreen  { 0xff38e05a };
}

struct Fonts
{
    static juce::Typeface::Ptr display();     // wide techno face (titles, knob names)
    static juce::Typeface::Ptr label();       // condensed semibold (values, small text)
    static juce::Typeface::Ptr labelBold();
    static juce::Font displayFont (float h)   { return juce::Font (juce::FontOptions (display()).withHeight (h)); }
    static juce::Font labelFont (float h)     { return juce::Font (juce::FontOptions (label()).withHeight (h)); }
    static juce::Font labelBoldFont (float h) { return juce::Font (juce::FontOptions (labelBold()).withHeight (h)); }
};

/** Draw helpers shared between products. */
namespace draw
{
    void textureNoise (juce::Graphics&, juce::Rectangle<float> area, float alpha, juce::uint32 seed);
    void screw (juce::Graphics&, juce::Point<float> c, float r);
    void bevelRect (juce::Graphics&, juce::Rectangle<float>, float corner, bool raised);
    /** Chrome-gradient text (optionally oblique), centred in area. */
    void chromeText (juce::Graphics&, const juce::String&, const juce::Font&, juce::Rectangle<float> area,
                     float shear, float tracking, bool heavyOutline);
    /** Letter-spaced plain text centred in area. */
    void spacedText (juce::Graphics&, const juce::String&, const juce::Font&, juce::Rectangle<float> area,
                     float tracking, juce::Colour, juce::Justification = juce::Justification::centred);
    void powerIcon (juce::Graphics&, juce::Rectangle<float>, juce::Colour, float thickness);
    void chevron (juce::Graphics&, juce::Rectangle<float>, bool right, juce::Colour, float thickness);
    void saveIcon (juce::Graphics&, juce::Rectangle<float>, juce::Colour, float thickness);
}

class LookAndFeel : public juce::LookAndFeel_V4
{
public:
    LookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    void drawComboBox (juce::Graphics&, int w, int h, bool down, int bx, int by, int bw, int bh, juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override { return Fonts::labelFont (17.0f); }
    juce::Font getPopupMenuFont() override { return Fonts::labelFont (17.0f); }
    juce::Font getLabelFont (juce::Label&) override { return Fonts::labelFont (17.0f); }
    void drawPopupMenuBackground (juce::Graphics&, int w, int h) override;
    juce::Typeface::Ptr getTypefaceForFont (const juce::Font&) override;

private:
    juce::Image knobBody (int pixelDiameter);
    std::map<int, juce::Image> knobCache;
};
}
