// Host-state and preset tests for SR-ACTIVE (JUCE console app, runs in CI). Exit code 0 = all passed.
//  1. getState -> setState round trip restores every public parameter and the preset name
//  2. a damaged state (out of range / NaN / Inf) is clamped to each parameter's range
//  3. a user preset saved and reloaded gives the same values; a hand-edited preset with values beyond
//     the range is clamped to the PARAMETER's range (not a fixed +-12/13)
//  4. prepareToPlay with 0 / NaN sample rate, reset(), and processing stay finite
//  5. host-facing parameter text never repeats the unit ("dB dB")
//  6. GAIN: round trip, a state saved before GAIN existed loads GAIN 0 dB, old preset files load GAIN 0 dB
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include <cmath>
#include <cstdio>

static int failures = 0;
static void check (bool ok, const juce::String& what)
{
    std::printf ("%s  %s\n", ok ? "PASS" : "FAIL", what.toRawUTF8());
    if (! ok) ++failures;
}

static std::unique_ptr<SRActiveProcessor> make()
{
    return std::unique_ptr<SRActiveProcessor> (dynamic_cast<SRActiveProcessor*> (createPluginFilter()));
}
static juce::RangedAudioParameter& param (SRActiveProcessor& p, const juce::ParameterID& id) { return *p.apvts.getParameter (id.getParamID()); }
static float value (SRActiveProcessor& p, const juce::ParameterID& id) { return p.apvts.getRawParameterValue (id.getParamID())->load(); }
static void setValue (SRActiveProcessor& p, const juce::ParameterID& id, float v)
{
    auto& prm = param (p, id);
    prm.setValueNotifyingHost (prm.convertTo0to1 (v));
}
static bool near (float a, float b, float tol = 0.051f) { return std::abs (a - b) <= tol; }

