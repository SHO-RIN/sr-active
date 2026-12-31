#include "PresetManager.h"
#include "Parameters.h"

namespace sractive
{
const std::vector<PresetManager::Preset>& PresetManager::factory()
{
    // VOLUME matches each preset's loudness to Default (BS.1770 on the test basses, tools/preset_loudness.py).
    static const std::vector<Preset> p {
        { "Default",       0.0f,   0.0f,   0.0f },
        { "Studio Clean",  -1.0f,   1.5f,   1.0f },
        { "Vintage Warm",  0.0f,   5.0f,  -4.0f },
        { "Classic Slap",  -4.5f,   6.0f,   7.0f },
        { "Modern Slap",   -6.5f,   8.0f,  10.0f },
        { "Finger Style",  -0.5f,   3.0f,  -1.5f },
        { "Pick Attack",   -3.0f,   1.0f,   6.0f },
        { "Deep Bass",     -2.0f,  10.0f,  -5.0f },
        { "Low Tuning",    -2.5f,   2.5f,   4.0f },
        { "Mix Ready",     -2.5f,   3.0f,   3.5f },
        // "Cut" set: more upper-mid presence and a little GAIN, to stand out in a band mix.
        { "Cut Default",   -3.5f,   1.0f,   5.0f,  2.0f },
        { "Cut Finger",    -4.5f,   2.0f,   6.0f,  3.0f },
        { "Cut Pick",      -4.5f,  -1.0f,   8.0f,  2.0f },
        { "Cut Slap",      -6.0f,   5.0f,   9.0f,  2.0f },
    };
    return p;
}

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& s) : apvts (s) { refreshUserPresets(); }

int PresetManager::getNumFactoryPresets() const { return (int) factory().size(); }
juce::String PresetManager::getFactoryPresetName (int i) const
{
    return juce::isPositiveAndBelow (i, getNumFactoryPresets()) ? factory()[(size_t) i].name : juce::String();
}
int PresetManager::getNumUserPresets() const { const juce::ScopedLock sl (lock); return userPresets.size(); }
juce::String PresetManager::getCurrentPresetName() const { const juce::ScopedLock sl (lock); return currentName; }
void PresetManager::setCurrentPresetName (const juce::String& n) { const juce::ScopedLock sl (lock); currentName = n; }

int PresetManager::getCurrentFactoryIndex() const
{
    const auto cur = getCurrentPresetName();
    for (size_t i = 0; i < factory().size(); ++i)
        if (factory()[i].name == cur) return (int) i;
    return -1;
}
void PresetManager::loadFactoryPreset (int i)
{
    if (juce::isPositiveAndBelow (i, getNumFactoryPresets())) apply (factory()[(size_t) i]);
}

juce::StringArray PresetManager::getAllPresetNames() const
{
    juce::StringArray names;
    for (auto& p : factory()) names.add (p.name);
    const juce::ScopedLock sl (lock);
    for (auto& p : userPresets) names.add (p.name);
    return names;
}

void PresetManager::loadByIndex (int index)
{
    const int nf = getNumFactoryPresets();
    if (index < nf) { loadFactoryPreset (index); return; }
    std::optional<Preset> p;
    {
        const juce::ScopedLock sl (lock);
        if (juce::isPositiveAndBelow (index - nf, userPresets.size())) p = userPresets.getReference (index - nf);
    }
    if (p) apply (*p);   // parameters are set outside the lock (hosts may call back synchronously)
}

void PresetManager::step (int delta)
{
    const auto names = getAllPresetNames();
    int idx = names.indexOf (getCurrentPresetName());
    idx = idx < 0 ? 0 : (idx + delta + names.size()) % names.size();
    loadByIndex (idx);
}

void PresetManager::apply (const Preset& p)
{
    auto set = [this] (const juce::ParameterID& id, float v)
    {
        if (auto* prm = apvts.getParameter (id.getParamID()))
        {
            prm->beginChangeGesture();
            prm->setValueNotifyingHost (prm->convertTo0to1 (v));
            prm->endChangeGesture();
        }
    };
    set (params::volume, p.volumeDb);
    set (params::bass, p.bassDb);
    set (params::treble, p.trebleDb);
    set (params::gain, p.gainDb);
    setCurrentPresetName (p.name);
}

