#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

namespace sractive
{
/** Presets contain only the public tone/level parameters: VOLUME / BASS / TREBLE, and GAIN
    (added 2026-12-13; factory presets all use GAIN 0 dB, older user preset files load as 0 dB).
    Factory presets are compiled in (the product ships with "Default" only, owner's decision 2026-12-14).
    The editor shows the factory presets only; the user-preset functions below are kept (and tested) but
    not exposed in the UI. User presets are small XML files in
    <user app data>/SR-AUDIO/SR-ACTIVE/Presets. All file I/O happens on the message thread.
    The preset name and user list are guarded by a lock: hosts may call getStateInformation /
    getCurrentProgram from other threads. Never called from the audio thread. */
class PresetManager
{
public:
    struct Preset { juce::String name; float volumeDb, bassDb, trebleDb, gainDb = 0.0f; };

    explicit PresetManager (juce::AudioProcessorValueTreeState&);

    int getNumFactoryPresets() const;
    juce::String getFactoryPresetName (int) const;
    int getCurrentFactoryIndex() const;
    void loadFactoryPreset (int);

    juce::StringArray getAllPresetNames() const;      // factory first, then user
    int getNumUserPresets() const;
    void loadByIndex (int index);                      // index into getAllPresetNames()
    void step (int delta);
    bool saveUserPreset (const juce::String& name);
    void refreshUserPresets();
    static juce::File getUserPresetFolder();

    juce::String getCurrentPresetName() const;
    void setCurrentPresetName (const juce::String& n);
    bool isModified() const;                           // knobs differ from the loaded preset
    bool differsFrom (const Preset&) const;            // knobs differ from the given preset

    static const std::vector<Preset>& factory();

private:
    void apply (const Preset&);
    Preset clampToRanges (const juce::String& name, double volume, double bass, double treble, double gain) const;
    std::optional<Preset> findByName (const juce::String&) const;

    juce::AudioProcessorValueTreeState& apvts;
    mutable juce::CriticalSection lock;               // guards userPresets and currentName
    juce::Array<Preset> userPresets;
    juce::String currentName { "Default" };
};
}
