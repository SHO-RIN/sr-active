#include "SRLookAndFeel.h"
#include <BinaryData.h>

namespace srui
{
using namespace juce;

//==============================================================================
Typeface::Ptr Fonts::display()
{
    static auto tf = Typeface::createSystemTypefaceFor (BinaryData::michroma_MichromaRegular_ttf, BinaryData::michroma_MichromaRegular_ttfSize);
    return tf;
}
Typeface::Ptr Fonts::label()
{
    static auto tf = Typeface::createSystemTypefaceFor (BinaryData::rajdhani_RajdhaniSemiBold_ttf, BinaryData::rajdhani_RajdhaniSemiBold_ttfSize);
    return tf;
}
Typeface::Ptr Fonts::labelBold()
{
    static auto tf = Typeface::createSystemTypefaceFor (BinaryData::rajdhani_RajdhaniBold_ttf, BinaryData::rajdhani_RajdhaniBold_ttfSize);
    return tf;
}

//==============================================================================
namespace draw
{
void textureNoise (Graphics& g, Rectangle<float> area, float alpha, uint32 seed)
{
    // Fine grain + sparse scratches, generated once per call at physical resolution.
    const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
    const int w = jmax (1, roundToInt (area.getWidth() * scale)), h = jmax (1, roundToInt (area.getHeight() * scale));
    Image img (Image::ARGB, w, h, true);
    Random rng ((int64) seed);
    {
        Image::BitmapData bd (img, Image::BitmapData::writeOnly);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
            {
                const float n = rng.nextFloat();
                if (n > 0.55f)
                    bd.setPixelColour (x, y, Colours::white.withAlpha (alpha * (n - 0.55f) * 0.9f));
                else if (n < 0.25f)
                    bd.setPixelColour (x, y, Colours::black.withAlpha (alpha * (0.25f - n) * 2.0f));
            }
    }
    Graphics ig (img);
    for (int i = 0; i < (w * h) / 9000; ++i)   // faint scratches
    {
        const float x = rng.nextFloat() * (float) w, y = rng.nextFloat() * (float) h;
        const float len = 6.0f + rng.nextFloat() * 40.0f * scale, ang = rng.nextFloat() * MathConstants<float>::twoPi;
        ig.setColour (Colours::white.withAlpha (0.025f + rng.nextFloat() * 0.03f));
        ig.drawLine (x, y, x + std::cos (ang) * len, y + std::sin (ang) * len, 0.6f * scale);
    }
    g.drawImage (img, area, RectanglePlacement::stretchToFit);
}

void screw (Graphics& g, Point<float> c, float r)
{
    g.setColour (Colours::black.withAlpha (0.6f));
    g.fillEllipse (Rectangle<float> (r * 2.3f, r * 2.3f).withCentre (c.translated (0.6f, 1.0f)));
    ColourGradient head (Colour (0xffcfcfcf), c.x - r, c.y - r, Colour (0xff2b2b2b), c.x + r, c.y + r, false);
    head.addColour (0.5, Colour (0xff707070));
    g.setGradientFill (head);
    g.fillEllipse (Rectangle<float> (r * 2, r * 2).withCentre (c));
    g.setColour (Colours::black.withAlpha (0.8f));
    g.drawEllipse (Rectangle<float> (r * 2, r * 2).withCentre (c), 0.8f);
    // star / hex socket
    Path star;
    star.addStar (c, 6, r * 0.28f, r * 0.55f, 0.3f);
    g.setColour (Colour (0xff101010));
    g.fillPath (star);
    g.setColour (Colours::white.withAlpha (0.25f));
    g.strokePath (star, PathStrokeType (0.5f), AffineTransform::translation (0.3f, 0.5f));
}

void bevelRect (Graphics& g, Rectangle<float> r, float corner, bool raised)
{
    ColourGradient fill (raised ? Colour (0xff2c2c2e) : Colour (0xff0c0c0d), r.getX(), r.getY(),
                         raised ? Colour (0xff121213) : Colour (0xff1a1a1b), r.getX(), r.getBottom(), false);
    g.setGradientFill (fill);
    g.fillRoundedRectangle (r, corner);
    ColourGradient edge (Colours::white.withAlpha (raised ? 0.55f : 0.08f), r.getX(), r.getY(),
                         Colours::white.withAlpha (raised ? 0.10f : 0.30f), r.getX(), r.getBottom(), false);
    g.setGradientFill (edge);
    g.drawRoundedRectangle (r.reduced (0.5f), corner, 1.0f);
    g.setColour (Colours::black.withAlpha (0.85f));
    g.drawRoundedRectangle (r.expanded (0.7f), corner + 0.7f, 0.9f);
}

static Path textPath (const String& text, const Font& font, float tracking)
{
    GlyphArrangement ga;
    float x = 0;
    for (auto ch : text)
    {
        GlyphArrangement one;
        one.addLineOfText (font, String::charToString (ch), x, 0);
        ga.addGlyphArrangement (one);
        x += GlyphArrangement::getStringWidth (font, String::charToString (ch)) + tracking;
    }
    Path p;
    ga.createPath (p);
    return p;
}

void chromeText (Graphics& g, const String& text, const Font& font, Rectangle<float> area,
                 float shear, float tracking, bool heavyOutline)
{
    Path p = textPath (text, font, tracking);
    p.applyTransform (AffineTransform::shear (shear, 0.0f));
    const auto b = p.getBounds();
    p.applyTransform (AffineTransform::translation (area.getCentreX() - b.getCentreX(), area.getCentreY() - b.getCentreY()));
    const auto pb = p.getBounds();

    // drop shadow + dark extrusion
    for (int i = 4; i >= 1; --i)
    {
        g.setColour (Colours::black.withAlpha (0.22f));
        g.fillPath (p, AffineTransform::translation (0.0f, (float) i * 0.9f));
    }
    if (heavyOutline)
    {
        g.setColour (Colour (0xff050505));
        g.strokePath (p, PathStrokeType (font.getHeight() * 0.045f + 3.0f, PathStrokeType::curved));
    }
    ColourGradient grad (Colour (0xfff7f7f7), 0, pb.getY(), Colour (0xff4a4a4c), 0, pb.getBottom(), false);
    grad.addColour (0.30, Colour (0xffd9d9db));
    grad.addColour (0.48, Colour (0xff8c8c90));
    grad.addColour (0.52, Colour (0xff6c6c70));
    grad.addColour (0.70, Colour (0xffc8c8cc));
    g.setGradientFill (grad);
    if (heavyOutline)   // faux-bold: thicken the glyphs with the same chrome fill
        g.strokePath (p, PathStrokeType (font.getHeight() * 0.045f, PathStrokeType::curved));
    g.fillPath (p);
    // grunge: subtle dark speckles clipped to the glyphs
    {
        Graphics::ScopedSaveState ss (g);
        Path thick;
        PathStrokeType (font.getHeight() * 0.045f).createStrokedPath (thick, p);
        thick.addPath (p);
        g.reduceClipRegion (thick);
        Random rng (42);
        for (int i = 0; i < (int) (pb.getWidth() * pb.getHeight() / 14.0f); ++i)
        {
            g.setColour (Colours::black.withAlpha (0.05f + rng.nextFloat() * 0.18f));
            const float x = pb.getX() + rng.nextFloat() * pb.getWidth(), y = pb.getY() + rng.nextFloat() * pb.getHeight();
            g.fillRect (x, y, 0.6f + rng.nextFloat() * 1.2f, 0.6f + rng.nextFloat() * 0.8f);
        }
    }
    g.setColour (Colours::white.withAlpha (0.55f));
    g.strokePath (p, PathStrokeType (0.6f), AffineTransform::translation (0.0f, -0.4f));
}

void spacedText (Graphics& g, const String& text, const Font& font, Rectangle<float> area,
                 float tracking, Colour c, Justification just)
{
    Path p = textPath (text, font, tracking);
    const auto b = p.getBounds();
    float tx = area.getCentreX() - b.getCentreX();
    if (just.testFlags (Justification::left))  tx = area.getX() - b.getX();
    if (just.testFlags (Justification::right)) tx = area.getRight() - b.getRight();
    p.applyTransform (AffineTransform::translation (tx, area.getCentreY() - b.getCentreY()));
    g.setColour (Colours::black.withAlpha (0.7f));
    g.fillPath (p, AffineTransform::translation (0.0f, 1.0f));
    g.setColour (c);
    g.fillPath (p);
}

void powerIcon (Graphics& g, Rectangle<float> r, Colour c, float t)
{
    const auto ctr = r.getCentre(); const float rad = jmin (r.getWidth(), r.getHeight()) * 0.42f;
    Path arc;
    arc.addCentredArc (ctr.x, ctr.y + rad * 0.08f, rad, rad, 0.0f, 0.65f, MathConstants<float>::twoPi - 0.65f, true);
    g.setColour (c);
    g.strokePath (arc, PathStrokeType (t, PathStrokeType::curved, PathStrokeType::rounded));
    g.drawLine (ctr.x, ctr.y - rad * 1.05f, ctr.x, ctr.y - rad * 0.05f, t);
}

void chevron (Graphics& g, Rectangle<float> r, bool right, Colour c, float t)
{
    Path p;
    const float w = r.getWidth() * 0.28f, h = r.getHeight() * 0.36f;
    const auto ctr = r.getCentre();
    const float d = right ? 1.0f : -1.0f;
    p.startNewSubPath (ctr.x - d * w * 0.5f, ctr.y - h);
    p.lineTo (ctr.x + d * w * 0.5f, ctr.y);
    p.lineTo (ctr.x - d * w * 0.5f, ctr.y + h);
    g.setColour (c);
    g.strokePath (p, PathStrokeType (t, PathStrokeType::mitered, PathStrokeType::rounded));
}

void saveIcon (Graphics& g, Rectangle<float> r, Colour c, float t)
{
    auto b = r.withSizeKeepingCentre (r.getWidth() * 0.5f, r.getHeight() * 0.5f);
    Path p;
    p.startNewSubPath (b.getX(), b.getY());
    p.lineTo (b.getRight() - b.getWidth() * 0.22f, b.getY());
    p.lineTo (b.getRight(), b.getY() + b.getHeight() * 0.22f);
    p.lineTo (b.getRight(), b.getBottom());
    p.lineTo (b.getX(), b.getBottom());
    p.closeSubPath();
    g.setColour (c);
    g.strokePath (p, PathStrokeType (t, PathStrokeType::mitered));
    g.drawRect (Rectangle<float> (b.getX() + b.getWidth() * 0.25f, b.getY(), b.getWidth() * 0.45f, b.getHeight() * 0.3f), t * 0.8f);
    g.drawRect (Rectangle<float> (b.getX() + b.getWidth() * 0.2f, b.getY() + b.getHeight() * 0.55f, b.getWidth() * 0.6f, b.getHeight() * 0.45f), t * 0.8f);
}
} // namespace draw

//==============================================================================
LookAndFeel::LookAndFeel()
{
    setColour (PopupMenu::backgroundColourId, Colour (0xff17171a));
    setColour (PopupMenu::textColourId, colours::text);
    setColour (PopupMenu::highlightedBackgroundColourId, Colour (0xff3a3a3e));
    setColour (PopupMenu::highlightedTextColourId, Colours::white);
    setColour (ComboBox::textColourId, colours::text);
    setColour (ComboBox::arrowColourId, colours::text);
    setColour (Label::textColourId, colours::text);
    setColour (Label::textWhenEditingColourId, colours::text);
    setColour (TextEditor::backgroundColourId, Colour (0xff0a0a0a));
    setColour (TextEditor::textColourId, colours::text);
    setColour (TextEditor::highlightColourId, Colour (0xff505055));
    setColour (TextEditor::outlineColourId, Colours::transparentBlack);
    setColour (TextEditor::focusedOutlineColourId, colours::lineLight);
    setColour (CaretComponent::caretColourId, Colours::white);
    setColour (TooltipWindow::backgroundColourId, Colour (0xff1c1c1f));
    setColour (TooltipWindow::textColourId, colours::text);
    setColour (TooltipWindow::outlineColourId, colours::lineLight);
    setColour (AlertWindow::backgroundColourId, Colour (0xff141416));
    setColour (AlertWindow::textColourId, colours::text);
    setColour (AlertWindow::outlineColourId, colours::lineLight);
    setColour (TextButton::buttonColourId, Colour (0xff222225));
    setColour (TextButton::textColourOffId, colours::text);
}

Typeface::Ptr LookAndFeel::getTypefaceForFont (const Font& f)
{
    if (f.getTypefaceName() == Font::getDefaultSansSerifFontName())
        return Fonts::label();
    return LookAndFeel_V4::getTypefaceForFont (f);
}

Image LookAndFeel::knobBody (int d)
{
    if (auto it = knobCache.find (d); it != knobCache.end())
        return it->second;

    Image img (Image::ARGB, d, d, true);
    Graphics g (img);
    const float R = (float) d * 0.5f;
    const Point<float> c (R, R);
    auto circle = [&] (float r) { return Rectangle<float> (r * 2, r * 2).withCentre (c); };

    // outer chrome ring
    ColourGradient ring (Colour (0xffe9e9ec), R * 0.3f, 0, Colour (0xff1e1e20), R * 1.7f, (float) d, false);
    ring.addColour (0.35, Colour (0xff9a9aa0));
    ring.addColour (0.55, Colour (0xff3c3c40));
    ring.addColour (0.80, Colour (0xff8a8a90));
    g.setGradientFill (ring);
    g.fillEllipse (circle (R - 0.5f));
    g.setColour (Colours::black);
    g.drawEllipse (circle (R - 0.8f), 1.2f);
    // dark gap
    g.setColour (Colour (0xff050505));
    g.fillEllipse (circle (R * 0.90f));
    // body base
    ColourGradient base (Colour (0xff3a3a3d), 0, 0, Colour (0xff0b0b0c), (float) d, (float) d, false);
    g.setGradientFill (base);
    g.fillEllipse (circle (R * 0.86f));

    // conic "machined" highlights: thin wedges with angle-dependent brightness
    {
        Graphics::ScopedSaveState ss (g);
        Path clip; clip.addEllipse (circle (R * 0.86f));
        g.reduceClipRegion (clip);
        const int wedges = 360;
        for (int i = 0; i < wedges; ++i)
        {
            const float a0 = MathConstants<float>::twoPi * (float) i / (float) wedges;
            const float a1 = a0 + MathConstants<float>::twoPi / (float) wedges + 0.004f;
            const float am = 0.5f * (a0 + a1);
            float k = std::pow (0.5f + 0.5f * std::cos (2.0f * (am - 0.7f)), 6.0f) * 0.55f
                    + std::pow (0.5f + 0.5f * std::cos (2.0f * (am + 0.9f)), 10.0f) * 0.20f;
            Path w;
            w.addPieSegment (circle (R * 0.86f), a0, a1, 0.0f);
            g.setColour (Colours::white.withAlpha (jlimit (0.0f, 1.0f, k * 0.55f)));
            g.fillPath (w);
        }
        // concentric grooves
        Random rng (7);
        for (float r = 2.0f; r < R * 0.86f; r += 0.9f)
        {
            g.setColour ((rng.nextBool() ? Colours::white : Colours::black).withAlpha (0.04f + rng.nextFloat() * 0.07f));
            g.drawEllipse (circle (r), 0.5f);
        }
        // soft top-left sheen
        ColourGradient sheen (Colours::white.withAlpha (0.10f), R * 0.5f, R * 0.4f, Colours::transparentWhite, R, R * 1.2f, true);
        g.setGradientFill (sheen);
        g.fillEllipse (circle (R * 0.86f));
    }
    g.setColour (Colours::black.withAlpha (0.8f));
    g.drawEllipse (circle (R * 0.86f), 1.0f);

    knobCache[d] = img;
    return img;
}

void LookAndFeel::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos,
                                    float startAngle, float endAngle, Slider&)
{
    const auto bounds = Rectangle<float> ((float) x, (float) y, (float) w, (float) h);
    const float size = jmin (bounds.getWidth(), bounds.getHeight());
    const auto area = bounds.withSizeKeepingCentre (size, size);
    const auto c = area.getCentre();
    const float R = size * 0.5f;

    // drop shadow
    ColourGradient sh (Colours::black.withAlpha (0.75f), c.x, c.y + R * 0.15f, Colours::transparentBlack, c.x, c.y + R * 1.25f, true);
    g.setGradientFill (sh);
    g.fillEllipse (area.expanded (R * 0.12f).translated (0, R * 0.08f));

    const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
    const int px = jmax (8, roundToInt (size * scale));
    g.drawImage (knobBody (px), area, RectanglePlacement::stretchToFit);

    // pointer
    const float angle = startAngle + pos * (endAngle - startAngle);
    Path ptr;
    const float pw = jmax (2.0f, R * 0.075f);
    ptr.addRoundedRectangle (-pw * 0.5f, -R * 0.80f, pw, R * 0.42f, pw * 0.5f);
    const auto tf = AffineTransform::rotation (angle).translated (c);
    g.setColour (Colours::white.withAlpha (0.18f));
    g.strokePath (ptr, PathStrokeType (pw * 0.9f), tf);
    g.setColour (Colour (0xfff4f4f4));
    g.fillPath (ptr, tf);
}

