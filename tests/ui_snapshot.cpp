// Renders the plugin editor offscreen to PNG (for design review / regression).
// usage: ui_snapshot out.png [scale] [bass treble volume] [bypass]
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    std::unique_ptr<juce::AudioProcessor> p (createPluginFilter());
    auto set = [&] (const char* id, float v) { if (auto* prm = dynamic_cast<juce::RangedAudioParameter*> ([&]{ for (auto* x : p->getParameters()) if (auto* r = dynamic_cast<juce::RangedAudioParameter*> (x)) if (r->getParameterID() == id) return x; return (juce::AudioProcessorParameter*) nullptr; }())) prm->setValueNotifyingHost (prm->convertTo0to1 (v)); };
    if (argc >= 6) { set ("bass", (float) atof (argv[3])); set ("treble", (float) atof (argv[4])); set ("volume", (float) atof (argv[5])); }
    if (argc >= 7) set ("bypass", 1.0f);
    std::unique_ptr<juce::AudioProcessorEditor> ed (p->createEditorIfNeeded());
    ed->setSize (600, 656);
    const float scale = argc >= 3 ? (float) atof (argv[2]) : 2.0f;
    ed->setVisible (true);
    auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, scale);
    juce::File out (juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]));
    out.deleteFile();
    juce::FileOutputStream os (out);
    juce::PNGImageFormat().writeImageToStream (img, os);
    return 0;
}
