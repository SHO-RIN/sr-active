#include "PluginProcessor.h"
#include "PluginEditor.h"

using namespace sractive;

SRActiveProcessor::SRActiveProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "SR_ACTIVE", params::createLayout()),
      presets (apvts)
{
    volumeP = apvts.getRawParameterValue (params::volume.getParamID());
    bassP   = apvts.getRawParameterValue (params::bass.getParamID());
    trebleP = apvts.getRawParameterValue (params::treble.getParamID());
    bypassP = apvts.getRawParameterValue (params::bypass.getParamID());
    bypassParam = apvts.getParameter (params::bypass.getParamID());
   #if SR_ACTIVE_DEV
    devProtoP = apvts.getRawParameterValue (params::devProto.getParamID());
    devDepthP = apvts.getRawParameterValue (params::devMidDepth.getParamID());
    devQP     = apvts.getRawParameterValue (params::devMidQ.getParamID());
    devSatP   = apvts.getRawParameterValue (params::devSat.getParamID());
    devCandP  = apvts.getRawParameterValue (params::devCand.getParamID());
   #endif
}

bool SRActiveProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet(), out = layouts.getMainOutputChannelSet();
    if (in != out) return false;   // mono->mono, stereo->stereo
    return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();
}

void SRActiveProcessor::pushParameters() noexcept
{
    // Release: voicing fixed at build time (C4 = product; CMake SR_ACTIVE_VOICING for listening builds).
    // Its parameter range is already scaled to the effective dB, so the DSP gets value / knobScale.
    Voicing v = buildVoicing();
    double knobDiv = v.knobScale;
   #if SR_ACTIVE_DEV
    v = makeCandidate ((int) std::lround (devCandP->load()), Voicing {});   // round-3: band / knob law / drive
    knobDiv = 1.0;   // DEV: knob shows the nominal value, the candidate scales it
    v.proto      = devProtoP->load() < 0.5f ? Prototype::A_BasicEQ : Prototype::B_Interactive;
    v.midDepthDb = devDepthP->load();
    v.midQ       = devQP->load();
    v.saturation = devSatP->load() > 0.5f;
   #endif
    engine.setVoicing (v);
    engine.setBassDb (bassP->load() / knobDiv);
    engine.setTrebleDb (trebleP->load() / knobDiv);
    engine.setVolumeDb (volumeP->load());
    engine.setBypassed (bypassP->load() > 0.5f);
}

void SRActiveProcessor::prepareToPlay (double sampleRate, int)
{
    pushParameters();          // start from the current values without a ramp
    engine.prepare (sampleRate);
    setLatencySamples (engine.getLatencySamples());   // 0
}

void SRActiveProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numIn = getTotalNumInputChannels(), numOut = getTotalNumOutputChannels();
    for (int ch = numIn; ch < numOut; ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    pushParameters();
    engine.process (buffer.getArrayOfWritePointers(), juce::jmin (numIn, numOut), buffer.getNumSamples());

    const float inPk = engine.getLastInputPeak(), outPk = engine.getLastOutputPeak();
    inputPeak.store (juce::jmax (inputPeak.load (std::memory_order_relaxed), inPk), std::memory_order_relaxed);
    outputPeak.store (juce::jmax (outputPeak.load (std::memory_order_relaxed), outPk), std::memory_order_relaxed);
    if (inPk  >= 1.0f) inputClipped.store (true, std::memory_order_relaxed);
    if (outPk >= 1.0f) outputClipped.store (true, std::memory_order_relaxed);
}

void SRActiveProcessor::processBlock (juce::AudioBuffer<double>& buffer, juce::MidiBuffer& midi)
{
    juce::ignoreUnused (buffer, midi);   // double precision not advertised
    jassertfalse;
}

int SRActiveProcessor::getNumPrograms()                       { return juce::jmax (1, presets.getNumFactoryPresets()); }
int SRActiveProcessor::getCurrentProgram()                    { return juce::jmax (0, presets.getCurrentFactoryIndex()); }
void SRActiveProcessor::setCurrentProgram (int i)             { presets.loadFactoryPreset (i); }
const juce::String SRActiveProcessor::getProgramName (int i)  { return presets.getFactoryPresetName (i); }

void SRActiveProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    state.setProperty ("presetName", presets.getCurrentPresetName(), nullptr);
    state.setProperty ("pluginVersion", SR_ACTIVE_VERSION_STRING, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, dest);
}

void SRActiveProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            apvts.replaceState (tree);
            presets.setCurrentPresetName (tree.getProperty ("presetName", "Default").toString());
        }
}

juce::AudioProcessorEditor* SRActiveProcessor::createEditor() { return new SRActiveEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new SRActiveProcessor(); }
