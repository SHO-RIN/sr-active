#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <optional>

namespace sractive::params
{
// Public, automatable parameters (stable IDs — never rename after release).
inline const juce::ParameterID volume { "volume", 1 };
inline const juce::ParameterID bass   { "bass",   1 };
inline const juce::ParameterID treble { "treble", 1 };
inline const juce::ParameterID bypass { "bypass", 1 };
// GAIN was added later. Version hint 2 matters: the AUv2 wrapper orders parameters by (version hint, ID hash),
// so hint 2 puts GAIN after the original four and their AU indices stay the same. Absent in older states -> 0 dB.
inline const juce::ParameterID gain   { "gain",   2 };
// INPUT / OUTPUT trims, added after GAIN. Hint 3 keeps them behind GAIN in the AU order.
inline const juce::ParameterID input  { "input",  3 };
inline const juce::ParameterID output { "output", 3 };

#if SR_ACTIVE_DEV
// Developer-only voicing parameters (not present in release builds).
inline const juce::ParameterID devProto    { "dev_proto",     1 };
inline const juce::ParameterID devMidDepth { "dev_mid_depth", 1 };
inline const juce::ParameterID devMidQ     { "dev_mid_q",     1 };
inline const juce::ParameterID devSat      { "dev_sat",       1 };
inline const juce::ParameterID devCand     { "dev_cand",      1 };
#endif

constexpr float volumeMinDb = -100.0f;   // treated as -inf (mute)
constexpr float volumeMaxDb = 12.0f;
constexpr float gainMaxDb   = 12.0f;   // GAIN: -12 ... +12 dB, linear in dB
constexpr float trimMaxDb   = 24.0f;   // INPUT / OUTPUT: -24 ... +24 dB, linear in dB

/** Volume knob law: upper half linear in dB (0..+12), lower half fader-like
    (gain = (2n)^3), so 12 o'clock is exactly 0 dB and fully CCW is a true mute. */
juce::NormalisableRange<float> volumeRange();
/** BASS / TREBLE range with the centre-weighted curve; value = effective dB. */
juce::NormalisableRange<float> toneRange (float maxDb);
juce::String volumeToText (float db);
juce::String gainToText (float db);
std::optional<float> parseDb (const juce::String& text);

juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
}
