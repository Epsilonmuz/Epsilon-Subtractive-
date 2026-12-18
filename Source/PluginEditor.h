#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "SubtractiveZones.h"

namespace ui
{
// EPSILON "precision luxury", light edition — graphite body, machined silver, champagne brand accent.
// Colour is reserved for live sound: heat map + the sound-property colour of each band.
const juce::Colour bg        { 0xff14161c };
const juce::Colour panel     { 0xff1c1f27 };
const juce::Colour panelHi   { 0xff252935 };
const juce::Colour hairline  { 0xff2e3340 };
const juce::Colour text      { 0xffeceae4 };
const juce::Colour textDim   { 0xff8d92a0 };
const juce::Colour champagne { 0xffd8c08c };

inline juce::Font font (float h, bool bold = false) { return juce::Font (juce::FontOptions (h, bold ? juce::Font::bold : juce::Font::plain)); }
inline juce::Colour zoneColour (float hz) { return juce::Colour (subtractive::zoneFor (hz).colour); }
inline juce::String hzText (float v) { return v >= 1000.0f ? juce::String (v / 1000.0f, v >= 10000.0f ? 1 : 2) + " kHz" : juce::String ((int) std::round (v)) + " Hz"; }
}

class SubtractiveLookAndFeel : public juce::LookAndFeel_V4
{
public:
    SubtractiveLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool over, bool down) override;
};

// A rotary knob that knows its accent colour (the band's sound-property colour)
struct Knob : juce::Slider
{
    Knob() : juce::Slider (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox)
    {
        setRotaryParameters (juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
        setVelocityBasedMode (false);
        setMouseDragSensitivity (180);
    }
    juce::Colour accent = ui::champagne;
};

struct PowerButton : juce::ToggleButton
{
    void paintButton (juce::Graphics&, bool over, bool down) override;
    juce::Colour accent = ui::champagne;
};

//==============================================================================
class HeatDisplay : public juce::Component, private juce::Timer, private juce::AudioProcessorValueTreeState::Listener
{
public:
    explicit HeatDisplay (EpsilonSubtractiveProcessor&);
    ~HeatDisplay() override;

    enum class Mode { Full, Light, Off };
    void setMode (Mode);
    Mode getMode() const { return mode; }
    void findHotSpots();
    std::function<void (int)> onBandSelected;
    int selectedBand = -1;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

    // geometry helpers
    float xForHz (float hz) const;
    float hzForX (float x) const;
    float yForDb (float db) const;
    float dbForY (float y) const;

private:
    void timerCallback() override;
    void parameterChanged (const juce::String&, float) override { curveDirty = true; }
    void analyse();
    void pushWaterfallRow();
    void rebuildCurve();
    int bandAt (juce::Point<float>) const;
    int zoneAt (juce::Point<float>) const;
    void sculptZone (int zone, bool select);
    void setParam (const juce::String& id, float value);
    void gesture (int band, bool begin);
    juce::Point<float> nodePos (int b) const;

    EpsilonSubtractiveProcessor& proc;
    Mode mode = Mode::Full;

    // analysis
    static constexpr int kMaxOrder = 12;
    std::unique_ptr<juce::dsp::FFT> fft;
    int fftOrder = kMaxOrder, fftSize = 1 << kMaxOrder;
    std::vector<float> history, fftBuf, window, magsDb;
    int historyPos = 0;
    subtractive::HeatAnalyzer heat;
    float zoneHeat[subtractive::kNumZones] {};
    int   zonePeakCol[subtractive::kNumZones] {};

    juce::Image waterfall;          // drawn at the plot's own size: no rescaling each frame (light on Intel Macs)
    std::vector<float> xToCol;      // plot x -> fractional heat column
    juce::Rectangle<float> plot, strip;
    juce::Path curve, cutFill;
    std::atomic<bool> curveDirty { true };
    subtractive::Params shown;

    float live[subtractive::kNumBands] {};
    int dragBand = -1, hoverBand = -1, hoverZone = -1;
    juce::Point<float> hoverPos { -1, -1 };
    bool hasSignal = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HeatDisplay)
};

//==============================================================================
class BandCard : public juce::Component, private juce::Timer
{
public:
    BandCard (EpsilonSubtractiveProcessor&, int band);
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override { if (onSelect) onSelect (band); }
    std::function<void (int)> onSelect;
    bool selected = false;

private:
    void timerCallback() override;
    EpsilonSubtractiveProcessor& proc;
    int band;
    Knob cut, freq, q, thr;
    PowerButton power;
    juce::TextButton dynBtn { "DYNAMIC" }, listenBtn { "LISTEN" };
    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    using BA = juce::AudioProcessorValueTreeState::ButtonAttachment;
    std::unique_ptr<SA> aCut, aFreq, aQ, aThr;
    std::unique_ptr<BA> aOn, aDyn;
    juce::String lastName;
};

class FilterCard : public juce::Component
{
public:
    FilterCard (EpsilonSubtractiveProcessor&, bool isLowCut);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    EpsilonSubtractiveProcessor& proc;
    bool low;
    Knob freq;
    PowerButton power;
    juce::TextButton slope;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> aFreq;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> aOn;
    juce::RangedAudioParameter* slopeParam = nullptr;
    void updateSlopeText();
};

//==============================================================================
// Help: what every sound property sounds like, what causes it, which instruments live there, how to fix it
class HelpOverlay : public juce::Component
{
public:
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override { setVisible (false); }
};

//==============================================================================
class EpsilonSubtractiveEditor : public juce::AudioProcessorEditor
{
public:
    explicit EpsilonSubtractiveEditor (EpsilonSubtractiveProcessor&);
    ~EpsilonSubtractiveEditor() override;
    void paint (juce::Graphics&) override {}
    void paintContent (juce::Graphics&);
    void resized() override;

    static constexpr int kW = 1120, kH = 780;

private:
    void selectBand (int);
    void cycleMode();

    struct Content : juce::Component { std::function<void (juce::Graphics&)> painter; void paint (juce::Graphics& g) override { if (painter) painter (g); } };

    EpsilonSubtractiveProcessor& proc;
    SubtractiveLookAndFeel lnf;
    Content content;   // laid out at 1120x780, scaled as a whole when the window is resized
    HeatDisplay display;
    juce::OwnedArray<BandCard> bands;
    FilterCard lowCut, highCut;
    juce::TextButton findBtn { "FIND HOT SPOTS" }, modeBtn { "HEAT MAP: FULL" }, resetBtn { "RESET" }, helpBtn { "?" };
    HelpOverlay help;
    Knob output;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> aOut;
    juce::ComponentBoundsConstrainer constrainer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EpsilonSubtractiveEditor)
};