int main()
{
    juce::ScopedJuceInitialiser_GUI init;
    using namespace sractive;
    auto p = make();
    if (p == nullptr) { std::printf ("FAIL  could not create the processor\n"); return 1; }
    const auto bassRange = param (*p, params::bass).getNormalisableRange();
    const auto trebleRange = param (*p, params::treble).getNormalisableRange();
    const auto volRange = param (*p, params::volume).getNormalisableRange();
    std::printf ("ranges: BASS %+.1f..%+.1f  TREBLE %+.1f..%+.1f  VOLUME %.0f..%+.0f dB\n",
                 bassRange.start, bassRange.end, trebleRange.start, trebleRange.end, volRange.start, volRange.end);

    // 1. round trip
    {
        setValue (*p, params::bass, 7.5f); setValue (*p, params::treble, -4.2f); setValue (*p, params::volume, -3.0f);
        setValue (*p, params::bypass, 1.0f);
        p->presets.setCurrentPresetName ("My Sound");
        juce::MemoryBlock mb; p->getStateInformation (mb);
        auto q = make(); q->setStateInformation (mb.getData(), (int) mb.getSize());
        check (near (value (*q, params::bass), 7.5f) && near (value (*q, params::treble), -4.2f) && near (value (*q, params::volume), -3.0f)
               && value (*q, params::bypass) > 0.5f && q->presets.getCurrentPresetName() == "My Sound",
               "state round trip restores BASS/TREBLE/VOLUME/BYPASS and the preset name");
        auto xml = juce::AudioProcessor::getXmlFromBinary (mb.getData(), (int) mb.getSize());
        check (xml != nullptr && xml->getIntAttribute ("stateVersion") == 1 && xml->getStringAttribute ("pluginVersion") == SR_ACTIVE_VERSION_STRING,
               "state records stateVersion=1 and the plug-in version");
    }

    // 2. damaged state
    {
        juce::MemoryBlock mb; p->getStateInformation (mb);
        auto xml = juce::AudioProcessor::getXmlFromBinary (mb.getData(), (int) mb.getSize());
        for (auto* c : xml->getChildIterator())
        {
            const auto id = c->getStringAttribute ("id");
            if (id == "bass")   c->setAttribute ("value", 99.0);
            if (id == "treble") c->setAttribute ("value", "nan");
            if (id == "volume") c->setAttribute ("value", -1.0e9);
        }
        juce::MemoryBlock bad; juce::AudioProcessor::copyXmlToBinary (*xml, bad);
        auto q = make(); q->setStateInformation (bad.getData(), (int) bad.getSize());
        const float b = value (*q, params::bass), t = value (*q, params::treble), v = value (*q, params::volume);
        std::printf ("      damaged state -> BASS %.2f TREBLE %.2f VOLUME %.2f\n", b, t, v);
        check (near (b, bassRange.end) && std::isfinite (t) && near (t, 0.0f) && near (v, volRange.start),
               "damaged state: BASS 99 -> range max, TREBLE NaN -> default 0, VOLUME -1e9 -> range min");
        juce::MemoryBlock junk ("not a state", 11);
        q->setStateInformation (junk.getData(), (int) junk.getSize());
        check (near (value (*q, params::bass), bassRange.end), "garbage state data is ignored");
    }

    // 3. user presets
    {
        const juce::String name = "zz state test " + juce::String (juce::Time::currentTimeMillis());
        setValue (*p, params::bass, bassRange.end); setValue (*p, params::treble, trebleRange.start); setValue (*p, params::volume, -6.5f);
        const bool saved = p->presets.saveUserPreset (name);
        auto file = PresetManager::getUserPresetFolder().getChildFile (name + ".srpreset");
        check (saved && file.existsAsFile(), "user preset saved (" + file.getFullPathName() + ")");
        auto q = make();   // a fresh instance reads the folder again
        const int idx = q->presets.getAllPresetNames().indexOf (name);
        q->presets.loadByIndex (idx);
        check (idx >= 0 && near (value (*q, params::bass), bassRange.end) && near (value (*q, params::treble), trebleRange.start)
               && near (value (*q, params::volume), -6.5f) && q->presets.getCurrentPresetName() == name,
               "user preset reloads at full range (BASS max / TREBLE min / VOLUME -6.5)");

        // hand-edited file beyond the range
        const juce::String name2 = name + " edited";
        auto file2 = PresetManager::getUserPresetFolder().getChildFile (name2 + ".srpreset");
        file2.replaceWithText ("<?xml version=\"1.0\"?>\n<SRActivePreset name=\"" + name2 + "\" volume=\"50\" bass=\"-80\" treble=\"33\"/>\n");
        q->presets.refreshUserPresets();
        q->presets.loadByIndex (q->presets.getAllPresetNames().indexOf (name2));
        const float b = value (*q, params::bass), t = value (*q, params::treble), v = value (*q, params::volume);
        std::printf ("      edited preset -> BASS %.2f TREBLE %.2f VOLUME %.2f\n", b, t, v);
        check (near (b, bassRange.start) && near (t, trebleRange.end) && near (v, volRange.end),
               "out-of-range preset file is clamped to the parameter ranges");
        file.deleteFile(); file2.deleteFile();
    }

    // 4. host robustness
    {
        for (double fs : { 0.0, std::nan (""), -44100.0, 44100.0, 192000.0 })
        {
            auto q = make();
            q->setPlayConfigDetails (2, 2, fs, 512);
            q->prepareToPlay (fs, 512);
            juce::AudioBuffer<float> buf (2, 512); juce::MidiBuffer midi;
            bool finite = true;
            for (int k = 0; k < 20; ++k)
            {
                for (int c = 0; c < 2; ++c) for (int i = 0; i < 512; ++i) buf.setSample (c, i, 0.5f * std::sin (0.05f * (float) (i + k * 512)));
                if (k == 10) q->reset();
                q->processBlock (buf, midi);
                for (int c = 0; c < 2; ++c) for (int i = 0; i < 512; ++i) finite = finite && std::isfinite (buf.getSample (c, i));
            }
            check (finite, "prepareToPlay (" + juce::String (fs) + " Hz) + reset(): output finite");
        }
        check (std::abs (p->getTailLengthSeconds() - 0.55) < 1e-9, "tail length 0.55 s");
    }

    // 5. parameter text
    {
        bool ok = true;
        for (auto* prm : p->getParameters())
        {
            const auto text = prm->getText (0.8f, 64), label = prm->getLabel();
            const auto shown = (text + " " + label).trim();
            if (shown.contains ("dB dB")) ok = false;
            std::printf ("      %-14s \"%s\"\n", prm->getName (32).toRawUTF8(), shown.toRawUTF8());
        }
        check (ok, "no parameter is shown with a doubled unit");
    }

    // 6. GAIN
    {
        setValue (*p, params::gain, 7.3f);
        juce::MemoryBlock mb; p->getStateInformation (mb);
        auto q = make(); q->setStateInformation (mb.getData(), (int) mb.getSize());
        check (near (value (*q, params::gain), 7.3f), "GAIN round trip (+7.3 dB)");

        auto xml = juce::AudioProcessor::getXmlFromBinary (mb.getData(), (int) mb.getSize());
        for (auto* c : xml->getChildIterator())
            if (c->getStringAttribute ("id") == "gain") { xml->removeChildElement (c, true); break; }
        xml->removeAttribute ("stateVersion");
        juce::MemoryBlock old; juce::AudioProcessor::copyXmlToBinary (*xml, old);
        auto r = make(); setValue (*r, params::gain, -5.0f);   // instance had another GAIN before the load
        r->setStateInformation (old.getData(), (int) old.getSize());
        check (near (value (*r, params::gain), 0.0f, 0.001f) && near (value (*r, params::bass), value (*p, params::bass)),
               "state without GAIN (saved before it existed) loads GAIN 0 dB, other values kept");

        const juce::String name = "zz gain test " + juce::String (juce::Time::currentTimeMillis());
        auto f = PresetManager::getUserPresetFolder().getChildFile (name + ".srpreset");
        f.getParentDirectory().createDirectory();
        f.replaceWithText ("<?xml version=\"1.0\"?>\n<SRActivePreset name=\"" + name + "\" volume=\"-1\" bass=\"2\" treble=\"3\"/>\n");
        setValue (*r, params::gain, 9.0f);
        r->presets.refreshUserPresets();
        r->presets.loadByIndex (r->presets.getAllPresetNames().indexOf (name));
        check (near (value (*r, params::gain), 0.0f, 0.001f) && near (value (*r, params::bass), 2.0f), "old preset file without GAIN loads GAIN 0 dB");
        f.deleteFile();

        setValue (*r, params::gain, 4.5f);
        const bool saved = r->presets.saveUserPreset (name);
        setValue (*r, params::gain, 0.0f);
        r->presets.refreshUserPresets();
        r->presets.loadByIndex (r->presets.getAllPresetNames().indexOf (name));
        check (saved && near (value (*r, params::gain), 4.5f), "user preset stores GAIN (+4.5 dB)");
        PresetManager::getUserPresetFolder().getChildFile (name + ".srpreset").deleteFile();

        r->presets.loadFactoryPreset (0);
        check (near (value (*r, params::gain), 0.0f, 0.001f), "factory presets set GAIN 0 dB");
    }

    // 7. INPUT / OUTPUT: saved with the session, untouched by presets
    {
        auto t = make();
        setValue (*t, params::input, 6.5f); setValue (*t, params::output, -9.0f);
        juce::MemoryBlock mb; t->getStateInformation (mb);
        auto q = make(); q->setStateInformation (mb.getData(), (int) mb.getSize());
        check (near (value (*q, params::input), 6.5f) && near (value (*q, params::output), -9.0f), "INPUT / OUTPUT round trip");
        q->presets.loadFactoryPreset (3);
        check (near (value (*q, params::input), 6.5f) && near (value (*q, params::output), -9.0f) && ! q->presets.isModified(),
               "loading a preset keeps INPUT / OUTPUT and the preset reads unmodified");
        const auto inR = param (*q, params::input).getNormalisableRange(), outR = param (*q, params::output).getNormalisableRange();
        check (inR.start == -24.0f && inR.end == 24.0f && outR.start == -24.0f && outR.end == 24.0f, "INPUT / OUTPUT range -24 ... +24 dB");
    }

    std::printf ("state_tests: %s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
    return failures ? 1 : 0;
}
