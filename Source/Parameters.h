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

#if SR_ACTIVE_DEV
// Developer-only voicing parameters (not present in release builds).
inline const juce::ParameterID devProto    { "dev_proto",     1 };
inline const juce::ParameterID devMidDepth { "dev_mid_depth", 1 };
inline const juce::ParameterID devMidQ     { "dev_mid_q",     1 };
inline const juce::ParameterID devSat      { "dev_sat",       1 };
inline const juce::ParameterID devCand     { "dev_cand",      1 };
#endif

// Input (GAIN) and output (VOLUME) both span -24 ... +24 dB, linear in dB, 0 dB at 12 o'clock.
constexpr float volumeMinDb = -24.0f;
constexpr float volumeMaxDb = 24.0f;
constexpr float gainMaxDb   = 24.0f;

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
