#include "Parameters.h"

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

    auto gainAttr = AudioParameterFloatAttributes()
                        .withLabel ("dB")
                        .withStringFromValueFunction ([] (float v, int) { return gainToText (v); })
                        .withValueFromStringFunction ([] (const String& s) { return parseDb (s).value_or (0.0f); });

    layout.add (std::make_unique<AudioParameterFloat> (volume, "Volume", volumeRange(), 0.0f,
        AudioParameterFloatAttributes().withLabel ("dB")
            .withStringFromValueFunction ([] (float v, int) { return volumeToText (v); })
            .withValueFromStringFunction ([] (const String& s) { return parseDb (s).value_or (0.0f); })));
    layout.add (std::make_unique<AudioParameterFloat> (bass, "Bass", NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f, gainAttr));
    layout.add (std::make_unique<AudioParameterFloat> (treble, "Treble", NormalisableRange<float> (-13.0f, 13.0f, 0.1f), 0.0f, gainAttr));
    layout.add (std::make_unique<AudioParameterBool> (bypass, "Bypass", false));

   #if SR_ACTIVE_DEV
    layout.add (std::make_unique<AudioParameterChoice> (devProto, "DEV Prototype", StringArray { "A: Basic EQ", "B: Interactive" }, 0));
    layout.add (std::make_unique<AudioParameterFloat> (devMidDepth, "DEV Mid Depth", NormalisableRange<float> (-12.0f, 0.0f, 0.5f), -9.0f));
    layout.add (std::make_unique<AudioParameterFloat> (devMidQ, "DEV Mid Q", NormalisableRange<float> (0.7f, 4.0f, 0.1f), 2.0f));
    layout.add (std::make_unique<AudioParameterBool> (devSat, "DEV Saturation", true));
    layout.add (std::make_unique<AudioParameterChoice> (devCand, "DEV Candidate",
        StringArray { "V1: current", "C1: wider+drive6", "C2: x1.25+drive9", "C3: x1.5+drive12" }, 0));
   #endif
    return layout;
}
}
