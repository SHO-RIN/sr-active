#include "PresetManager.h"
#include "Parameters.h"

namespace sractive
{
const std::vector<PresetManager::Preset>& PresetManager::factory()
{
    // VOLUME = loudness compensation vs Default for the final voicing (A, MID -9 dB Q2, round-3 C1),
    // BS.1770 on the synthetic test basses — tools/preset_loudness.py.
    static const std::vector<Preset> p {
        { "Default",       0.0f,   0.0f,   0.0f },
        { "Studio Clean",  -0.5f,   1.5f,   1.0f },
        { "Vintage Warm", 0.0f,   5.0f,  -4.0f },
        { "Classic Slap", -3.5f,   6.0f,   7.0f },
        { "Modern Slap",  -5.0f,   8.0f,  10.0f },
        { "Finger Style",  0.0f,   3.0f,  -1.5f },
        { "Pick Attack",  -2.0f,   1.0f,   6.0f },
        { "Deep Bass",    -1.5f,  10.0f,  -5.0f },
        { "Low Tuning",   -1.5f,   2.5f,   4.0f },
        { "Mix Ready",    -1.5f,   3.0f,   3.5f },
    };
    return p;
}

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& s) : apvts (s) { refreshUserPresets(); }

int PresetManager::getNumFactoryPresets() const { return (int) factory().size(); }
juce::String PresetManager::getFactoryPresetName (int i) const
{
    return juce::isPositiveAndBelow (i, getNumFactoryPresets()) ? factory()[(size_t) i].name : juce::String();
}
int PresetManager::getCurrentFactoryIndex() const
{
    for (size_t i = 0; i < factory().size(); ++i)
        if (factory()[i].name == currentName) return (int) i;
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
    for (auto& p : userPresets) names.add (p.name);
    return names;
}

void PresetManager::loadByIndex (int index)
{
    const int nf = getNumFactoryPresets();
    if (index < nf) loadFactoryPreset (index);
    else if (juce::isPositiveAndBelow (index - nf, userPresets.size())) apply (userPresets.getReference (index - nf));
}

void PresetManager::step (int delta)
{
    const auto names = getAllPresetNames();
    int idx = names.indexOf (currentName);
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
    currentName = p.name;
}

std::optional<PresetManager::Preset> PresetManager::findByName (const juce::String& n) const
{
    for (auto& p : factory()) if (p.name == n) return p;
    for (auto& p : userPresets) if (p.name == n) return p;
    return std::nullopt;
}

bool PresetManager::isModified() const
{
    auto p = findByName (currentName);
    if (! p) return false;
    auto get = [this] (const juce::ParameterID& id) { return apvts.getRawParameterValue (id.getParamID())->load(); };
    return std::abs (get (params::volume) - p->volumeDb) > 0.05f
        || std::abs (get (params::bass) - p->bassDb) > 0.05f
        || std::abs (get (params::treble) - p->trebleDb) > 0.05f;
}

juce::File PresetManager::getUserPresetFolder()
{
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
               .getChildFile ("SR-AUDIO").getChildFile ("SR-ACTIVE").getChildFile ("Presets");
}

void PresetManager::refreshUserPresets()
{
    userPresets.clear();
    auto dir = getUserPresetFolder();
    for (auto& f : dir.findChildFiles (juce::File::findFiles, false, "*.srpreset"))
        if (auto xml = juce::XmlDocument::parse (f))
            if (xml->hasTagName ("SRActivePreset"))
                userPresets.add ({ xml->getStringAttribute ("name", f.getFileNameWithoutExtension()),
                                   (float) juce::jlimit (-100.0, 12.0, xml->getDoubleAttribute ("volume")),
                                   (float) juce::jlimit (-12.0, 12.0, xml->getDoubleAttribute ("bass")),
                                   (float) juce::jlimit (-13.0, 13.0, xml->getDoubleAttribute ("treble")) });
    std::sort (userPresets.begin(), userPresets.end(), [] (auto& a, auto& b) { return a.name.compareNatural (b.name) < 0; });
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
    if (! xml.writeTo (dir.getChildFile (name + ".srpreset"))) return false;
    refreshUserPresets();
    currentName = name;
    return true;
}
}
