#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "dsp/SRActiveDSP.h"
#include "Parameters.h"
#include "PresetManager.h"

class SRActiveProcessor : public juce::AudioProcessor
{
public:
    SRActiveProcessor();
    ~SRActiveProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void reset() override;
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;   // double precision is not advertised
    bool supportsDoublePrecisionProcessing() const override { return false; }

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "SR-ACTIVE"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.55; }   // the 2 Hz DC blocker needs about 0.55 s to ring out to -60 dB

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int) override;
    const juce::String getProgramName (int) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorParameter* getBypassParameter() const override { return bypassParam; }

    juce::AudioProcessorValueTreeState apvts;
    sractive::PresetManager presets;

    // Meters (audio thread -> UI). The audio thread raises the peaks with a CAS max and sets the flags;
    // the UI reads and clears them with exchange. Peak-hold is done by the UI.
    std::atomic<float> inputPeak { 0.0f }, outputPeak { 0.0f };   // outputPeak = final output (after the ceiling)
    std::atomic<bool>  inputClipped { false }, ceilingEngaged { false };

private:
    void pushParameters() noexcept;
    static constexpr int stateVersion = 1;   // bump when the saved state's meaning changes

    sractive::Engine engine;
    std::atomic<float>* volumeP = nullptr;
    std::atomic<float>* bassP   = nullptr;
    std::atomic<float>* trebleP = nullptr;
    std::atomic<float>* gainP   = nullptr;
    std::atomic<float>* inputP  = nullptr;
    std::atomic<float>* outputP = nullptr;
    std::atomic<float>* bypassP = nullptr;
    juce::AudioProcessorParameter* bypassParam = nullptr;
   #if SR_ACTIVE_DEV
    std::atomic<float> *devProtoP = nullptr, *devDepthP = nullptr, *devQP = nullptr, *devSatP = nullptr, *devCandP = nullptr;
   #endif

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SRActiveProcessor)
};
