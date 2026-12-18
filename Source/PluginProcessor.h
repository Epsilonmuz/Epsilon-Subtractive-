#pragma once
#include <JuceHeader.h>
#include "SubtractiveEngine.h"

class EpsilonSubtractiveProcessor : public juce::AudioProcessor
{
public:
    EpsilonSubtractiveProcessor();
    ~EpsilonSubtractiveProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    subtractive::Params readParams() const;

    // Analyser feed: audio thread writes, editor (message thread) reads. Lock-free.
    static constexpr int kFifoSize = 1 << 15;
    juce::AbstractFifo fifo { kFifoSize };
    std::vector<float> fifoData = std::vector<float> (kFifoSize, 0.0f);
    std::atomic<bool> analyserWanted { true };
    std::atomic<double> currentRate { 48000.0 };

    juce::AudioProcessorValueTreeState apvts;

    static juce::String bandId (int b, const char* what) { return "b" + juce::String (b + 1) + what; }
    void liveCuts (float* out) const { for (int b = 0; b < subtractive::kNumBands; ++b) out[b] = engine.liveCutDb[b].load (std::memory_order_relaxed); }

private:
    subtractive::Engine engine;
    struct BandPtrs { std::atomic<float>* on; std::atomic<float>* freq; std::atomic<float>* cut; std::atomic<float>* q; std::atomic<float>* dyn; std::atomic<float>* thr; } bp[subtractive::kNumBands];
    std::atomic<float>* listen;
    std::atomic<float>* lcOn; std::atomic<float>* lcHz; std::atomic<float>* lcSlope;
    std::atomic<float>* hcOn; std::atomic<float>* hcHz; std::atomic<float>* hcSlope;
    std::atomic<float>* outDb;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EpsilonSubtractiveProcessor)
};
