#include "PluginProcessor.h"
#include "PluginEditor.h"

using namespace subtractive;

EpsilonSubtractiveProcessor::EpsilonSubtractiveProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "EpsilonSubtractive", createLayout())
{
    for (int b = 0; b < kNumBands; ++b)
        bp[b] = { apvts.getRawParameterValue (bandId (b, "on")),  apvts.getRawParameterValue (bandId (b, "freq")),
                  apvts.getRawParameterValue (bandId (b, "cut")), apvts.getRawParameterValue (bandId (b, "q")),
                  apvts.getRawParameterValue (bandId (b, "dyn")), apvts.getRawParameterValue (bandId (b, "thr")) };
    listen = apvts.getRawParameterValue ("listen");
    lcOn = apvts.getRawParameterValue ("lcOn"); lcHz = apvts.getRawParameterValue ("lcHz"); lcSlope = apvts.getRawParameterValue ("lcSlope");
    hcOn = apvts.getRawParameterValue ("hcOn"); hcHz = apvts.getRawParameterValue ("hcHz"); hcSlope = apvts.getRawParameterValue ("hcSlope");
    outDb = apvts.getRawParameterValue ("out");
}

juce::AudioProcessorValueTreeState::ParameterLayout EpsilonSubtractiveProcessor::createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout l;
    auto freqRange = [] (float lo, float hi) {
        NormalisableRange<float> r (lo, hi, [] (float a, float b, float v) { return a * std::pow (b / a, v); },
                                             [] (float a, float b, float f) { return std::log (f / a) / std::log (b / a); });
        return r;
    };
    auto hzText = [] (float v, int) { return v >= 1000.0f ? String (v / 1000.0f, 2) + " kHz" : String ((int) std::round (v)) + " Hz"; };
    const StringArray slopes { "12 dB/oct", "24 dB/oct", "48 dB/oct" };

    for (int b = 0; b < kNumBands; ++b)
    {
        const String n = "Band " + String (b + 1) + " ";
        l.add (std::make_unique<AudioParameterBool>  (ParameterID { bandId (b, "on"), 1 }, n + "On", true));
        l.add (std::make_unique<AudioParameterFloat> (ParameterID { bandId (b, "freq"), 1 }, n + "Freq", freqRange (20.0f, 20000.0f), kDefaultBandHz[b],
                                                      AudioParameterFloatAttributes().withStringFromValueFunction (hzText)));
        l.add (std::make_unique<AudioParameterFloat> (ParameterID { bandId (b, "cut"), 1 }, n + "Cut", NormalisableRange<float> (kMaxCutDb, 0.0f, 0.01f, 0.6f), 0.0f,
                                                      AudioParameterFloatAttributes().withLabel ("dB")));
        l.add (std::make_unique<AudioParameterFloat> (ParameterID { bandId (b, "q"), 1 }, n + "Q", NormalisableRange<float> (0.3f, 12.0f, 0.01f, 0.4f), kDefaultBandQ[b]));
        l.add (std::make_unique<AudioParameterBool>  (ParameterID { bandId (b, "dyn"), 2 }, n + "Dynamic", false));
        l.add (std::make_unique<AudioParameterFloat> (ParameterID { bandId (b, "thr"), 2 }, n + "Threshold", NormalisableRange<float> (-60.0f, 0.0f, 0.1f), -30.0f,
                                                      AudioParameterFloatAttributes().withLabel ("dB")));
    }
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "listen", 2 }, "Listen (isolate band)",
                                                   StringArray { "Off", "Band 1", "Band 2", "Band 3", "Band 4", "Band 5", "Band 6" }, 0));
    l.add (std::make_unique<AudioParameterBool>   (ParameterID { "lcOn", 1 }, "Low Cut On", false));
    l.add (std::make_unique<AudioParameterFloat>  (ParameterID { "lcHz", 1 }, "Low Cut Freq", freqRange (20.0f, 500.0f), 30.0f,
                                                   AudioParameterFloatAttributes().withStringFromValueFunction (hzText)));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "lcSlope", 1 }, "Low Cut Slope", slopes, 1));
    l.add (std::make_unique<AudioParameterBool>   (ParameterID { "hcOn", 1 }, "High Cut On", false));
    l.add (std::make_unique<AudioParameterFloat>  (ParameterID { "hcHz", 1 }, "High Cut Freq", freqRange (2000.0f, 20000.0f), 18000.0f,
                                                   AudioParameterFloatAttributes().withStringFromValueFunction (hzText)));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "hcSlope", 1 }, "High Cut Slope", slopes, 1));
    l.add (std::make_unique<AudioParameterFloat>  (ParameterID { "out", 1 }, "Output", NormalisableRange<float> (-12.0f, 12.0f, 0.01f), 0.0f,
                                                   AudioParameterFloatAttributes().withLabel ("dB")));
    return l;
}

Params EpsilonSubtractiveProcessor::readParams() const
{
    Params p;
    for (int b = 0; b < kNumBands; ++b)
        p.band[b] = { bp[b].on->load() > 0.5f, bp[b].freq->load(), bp[b].cut->load(), bp[b].q->load(),
                      bp[b].dyn->load() > 0.5f, bp[b].thr->load() };
    p.listenBand = (int) listen->load() - 1;
    p.lowCutOn  = lcOn->load() > 0.5f; p.lowCutHz  = lcHz->load(); p.lowCutSlope  = (int) lcSlope->load();
    p.highCutOn = hcOn->load() > 0.5f; p.highCutHz = hcHz->load(); p.highCutSlope = (int) hcSlope->load();
    p.outputDb = outDb->load();
    return p;
}

bool EpsilonSubtractiveProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo()) return false;
    return out == layouts.getMainInputChannelSet();
}

void EpsilonSubtractiveProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentRate = sampleRate;
    engine.setParams (readParams());
    engine.prepare (sampleRate, samplesPerBlock);
    fifo.reset();
}

void EpsilonSubtractiveProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int nIn = getTotalNumInputChannels(), nOut = getTotalNumOutputChannels(), n = buffer.getNumSamples();
    for (int c = nIn; c < nOut; ++c) buffer.clear (c, 0, n);

    engine.setParams (readParams());
    engine.process (buffer.getArrayOfWritePointers(), std::min (nOut, 2), n);

    // Post-EQ mono feed for the heat map (what you hear is what you see)
    if (analyserWanted.load (std::memory_order_relaxed) && fifo.getFreeSpace() >= n)
    {
        const auto scope = fifo.write (n);
        const int ch = std::min (nOut, 2);
        auto put = [&] (int start, int size, int offset) {
            for (int i = 0; i < size; ++i)
            {
                float s = 0.0f;
                for (int c = 0; c < ch; ++c) s += buffer.getSample (c, offset + i);
                fifoData[(size_t) (start + i)] = s / (float) juce::jmax (1, ch);
            }
        };
        put (scope.startIndex1, scope.blockSize1, 0);
        put (scope.startIndex2, scope.blockSize2, scope.blockSize1);
    }
}

juce::AudioProcessorEditor* EpsilonSubtractiveProcessor::createEditor() { return new EpsilonSubtractiveEditor (*this); }

void EpsilonSubtractiveProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml()) copyXmlToBinary (*xml, dest);
}

void EpsilonSubtractiveProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new EpsilonSubtractiveProcessor(); }