void LookAndFeel::drawButtonBackground (Graphics& g, Button& b, const Colour&, bool over, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.5f);
    draw::bevelRect (g, r, 5.0f, ! down);
    if (over && ! down)
    {
        g.setColour (Colours::white.withAlpha (0.05f));
        g.fillRoundedRectangle (r, 5.0f);
    }
}

void LookAndFeel::drawComboBox (Graphics& g, int w, int h, bool, int, int, int, int, ComboBox& box)
{
    auto r = Rectangle<float> ((float) w, (float) h).reduced (1.0f);
    draw::bevelRect (g, r, 6.0f, false);
    // left chevron (decorative "previous" affordance, the click is handled by the editor)
    draw::chevron (g, Rectangle<float> (14.0f, (float) h * 0.5f - 9.0f, 18.0f, 18.0f), false, colours::text, 1.6f);
    // dropdown triangle
    Path tri;
    const float cx = (float) w - 26.0f, cy = (float) h * 0.5f;
    tri.addTriangle (cx - 6.5f, cy - 3.0f, cx + 6.5f, cy - 3.0f, cx, cy + 4.5f);
    g.setColour (box.findColour (ComboBox::arrowColourId));
    g.fillPath (tri);
}

void LookAndFeel::positionComboBoxText (ComboBox& box, Label& label)
{
    label.setBounds (40, 1, box.getWidth() - 80, box.getHeight() - 2);
    label.setFont (getComboBoxFont (box));
    label.setJustificationType (Justification::centredLeft);
}

void LookAndFeel::drawPopupMenuBackground (Graphics& g, int w, int h)
{
    g.fillAll (findColour (PopupMenu::backgroundColourId));
    g.setColour (colours::lineLight);
    g.drawRect (0, 0, w, h, 1);
}
}
