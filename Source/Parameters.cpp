#include "Parameters.h"
#include "dsp/SRActiveDSP.h"

namespace sractive::params
{
juce::NormalisableRange<float> volumeRange()
{
    auto from0to1 = [] (float, float, float n)
    {
        if (n >= 0.5f) return (n - 0.5f) * 2.0f * volumeMaxDb;
        const float g = std::pow (n * 2.0f, 3.0f);
        return g <= 1.0e-5f ? volumeMinDb : juce::jmax (volumeMinDb, 20.0f * std::log10 (g));
    };
    auto to0to1 = [] (float, float, float db)
    {
        if (db >= 0.0f) return 0.5f + db / (2.0f * volumeMaxDb);
        if (db <= volumeMinDb) return 0.0f;
        return 0.5f * std::cbrt (std::pow (10.0f, db / 20.0f));
    };
    auto snap = [] (float, float, float db) { return db <= -99.0f ? volumeMinDb : std::round (db * 10.0f) / 10.0f; };
    return { volumeMinDb, volumeMaxDb, from0to1, to0to1, snap };
}

juce::NormalisableRange<float> toneRange (float maxDb)
{
    // Centre-weighted curve: value = max * n (1 + c (1 - |n|)), n = 2p - 1.
    // The value is the effective dB, so the UI, automation and typed values all agree.
    static constexpr float c = (float) sractive::kToneKnobCurve;
    auto from0to1 = [] (float lo, float hi, float p)
    {
        const float mx = 0.5f * (hi - lo), n = juce::jlimit (-1.0f, 1.0f, 2.0f * p - 1.0f);
        return mx * n * (1.0f + c * (1.0f - std::abs (n)));
    };
    auto to0to1 = [] (float lo, float hi, float v)
    {
        const float mx = 0.5f * (hi - lo), e = juce::jlimit (0.0f, 1.0f, std::abs (v) / mx);
        // solve c n^2 - (1 + c) n + e = 0 for n in [0, 1]
        const float n = ((1.0f + c) - std::sqrt (juce::jmax (0.0f, (1.0f + c) * (1.0f + c) - 4.0f * c * e))) / (2.0f * c);
        return 0.5f + 0.5f * (v < 0 ? -n : n);
    };
    auto snap = [] (float lo, float hi, float v) { return juce::jlimit (lo, hi, std::round (v * 10.0f) / 10.0f); };
    return { -maxDb, maxDb, from0to1, to0to1, snap };
}

juce::String volumeToText (float db)
{
    if (db <= -99.0f) return "-inf dB";
    return juce::String (db, 1) + " dB";
}

juce::String gainToText (float db)
{
    if (std::abs (db) < 0.05f) return "0.0 dB";
    return (db > 0 ? "+" : "") + juce::String (db, 1) + " dB";
}

std::optional<float> parseDb (const juce::String& text)
{
    auto t = text.trim().toLowerCase().removeCharacters ("db ");
    if (t.contains ("inf")) return volumeMinDb;
    if (t.isEmpty() || ! t.containsAnyOf ("0123456789")) return std::nullopt;
    return t.getFloatValue();
}

juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    // The host shows "<text> <label>": the text carries no unit, so it never reads "dB dB".
    // (The plug-in's own value boxes use gainToText / volumeToText, which add the unit.)
    auto noUnit = [] (String t) { return t.upToLastOccurrenceOf (" dB", false, false); };
    auto gainAttr = AudioParameterFloatAttributes()
                        .withLabel ("dB")
                        .withStringFromValueFunction ([noUnit] (float v, int) { return noUnit (gainToText (v)); })
                        .withValueFromStringFunction ([] (const String& s) { return parseDb (s).value_or (0.0f); });

    layout.add (std::make_unique<AudioParameterFloat> (volume, "Volume", volumeRange(), 0.0f,
        AudioParameterFloatAttributes().withLabel ("dB")
            .withStringFromValueFunction ([noUnit] (float v, int) { return noUnit (volumeToText (v)); })
            .withValueFromStringFunction ([] (const String& s) { return parseDb (s).value_or (0.0f); })));
   #if SR_ACTIVE_DEV
    const float scale = 1.0f;   // DEV: knob shows the nominal value; candidates scale it in the DSP
   #else
    const float scale = (float) sractive::buildVoicing().knobScale;   // shown value = effective dB
   #endif
    layout.add (std::make_unique<AudioParameterFloat> (bass, "Bass", toneRange (12.0f * scale), 0.0f, gainAttr));
    layout.add (std::make_unique<AudioParameterFloat> (treble, "Treble", toneRange (13.0f * scale), 0.0f, gainAttr));
    layout.add (std::make_unique<AudioParameterBool> (bypass, "Bypass", false));
    // Added after the original parameters, so none of them changes its position.
    layout.add (std::make_unique<AudioParameterFloat> (gain, "Gain", NormalisableRange<float> (-gainMaxDb, gainMaxDb, 0.1f), 0.0f, gainAttr));
    layout.add (std::make_unique<AudioParameterFloat> (input,  "Input",  NormalisableRange<float> (-trimMaxDb, trimMaxDb, 0.1f), 0.0f, gainAttr));
    layout.add (std::make_unique<AudioParameterFloat> (output, "Output", NormalisableRange<float> (-trimMaxDb, trimMaxDb, 0.1f), 0.0f, gainAttr));

   #if SR_ACTIVE_DEV
    layout.add (std::make_unique<AudioParameterChoice> (devProto, "DEV Prototype", StringArray { "A: Basic EQ", "B: Interactive" }, 0));
    layout.add (std::make_unique<AudioParameterFloat> (devMidDepth, "DEV Mid Depth", NormalisableRange<float> (-12.0f, 0.0f, 0.5f), -9.0f));
    layout.add (std::make_unique<AudioParameterFloat> (devMidQ, "DEV Mid Q", NormalisableRange<float> (0.7f, 4.0f, 0.1f), 2.0f));
    layout.add (std::make_unique<AudioParameterBool> (devSat, "DEV Saturation", true));
    layout.add (std::make_unique<AudioParameterChoice> (devCand, "DEV Candidate",
        StringArray { "V1: v1", "C1: wider+drive6", "C2: x1.25+drive9", "C3: x1.5+drive12", "C4: product", "S1: strong", "S2: bolder", "S3: S1-S2 middle" }, SR_ACTIVE_VOICING_INDEX));
   #endif
    return layout;
}
}
