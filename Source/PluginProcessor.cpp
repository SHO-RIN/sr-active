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
    gainP   = apvts.getRawParameterValue (params::gain.getParamID());
    inputP  = apvts.getRawParameterValue (params::input.getParamID());
    outputP = apvts.getRawParameterValue (params::output.getParamID());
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
    // Release: voicing fixed at build time (S3 = product; CMake SR_ACTIVE_VOICING for listening builds).
    // Its parameter range is already scaled to the effective dB, so the DSP gets value / knobScale.
    Voicing v = buildVoicing();
    double knobDiv = v.knobScale;
   #if SR_ACTIVE_DEV
    v = makeCandidate ((int) std::lround (devCandP->load()), Voicing {});
    knobDiv = 1.0;   // DEV: knob shows the nominal value, the candidate scales it
    v.proto      = devProtoP->load() < 0.5f ? Prototype::A_BasicEQ : Prototype::B_Interactive;
    v.midDepthDb += devDepthP->load() + 9.0;   // DEV slider moves the candidate's mid cut (-9 = as listed)
    v.midQ      *= devQP->load() / 2.0;            // DEV slider scales the candidate Q (2.0 = as listed)
    v.saturation = devSatP->load() > 0.5f;
   #endif
    engine.setVoicing (v);
    engine.setBassDb (bassP->load() / knobDiv);
    engine.setTrebleDb (trebleP->load() / knobDiv);
    engine.setGainDb (gainP->load());
    engine.setVolumeDb (volumeP->load());
    engine.setInputDb (inputP->load());
    engine.setOutputDb (outputP->load());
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
    auto raiseTo = [] (std::atomic<float>& a, float v)
    {
        for (float cur = a.load (std::memory_order_relaxed); v > cur && ! a.compare_exchange_weak (cur, v, std::memory_order_relaxed);) {}
    };
    raiseTo (inputPeak, inPk);
    raiseTo (outputPeak, outPk);
    if (inPk >= 1.0f) inputClipped.store (true, std::memory_order_relaxed);
    if (engine.ceilingEngaged()) ceilingEngaged.store (true, std::memory_order_relaxed);
}

void SRActiveProcessor::reset()
{
    pushParameters();   // land on the current settings
    engine.reset();     // filters, DC blocker and smoothers: no ring-out from before a transport jump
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
    state.setProperty ("stateVersion", stateVersion, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, dest);
}

void SRActiveProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            // Sanitise before use: a damaged or hand-edited session may hold out-of-range or non-finite
            // values. Each value is clamped to its parameter's range (non-finite -> default).
            for (int i = 0; i < tree.getNumChildren(); ++i)
            {
                auto child = tree.getChild (i);
                if (! child.hasProperty ("id") || ! child.hasProperty ("value")) continue;
                if (auto* prm = apvts.getParameter (child.getProperty ("id").toString()))
                {
                    const double v = (double) child.getProperty ("value");
                    const auto& range = prm->getNormalisableRange();
                    const double safe = std::isfinite (v) ? juce::jlimit ((double) range.start, (double) range.end, v)
                                                          : (double) range.convertFrom0to1 (prm->getDefaultValue());
                    if (! (std::abs (safe - v) <= 0.0)) child.setProperty ("value", safe, nullptr);   // also true for NaN
                }
            }
            // Parameters missing from the state (e.g. GAIN in states saved before it existed) start at
            // their default, not at whatever this instance had before.
            for (auto* prm : getParameters())
                if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*> (prm))
                    if (! tree.getChildWithProperty ("id", ranged->getParameterID()).isValid())
                    {
                        juce::ValueTree child ("PARAM");
                        child.setProperty ("id", ranged->getParameterID(), nullptr);
                        child.setProperty ("value", ranged->convertFrom0to1 (ranged->getDefaultValue()), nullptr);
                        tree.appendChild (child, nullptr);
                    }
            if ((int) tree.getProperty ("stateVersion", 0) > stateVersion)
            {
                DBG ("SR-ACTIVE: state saved by a newer version; unknown values are ignored");
            }
            apvts.replaceState (tree);
            presets.setCurrentPresetName (tree.getProperty ("presetName", "Default").toString());
        }
}

juce::AudioProcessorEditor* SRActiveProcessor::createEditor() { return new SRActiveEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new SRActiveProcessor(); }