/** Values outside a parameter's range (hand-edited files, presets from a build with a different
    voicing) are clamped to that parameter's actual range; non-finite values become the default. */
PresetManager::Preset PresetManager::clampToRanges (const juce::String& name, double volume, double bass, double treble, double gain) const
{
    auto clampTo = [this] (const juce::ParameterID& id, double v, double def)
    {
        auto* prm = dynamic_cast<juce::RangedAudioParameter*> (apvts.getParameter (id.getParamID()));
        if (! std::isfinite (v)) v = def;
        if (prm == nullptr) return (float) v;
        const auto& r = prm->getNormalisableRange();
        return (float) juce::jlimit ((double) r.start, (double) r.end, v);
    };
    return { name, clampTo (params::volume, volume, 0.0), clampTo (params::bass, bass, 0.0), clampTo (params::treble, treble, 0.0),
             clampTo (params::gain, gain, 0.0) };
}

std::optional<PresetManager::Preset> PresetManager::findByName (const juce::String& n) const
{
    for (auto& p : factory()) if (p.name == n) return p;
    const juce::ScopedLock sl (lock);
    for (auto& p : userPresets) if (p.name == n) return p;
    return std::nullopt;
}

bool PresetManager::isModified() const
{
    auto p = findByName (getCurrentPresetName());
    if (! p) return false;
    auto get = [this] (const juce::ParameterID& id) { return apvts.getRawParameterValue (id.getParamID())->load(); };
    return std::abs (get (params::volume) - p->volumeDb) > 0.05f
        || std::abs (get (params::bass) - p->bassDb) > 0.05f
        || std::abs (get (params::treble) - p->trebleDb) > 0.05f
        || std::abs (get (params::gain) - p->gainDb) > 0.05f;
}

juce::File PresetManager::getUserPresetFolder()
{
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
               .getChildFile ("SR-AUDIO").getChildFile ("SR-ACTIVE").getChildFile ("Presets");
}

void PresetManager::refreshUserPresets()
{
    juce::Array<Preset> found;
    auto dir = getUserPresetFolder();
    for (auto& f : dir.findChildFiles (juce::File::findFiles, false, "*.srpreset"))
        if (auto xml = juce::XmlDocument::parse (f))
            if (xml->hasTagName ("SRActivePreset"))
                found.add (clampToRanges (xml->getStringAttribute ("name", f.getFileNameWithoutExtension()),
                                          xml->getDoubleAttribute ("volume"), xml->getDoubleAttribute ("bass"),
                                          xml->getDoubleAttribute ("treble"), xml->getDoubleAttribute ("gain", 0.0)));
    std::sort (found.begin(), found.end(), [] (auto& a, auto& b) { return a.name.compareNatural (b.name) < 0; });
    const juce::ScopedLock sl (lock);
    userPresets.swapWith (found);
}

bool PresetManager::saveUserPreset (const juce::String& rawName)
{
    auto name = juce::File::createLegalFileName (rawName.trim());
    if (name.isEmpty()) return false;
    for (auto& p : factory()) if (p.name.equalsIgnoreCase (name)) name << " (User)";
    auto dir = getUserPresetFolder();
    if (! dir.createDirectory()) return false;
    juce::XmlElement xml ("SRActivePreset");
    xml.setAttribute ("name", name);
    xml.setAttribute ("version", SR_ACTIVE_VERSION_STRING);
    auto get = [this] (const juce::ParameterID& id) { return (double) apvts.getRawParameterValue (id.getParamID())->load(); };
    xml.setAttribute ("volume", get (params::volume));
    xml.setAttribute ("bass", get (params::bass));
    xml.setAttribute ("treble", get (params::treble));
    xml.setAttribute ("gain", get (params::gain));
    if (! xml.writeTo (dir.getChildFile (name + ".srpreset"))) return false;
    refreshUserPresets();
    setCurrentPresetName (name);
    return true;
}
}
