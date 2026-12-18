#include "PluginEditor.h"

using namespace subtractive;

//==============================================================================
// Look and feel — machined knobs with a sound-property colour arc
SubtractiveLookAndFeel::SubtractiveLookAndFeel()
{
    setColour (juce::TextButton::buttonColourId, ui::panelHi);
    setColour (juce::TextButton::textColourOffId, ui::text);
    setColour (juce::TextButton::textColourOnId, ui::bg);
}

void SubtractiveLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float start, float end, juce::Slider& s)
{
    auto accent = ui::champagne;
    if (auto* k = dynamic_cast<Knob*> (&s)) accent = k->accent;
    const auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (2.0f);
    const float r = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const auto c = bounds.getCentre();
    const float angle = start + pos * (end - start);
    const float trackW = juce::jmax (2.0f, r * 0.11f);
    const bool enabled = s.isEnabled();

    // track + value arc
    juce::Path track; track.addCentredArc (c.x, c.y, r - trackW, r - trackW, 0, start, end, true);
    g.setColour (ui::hairline);
    g.strokePath (track, juce::PathStrokeType (trackW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    // Subtractive knobs fill from the top (0 dB) downward: arc goes from the end back toward the pointer
    const bool fromEnd = s.getProperties().getWithDefault ("fromEnd", false);
    juce::Path arc; arc.addCentredArc (c.x, c.y, r - trackW, r - trackW, 0, fromEnd ? angle : start, fromEnd ? end : angle, true);
    g.setColour (enabled ? accent : accent.withSaturation (0.0f).withAlpha (0.5f));
    g.strokePath (arc, juce::PathStrokeType (trackW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // machined cap
    const float capR = r - trackW * 2.4f;
    juce::ColourGradient body (juce::Colour (0xff3a3f4c), c.x, c.y - capR, juce::Colour (0xff15171d), c.x, c.y + capR, false);
    g.setGradientFill (body); g.fillEllipse (c.x - capR, c.y - capR, capR * 2, capR * 2);
    // fine knurled edge
    {
        juce::Path knurl;
        for (int i = 0; i < 40; ++i)
        {
            const float a = juce::MathConstants<float>::twoPi * (float) i / 40.0f;
            knurl.startNewSubPath (c.x + std::sin (a) * capR * 0.86f, c.y - std::cos (a) * capR * 0.86f);
            knurl.lineTo (c.x + std::sin (a) * capR, c.y - std::cos (a) * capR);
        }
        g.setColour (juce::Colours::white.withAlpha (0.06f));
        g.strokePath (knurl, juce::PathStrokeType (1.0f));
    }
    const float faceR = capR * 0.78f;
    juce::ColourGradient face (juce::Colour (0xff4a505e), c.x - faceR * 0.4f, c.y - faceR * 0.6f, juce::Colour (0xff1f222b), c.x + faceR * 0.5f, c.y + faceR, true);
    g.setGradientFill (face); g.fillEllipse (c.x - faceR, c.y - faceR, faceR * 2, faceR * 2);
    g.setColour (juce::Colours::white.withAlpha (0.12f)); g.drawEllipse (c.x - faceR, c.y - faceR, faceR * 2, faceR * 2, 0.8f);

    // pointer
    juce::Path p; p.addRoundedRectangle (-trackW * 0.45f, -faceR * 0.95f, trackW * 0.9f, faceR * 0.55f, trackW * 0.45f);
    g.setColour (enabled ? ui::text : ui::textDim);
    g.fillPath (p, juce::AffineTransform::rotation (angle).translated (c.x, c.y));
}

void SubtractiveLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool over, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (0.5f);
    const bool on = b.getToggleState();
    const auto onCol = b.getProperties().contains ("accent") ? juce::Colour ((juce::uint32) (juce::int64) b.getProperties()["accent"]) : ui::champagne;
    g.setColour (on ? onCol : (down ? ui::hairline : over ? ui::panelHi.brighter (0.15f) : ui::panelHi));
    g.fillRoundedRectangle (r, r.getHeight() * 0.5f);
    g.setColour (on ? onCol.brighter (0.3f) : ui::hairline.brighter (0.25f));
    g.drawRoundedRectangle (r, r.getHeight() * 0.5f, 1.0f);
}

void SubtractiveLookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& b, bool, bool)
{
    g.setFont (ui::font (juce::jmin (13.0f, b.getHeight() * 0.46f), true).withExtraKerningFactor (0.06f));
    g.setColour (b.getToggleState() ? ui::bg : ui::text);
    g.drawText (b.getButtonText(), b.getLocalBounds(), juce::Justification::centred);
}

void PowerButton::paintButton (juce::Graphics& g, bool over, bool)
{
    auto r = getLocalBounds().toFloat().reduced (2.0f);
    const float d = juce::jmin (r.getWidth(), r.getHeight());
    r = r.withSizeKeepingCentre (d, d);
    const bool on = getToggleState();
    g.setColour (on ? accent.withAlpha (0.22f) : ui::panelHi);
    g.fillEllipse (r);
    g.setColour (on ? accent : (over ? ui::text : ui::textDim));
    juce::Path p; const auto c = r.getCentre(); const float rr = d * 0.27f;
    p.addCentredArc (c.x, c.y, rr, rr, 0, 0.75f, juce::MathConstants<float>::twoPi - 0.75f, true);
    g.strokePath (p, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.drawLine (c.x, c.y - rr * 1.25f, c.x, c.y - rr * 0.2f, 1.6f);
}

//==============================================================================
// Heat display
HeatDisplay::HeatDisplay (EpsilonSubtractiveProcessor& p) : proc (p)
{
    history.assign ((size_t) (1 << kMaxOrder), 0.0f);
    fftBuf.assign ((size_t) (2 << kMaxOrder), 0.0f);
    magsDb.assign ((size_t) (1 << kMaxOrder), -120.0f);
    setMode (Mode::Full);
    for (auto* param : proc.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (param))
            proc.apvts.addParameterListener (rp->getParameterID(), this);
    setMouseCursor (juce::MouseCursor::CrosshairCursor);
    startTimerHz (30);
}

HeatDisplay::~HeatDisplay()
{
    for (auto* param : proc.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (param))
            proc.apvts.removeParameterListener (rp->getParameterID(), this);
}

void HeatDisplay::setMode (Mode m)
{
    mode = m;
    fftOrder = (m == Mode::Light) ? 11 : 12;
    fftSize = 1 << fftOrder;
    fft = std::make_unique<juce::dsp::FFT> (fftOrder);
    window.resize ((size_t) fftSize);
    juce::dsp::WindowingFunction<float>::fillWindowingTables (window.data(), (size_t) fftSize, juce::dsp::WindowingFunction<float>::hann, false);
    proc.analyserWanted = (m != Mode::Off);
    if (m == Mode::Off) { std::fill (std::begin (heat.heat), std::end (heat.heat), 0.0f); if (waterfall.isValid()) waterfall.clear (waterfall.getBounds(), juce::Colour (0xff0c0e16)); }
    startTimerHz (m == Mode::Light ? 15 : 30);
    repaint();
}

void HeatDisplay::resized()
{
    auto r = getLocalBounds().toFloat();
    strip = r.removeFromBottom (40.0f);
    r.removeFromBottom (6.0f);
    plot = r;
    const int w = juce::jmax (1, (int) plot.getWidth()), h = juce::jmax (1, (int) plot.getHeight());
    if (! waterfall.isValid() || waterfall.getWidth() != w || waterfall.getHeight() != h)
    {
        waterfall = juce::Image (juce::Image::RGB, w, h, true);
        waterfall.clear (waterfall.getBounds(), juce::Colour (0xff0c0e16));
    }
    xToCol.resize ((size_t) w);
    for (int x = 0; x < w; ++x)
        xToCol[(size_t) x] = juce::jlimit (0.0f, (float) HeatAnalyzer::kCols - 1.001f,
                                           hzToNorm (normToHz ((x + 0.5f) / (float) w)) * HeatAnalyzer::kCols - 0.5f);
    curveDirty = true;
}

float HeatDisplay::xForHz (float hz) const { return plot.getX() + hzToNorm (hz) * plot.getWidth(); }
float HeatDisplay::hzForX (float x) const  { return juce::jlimit (kMinHz, kMaxHz, normToHz ((x - plot.getX()) / plot.getWidth())); }
// dB scale: 0 at 16% from top, -27 at bottom (subtractive: the space below 0 dB is where the action is)
float HeatDisplay::yForDb (float db) const { return plot.getY() + plot.getHeight() * (0.16f + 0.84f * (-db / 27.0f)); }
float HeatDisplay::dbForY (float y) const  { return -27.0f * (((y - plot.getY()) / plot.getHeight()) - 0.16f) / 0.84f; }

juce::Point<float> HeatDisplay::nodePos (int b) const
{
    return { xForHz (shown.band[b].freq), yForDb (shown.band[b].cutDb) };
}

void HeatDisplay::timerCallback()
{
    if (mode != Mode::Off) analyse();
    float now[kNumBands]; proc.liveCuts (now);
    bool moved = false;
    for (int b = 0; b < kNumBands; ++b) if (std::abs (now[b] - live[b]) > 0.05f) { live[b] = now[b]; moved = true; }
    if (curveDirty.exchange (false) || moved) rebuildCurve();
    repaint();
}

void HeatDisplay::analyse()
{
    auto& fifo = proc.fifo;
    const int ready = fifo.getNumReady();
    if (ready > 0)
    {
        const auto scope = fifo.read (ready);
        auto take = [&] (int start, int size) {
            for (int i = 0; i < size; ++i)
            {
                history[(size_t) historyPos] = proc.fifoData[(size_t) (start + i)];
                historyPos = (historyPos + 1) & ((1 << kMaxOrder) - 1);
            }
        };
        take (scope.startIndex1, scope.blockSize1);
        take (scope.startIndex2, scope.blockSize2);
    }

    const int mask = (1 << kMaxOrder) - 1;
    float peak = 0.0f;
    for (int i = 0; i < fftSize; ++i)
    {
        const float s = history[(size_t) ((historyPos - fftSize + i) & mask)];
        peak = juce::jmax (peak, std::abs (s));
        fftBuf[(size_t) i] = s * window[(size_t) i];
    }
    std::fill (fftBuf.begin() + fftSize, fftBuf.end(), 0.0f);
    hasSignal = peak > 1.0e-4f;
    fft->performFrequencyOnlyForwardTransform (fftBuf.data(), true);
    const float norm = 4.0f / (float) fftSize; // Hann coherent gain 0.5 => 2 * 2/N
    for (int k = 0; k < fftSize / 2; ++k)
        magsDb[(size_t) k] = juce::Decibels::gainToDecibels (fftBuf[(size_t) k] * norm, -120.0f);

    heat.update (magsDb.data(), fftSize / 2, proc.currentRate.load(), fftSize);

    for (int z = 0; z < kNumZones; ++z)
    {
        float best = 0.0f; int bestCol = -1;
        for (int c = 0; c < HeatAnalyzer::kCols; ++c)
        {
            const float hz = HeatAnalyzer::colHz (c);
            if (hz >= kZones[z].lo && hz < kZones[z].hi && heat.heat[c] > best) { best = heat.heat[c]; bestCol = c; }
        }
        zoneHeat[z] += 0.25f * (best - zoneHeat[z]);
        zonePeakCol[z] = bestCol;
    }
    if (mode == Mode::Full) pushWaterfallRow();
}

void HeatDisplay::pushWaterfallRow()
{
    if (! waterfall.isValid()) return;
    const int w = waterfall.getWidth(), h = waterfall.getHeight(), step = 3;
    float v[HeatAnalyzer::kCols];
    for (int c = 0; c < HeatAnalyzer::kCols; ++c)
    {
        // broad content stays deep and calm; only resonances that stick out burn hot
        const float level = juce::jlimit (0.0f, 1.0f, (heat.levelDb[c] + 90.0f) / 80.0f);
        v[c] = juce::jlimit (0.0f, 1.0f, level * level * 0.42f + heat.heat[c] * 0.72f);
    }
    waterfall.moveImageSection (0, step, 0, 0, w, h - step);
    juce::Image::BitmapData bd (waterfall, 0, 0, w, step, juce::Image::BitmapData::writeOnly);
    for (int x = 0; x < w; ++x)
    {
        const float fc = xToCol[(size_t) x];
        const int c0 = (int) fc; const float t = fc - (float) c0;
        const auto col = juce::Colour (heatColour (v[c0] + t * (v[c0 + 1] - v[c0])));
        for (int y = 0; y < step; ++y) bd.setPixelColour (x, y, col);
    }
}

void HeatDisplay::rebuildCurve()
{
    shown = proc.readParams();
    const double sr = proc.currentRate.load();
    curve.clear(); cutFill.clear();
    const int n = juce::jmax (64, (int) plot.getWidth() / 3);
    const float y0 = yForDb (0.0f);
    cutFill.startNewSubPath (plot.getX(), y0);
    for (int i = 0; i <= n; ++i)
    {
        const float x = plot.getX() + plot.getWidth() * (float) i / (float) n;
        // the curve shows what is happening right now (dynamic bands move with the music)
        const float db = (float) Engine::responseDbLive (shown, live, sr, hzForX (x)) - shown.outputDb;
        const float y = juce::jlimit (plot.getY(), plot.getBottom() + 40.0f, yForDb (juce::jmax (-40.0f, db)));
        if (i == 0) curve.startNewSubPath (x, y); else curve.lineTo (x, y);
        cutFill.lineTo (x, y);
    }
    cutFill.lineTo (plot.getRight(), y0);
    cutFill.closeSubPath();
}

void HeatDisplay::paint (juce::Graphics& g)
{
    // --- plot background + waterfall heat map
    juce::Path frame; frame.addRoundedRectangle (plot, 14.0f);
    g.saveState();
    g.reduceClipRegion (frame);
    g.setColour (juce::Colour (0xff0c0e16)); g.fillRect (plot);
    if (mode == Mode::Full)
    {
        g.setOpacity (0.85f);
        g.drawImageAt (waterfall, (int) plot.getX(), (int) plot.getY());
        g.setOpacity (1.0f);
    }
    // zone tint bands (very subtle) + separators
    for (int z = 0; z < kNumZones; ++z)
    {
        const float x0 = xForHz (juce::jmax (kMinHz, kZones[z].lo)), x1 = xForHz (juce::jmin (kMaxHz, kZones[z].hi));
        g.setColour (juce::Colour (kZones[z].colour).withAlpha (hoverZone == z ? 0.10f : 0.03f));
        g.fillRect (x0, plot.getY(), x1 - x0, plot.getHeight());
        g.setColour (juce::Colours::white.withAlpha (0.05f));
        g.drawVerticalLine ((int) x0, plot.getY(), plot.getBottom());
    }
    // dB grid
    g.setFont (ui::font (10.5f));
    for (int db = 0; db >= -24; db -= 6)
    {
        const float y = yForDb ((float) db);
        g.setColour (juce::Colours::white.withAlpha (db == 0 ? 0.22f : 0.07f));
        g.drawHorizontalLine ((int) y, plot.getX(), plot.getRight());
        g.setColour (ui::textDim);
        g.drawText (juce::String (db) + " dB", (int) plot.getRight() - 52, (int) y - 13, 46, 12, juce::Justification::centredRight);
    }
    for (float f : { 50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f })
    {
        g.setColour (ui::textDim.withAlpha (0.8f));
        g.drawText (f >= 1000 ? juce::String ((int) (f / 1000)) + "k" : juce::String ((int) f), (int) xForHz (f) - 20, (int) plot.getBottom() - 18, 40, 14, juce::Justification::centred);
    }

    // live heat curve along the floor (Light mode and on top of the waterfall)
    if (mode != Mode::Off && hasSignal)
    {
        juce::Path glow; glow.startNewSubPath (plot.getX(), plot.getBottom());
        for (int c = 0; c < HeatAnalyzer::kCols; ++c)
        {
            const float x = xForHz (HeatAnalyzer::colHz (c));
            const float lvl = juce::jlimit (0.0f, 1.0f, (heat.levelDb[c] + 84.0f) / 66.0f);
            glow.lineTo (x, plot.getBottom() - lvl * plot.getHeight() * 0.62f);
        }
        glow.lineTo (plot.getRight(), plot.getBottom()); glow.closeSubPath();
        g.setColour (juce::Colours::white.withAlpha (mode == Mode::Full ? 0.05f : 0.10f));
        g.fillPath (glow);
        // hot spot markers
        for (int c = 1; c < HeatAnalyzer::kCols - 1; ++c)
        {
            const float h = heat.heat[c];
            if (h > 0.3f && h >= heat.heat[c - 1] && h >= heat.heat[c + 1])
            {
                const float x = xForHz (HeatAnalyzer::colHz (c));
                const float lvl = juce::jlimit (0.0f, 1.0f, (heat.levelDb[c] + 84.0f) / 66.0f);
                const float y = plot.getBottom() - lvl * plot.getHeight() * 0.62f;
                const auto col = juce::Colour (heatColour (0.55f + h * 0.45f));
                g.setColour (col.withAlpha (0.25f * h)); g.fillEllipse (x - 14, y - 14, 28, 28);
                g.setColour (col); g.fillEllipse (x - 3.5f, y - 3.5f, 7, 7);
            }
        }
    }

    // --- EQ curve: the "carved" area is tinted in the colours of what you are removing
    {
        juce::ColourGradient carve;
        carve.point1 = { plot.getX(), 0 }; carve.point2 = { plot.getRight(), 0 }; carve.isRadial = false;
        for (int z = 0; z < kNumZones; ++z)
        {
            const float mid = std::sqrt (kZones[z].lo * juce::jmin (kZones[z].hi, kMaxHz));
            carve.addColour (juce::jlimit (0.0, 1.0, (double) hzToNorm (mid)), juce::Colour (kZones[z].colour).withAlpha (0.38f));
        }
        g.setGradientFill (carve); g.fillPath (cutFill);
        g.setColour (juce::Colours::black.withAlpha (0.45f));
        g.strokePath (curve, juce::PathStrokeType (5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (ui::text);
        g.strokePath (curve, juce::PathStrokeType (2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // --- band nodes with their live sound-property names
    for (int b = 0; b < kNumBands; ++b)
    {
        const auto pos = nodePos (b);
        const auto& z = zoneFor (shown.band[b].freq);
        const auto col = juce::Colour (z.colour);
        const bool on = shown.band[b].on;
        const bool active = on && shown.band[b].cutDb < -0.05f;
        const bool hot = (b == dragBand || b == hoverBand || b == selectedBand);
        const float r = hot ? 11.0f : 9.0f;
        if (on && shown.band[b].dyn && active)
        {
            // dynamic: a rail from 0 dB to the max cut, filled to where the cut is right now
            const float y0 = yForDb (0.0f), yl = yForDb (live[b]);
            g.setColour (col.withAlpha (0.18f)); g.fillRoundedRectangle (pos.x - 3, y0, 6, pos.y - y0, 3.0f);
            g.setColour (col);                    g.fillRoundedRectangle (pos.x - 3, y0, 6, yl - y0, 3.0f);
            g.setColour (col.withAlpha (0.9f));   g.drawEllipse (pos.x - r - 5, pos.y - r - 5, (r + 5) * 2, (r + 5) * 2, 1.0f);
        }
        if (active) { g.setColour (col.withAlpha (0.25f)); g.fillEllipse (pos.x - r * 2, pos.y - r * 2, r * 4, r * 4); }
        g.setColour (on ? col : ui::textDim.withAlpha (0.6f)); g.fillEllipse (pos.x - r, pos.y - r, r * 2, r * 2);
        g.setColour (juce::Colours::white.withAlpha (hot ? 1.0f : 0.75f)); g.drawEllipse (pos.x - r, pos.y - r, r * 2, r * 2, hot ? 2.0f : 1.2f);
        g.setColour (ui::bg); g.setFont (ui::font (11.0f, true));
        g.drawText (juce::String (b + 1), juce::Rectangle<float> (r * 2, r * 2).withCentre (pos), juce::Justification::centred);

        // label above the node
        const juce::String name = z.name;
        const juce::String val = ! active ? ui::hzText (shown.band[b].freq)
                               : shown.band[b].dyn ? "DYN " + juce::String (live[b], 1) + " / " + juce::String (shown.band[b].cutDb, 0) + " dB"
                                                   : juce::String (shown.band[b].cutDb, 1) + " dB";
        auto lab = juce::Rectangle<float> (116.0f, 34.0f).withCentre ({ pos.x, pos.y - r - 22.0f });
        if (lab.getY() < plot.getY() + 2) lab = lab.withY (pos.y + r + 6.0f);
        lab = lab.withX (juce::jlimit (plot.getX() + 2, plot.getRight() - lab.getWidth() - 2, lab.getX()));
        {
            const auto f = ui::font (12.5f, true).withExtraKerningFactor (0.06f);
            const float tw = juce::GlyphArrangement::getStringWidth (f, name) + 16.0f;
            g.setColour (ui::bg.withAlpha (0.78f));
            g.fillRoundedRectangle (lab.withSizeKeepingCentre (juce::jmax (tw, 64.0f), lab.getHeight()), 7.0f);
            g.setColour (on ? col : ui::textDim); g.setFont (f);
        }
        g.drawText (name, lab.removeFromTop (16), juce::Justification::centred);
        g.setColour (ui::text.withAlpha (on ? 0.85f : 0.4f)); g.setFont (ui::font (11.0f));
        g.drawText (val, lab, juce::Justification::centredTop);
    }
    // LISTEN: dim everything outside the isolated slice
    if (shown.listenBand >= 0)
    {
        const auto& lb = shown.band[shown.listenBand];
        const float spread = std::pow (2.0f, 0.7f / juce::jmax (0.5f, lb.q));
        const float xa = xForHz (lb.freq / spread), xb = xForHz (lb.freq * spread);
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRect (plot.withRight (xa)); g.fillRect (plot.withLeft (xb));
        const auto col = ui::zoneColour (lb.freq);
        g.setColour (col.withAlpha (0.9f)); g.drawVerticalLine ((int) xa, plot.getY(), plot.getBottom()); g.drawVerticalLine ((int) xb, plot.getY(), plot.getBottom());
        auto tag = juce::Rectangle<float> (230.0f, 26.0f).withCentre ({ juce::jlimit (plot.getX() + 120, plot.getRight() - 120, (xa + xb) * 0.5f), plot.getY() + 22 });
        g.setColour (col); g.fillRoundedRectangle (tag, 13.0f);
        g.setColour (ui::bg); g.setFont (ui::font (12.0f, true).withExtraKerningFactor (0.06f));
        g.drawText (juce::String::fromUTF8 ("LISTENING \u00b7 ") + subtractive::zoneFor (lb.freq).name + "  " + ui::hzText (lb.freq), tag, juce::Justification::centred);
    }
    g.restoreState();
    g.setColour (ui::hairline); g.drawRoundedRectangle (plot.reduced (0.5f), 14.0f, 1.0f);

    // --- empty state
    if (mode != Mode::Off && ! hasSignal)
    {
        g.setColour (ui::textDim); g.setFont (ui::font (13.0f));
        g.drawText (juce::String::fromUTF8 ("Play audio to see the heat map  \u2022  hot spots glow, then click a glowing name below to sculpt it"),
                    plot.withTrimmedTop (plot.getHeight() * 0.42f).withHeight (20).toNearestInt(), juce::Justification::centred);
    }

    // --- hover readout
    if (hoverPos.x >= 0 && plot.contains (hoverPos) && dragBand < 0)
    {
        const float hz = hzForX (hoverPos.x);
        const auto& z = zoneFor (hz);
        juce::String t = juce::String (z.name) + "  " + ui::hzText (hz);
        auto box = juce::Rectangle<float> (250.0f, 38.0f).withPosition (hoverPos.x + 14, hoverPos.y + 12);
        if (box.getRight() > plot.getRight()) box.setX (hoverPos.x - 264);
        if (box.getBottom() > plot.getBottom()) box.setY (hoverPos.y - 50);
        g.setColour (ui::bg.withAlpha (0.88f)); g.fillRoundedRectangle (box, 8.0f);
        g.setColour (juce::Colour (z.colour)); g.drawRoundedRectangle (box, 8.0f, 1.0f);
        g.setFont (ui::font (12.0f, true)); g.drawText (t, box.reduced (10, 4).removeFromTop (16), juce::Justification::centredLeft);
        g.setColour (ui::textDim); g.setFont (ui::font (11.0f)); g.drawText (z.hint, box.reduced (10, 4).withTrimmedTop (16), juce::Justification::centredLeft);
    }

    // --- sound-property strip: the named hot zones
    for (int z = 0; z < kNumZones; ++z)
    {
        const float x0 = xForHz (juce::jmax (kMinHz, kZones[z].lo)), x1 = xForHz (juce::jmin (kMaxHz, kZones[z].hi));
        auto pill = juce::Rectangle<float> (x0, strip.getY(), x1 - x0, strip.getHeight()).reduced (2.0f, 3.0f);
        const auto col = juce::Colour (kZones[z].colour);
        const float h = mode == Mode::Off ? 0.0f : zoneHeat[z];
        g.setColour (col.withAlpha (0.10f + 0.55f * h + (hoverZone == z ? 0.12f : 0.0f)));
        g.fillRoundedRectangle (pill, 9.0f);
        if (h > 0.25f) { g.setColour (col.withAlpha (0.35f * h)); g.drawRoundedRectangle (pill.expanded (2.0f), 11.0f, 3.0f); }
        g.setColour (col.withAlpha (0.65f + 0.35f * h)); g.drawRoundedRectangle (pill, 9.0f, 1.0f);
        g.setColour (h > 0.5f ? ui::bg : ui::text);
        g.setFont (ui::font (pill.getWidth() < 70 ? 10.0f : 11.5f, true).withExtraKerningFactor (0.05f));
        g.drawFittedText (kZones[z].name, pill.toNearestInt(), juce::Justification::centred, 1, 0.7f);
    }
}

int HeatDisplay::bandAt (juce::Point<float> p) const
{
    int best = -1; float bestD = 18.0f;
    for (int b = 0; b < kNumBands; ++b)
    {
        const float d = nodePos (b).getDistanceFrom (p);
        if (d < bestD) { bestD = d; best = b; }
    }
    return best;
}

int HeatDisplay::zoneAt (juce::Point<float> p) const
{
    if (! strip.contains (p)) return -1;
    return zoneIndexFor (hzForX (p.x));
}

void HeatDisplay::setParam (const juce::String& id, float value)
{
    if (auto* p = proc.apvts.getParameter (id))
        p->setValueNotifyingHost (p->convertTo0to1 (value));
}

void HeatDisplay::gesture (int b, bool begin)
{
    for (auto* what : { "freq", "cut", "q" })
        if (auto* p = proc.apvts.getParameter (EpsilonSubtractiveProcessor::bandId (b, what)))
            begin ? p->beginChangeGesture() : p->endChangeGesture();
}

void HeatDisplay::mouseMove (const juce::MouseEvent& e)
{
    hoverPos = e.position;
    hoverBand = bandAt (e.position);
    hoverZone = zoneAt (e.position);
    setMouseCursor (hoverBand >= 0 ? juce::MouseCursor::DraggingHandCursor
                    : hoverZone >= 0 ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::CrosshairCursor);
}

void HeatDisplay::mouseExit (const juce::MouseEvent&) { hoverPos = { -1, -1 }; hoverBand = hoverZone = -1; }

void HeatDisplay::mouseDown (const juce::MouseEvent& e)
{
    if (const int z = zoneAt (e.position); z >= 0) { sculptZone (z, true); return; }
    dragBand = bandAt (e.position);
    if (dragBand >= 0)
    {
        selectedBand = dragBand;
        if (onBandSelected) onBandSelected (dragBand);
        gesture (dragBand, true);
    }
}

void HeatDisplay::mouseDrag (const juce::MouseEvent& e)
{
    if (dragBand < 0) return;
    hoverPos = e.position;
    const auto id = [&] (const char* w) { return EpsilonSubtractiveProcessor::bandId (dragBand, w); };
    if (e.mods.isAltDown() || e.mods.isPopupMenu())
    {
        // Alt / right-drag up-down = width (Q)
        const float q = juce::jlimit (0.3f, 12.0f, shown.band[dragBand].q * std::pow (1.012f, (float) -e.getDistanceFromDragStartY() * 0.25f));
        setParam (id ("q"), q);
        return;
    }
    if (! e.mods.isShiftDown()) setParam (id ("freq"), hzForX (juce::jlimit (plot.getX(), plot.getRight(), e.position.x)));
    setParam (id ("cut"), juce::jlimit (kMaxCutDb, 0.0f, dbForY (e.position.y)));
    if (! shown.band[dragBand].on) setParam (id ("on"), 1.0f);
}

void HeatDisplay::mouseUp (const juce::MouseEvent&)
{
    if (dragBand >= 0) gesture (dragBand, false);
    dragBand = -1;
}

void HeatDisplay::mouseDoubleClick (const juce::MouseEvent& e)
{
    if (const int b = bandAt (e.position); b >= 0)
    {
        gesture (b, true); setParam (EpsilonSubtractiveProcessor::bandId (b, "cut"), 0.0f); gesture (b, false);
        return;
    }
    if (! plot.contains (e.position)) return;
    // Double-click empty space: drop the closest idle band right there
    const float hz = hzForX (e.position.x);
    int pick = -1; float bestD = 1e9f;
    for (int b = 0; b < kNumBands; ++b)
    {
        const float d = std::abs (std::log (shown.band[b].freq / hz)) + (shown.band[b].cutDb < -0.05f ? 100.0f : 0.0f);
        if (d < bestD) { bestD = d; pick = b; }
    }
    if (pick < 0) return;
    gesture (pick, true);
    setParam (EpsilonSubtractiveProcessor::bandId (pick, "on"), 1.0f);
    setParam (EpsilonSubtractiveProcessor::bandId (pick, "freq"), hz);
    setParam (EpsilonSubtractiveProcessor::bandId (pick, "cut"), juce::jlimit (kMaxCutDb, -1.0f, dbForY (e.position.y)));
    gesture (pick, false);
    selectedBand = pick; if (onBandSelected) onBandSelected (pick);
}

void HeatDisplay::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& w)
{
    const int b = bandAt (e.position) >= 0 ? bandAt (e.position) : selectedBand;
    if (b < 0) return;
    const float q = juce::jlimit (0.3f, 12.0f, shown.band[b].q * std::pow (1.25f, w.deltaY * 4.0f));
    gesture (b, true); setParam (EpsilonSubtractiveProcessor::bandId (b, "q"), q); gesture (b, false);
}

// Put a band on the hottest point of a zone with a gentle, sensible cut.
void HeatDisplay::sculptZone (int z, bool select)
{
    const auto& zone = kZones[z];
    const int col = zonePeakCol[z];
    const float hz = (col >= 0 && zoneHeat[z] > 0.05f) ? HeatAnalyzer::colHz (col) : std::sqrt (zone.lo * juce::jmin (zone.hi, kMaxHz));
    const float ex = col >= 0 ? heat.excessDb[col] : 0.0f;

    // band already in this zone? else the closest band that is not cutting yet, else the closest band
    int pick = -1;
    for (int b = 0; b < kNumBands && pick < 0; ++b)
        if (zoneIndexFor (shown.band[b].freq) == z) pick = b;
    if (pick < 0)
    {
        float bestD = 1e9f;
        for (int b = 0; b < kNumBands; ++b)
        {
            const float d = std::abs (std::log (shown.band[b].freq / hz)) + (shown.band[b].cutDb < -0.05f ? 100.0f : 0.0f);
            if (d < bestD) { bestD = d; pick = b; }
        }
    }
    const float cut = -juce::jlimit (3.0f, 9.0f, 2.0f + ex * 0.7f);
    const float q = zoneHeat[z] > 0.05f ? juce::jlimit (2.0f, 8.0f, 2.0f + ex * 0.4f) : 1.6f;
    gesture (pick, true);
    setParam (EpsilonSubtractiveProcessor::bandId (pick, "on"), 1.0f);
    setParam (EpsilonSubtractiveProcessor::bandId (pick, "freq"), hz);
    setParam (EpsilonSubtractiveProcessor::bandId (pick, "q"), q);
    setParam (EpsilonSubtractiveProcessor::bandId (pick, "cut"), juce::jmin (cut, shown.band[pick].cutDb < -0.05f && zoneIndexFor (shown.band[pick].freq) == z ? shown.band[pick].cutDb - 1.5f : cut));
    gesture (pick, false);
    shown = proc.readParams();
    if (select) { selectedBand = pick; if (onBandSelected) onBandSelected (pick); }
}

void HeatDisplay::findHotSpots()
{
    int order[kNumZones];
    for (int i = 0; i < kNumZones; ++i) order[i] = i;
    std::sort (order, order + kNumZones, [this] (int a, int b) { return zoneHeat[a] > zoneHeat[b]; });
    int done = 0;
    for (int i = 0; i < kNumZones && done < 3; ++i)
        if (zoneHeat[order[i]] > 0.18f && order[i] != 0) { sculptZone (order[i], done == 0); ++done; }
}

//==============================================================================
// Band card
BandCard::BandCard (EpsilonSubtractiveProcessor& p, int b) : proc (p), band (b)
{
    for (auto* k : { &cut, &freq, &q, &thr }) addAndMakeVisible (k);
    addAndMakeVisible (power); addAndMakeVisible (dynBtn); addAndMakeVisible (listenBtn);
    cut.getProperties().set ("fromEnd", true);
    aCut  = std::make_unique<SA> (proc.apvts, EpsilonSubtractiveProcessor::bandId (b, "cut"), cut);
    aFreq = std::make_unique<SA> (proc.apvts, EpsilonSubtractiveProcessor::bandId (b, "freq"), freq);
    aQ    = std::make_unique<SA> (proc.apvts, EpsilonSubtractiveProcessor::bandId (b, "q"), q);
    aOn   = std::make_unique<BA> (proc.apvts, EpsilonSubtractiveProcessor::bandId (b, "on"), power);
    aThr  = std::make_unique<SA> (proc.apvts, EpsilonSubtractiveProcessor::bandId (b, "thr"), thr);
    dynBtn.setClickingTogglesState (true);
    aDyn  = std::make_unique<BA> (proc.apvts, EpsilonSubtractiveProcessor::bandId (b, "dyn"), dynBtn);
    thr.setDoubleClickReturnValue (true, -30.0);
    dynBtn.setTooltip ("Dynamic EQ: the cut only happens when this band gets louder than THRESHOLD");
    listenBtn.setTooltip ("Isolate: hear only the slice of sound this band is working on");
    thr.setTooltip ("Dynamic threshold: the cut starts here and is full 6 dB above");
    listenBtn.onClick = [this] {
        auto* p = proc.apvts.getParameter ("listen");
        const bool already = (int) std::round (p->convertFrom0to1 (p->getValue())) == band + 1;
        p->beginChangeGesture(); p->setValueNotifyingHost (p->convertTo0to1 (already ? 0.0f : (float) (band + 1))); p->endChangeGesture();
        if (onSelect) onSelect (band);
    };
    cut.setDoubleClickReturnValue (true, 0.0);
    q.setDoubleClickReturnValue (true, kDefaultBandQ[b]);
    freq.setDoubleClickReturnValue (true, kDefaultBandHz[b]);
    for (auto* k : { &cut, &freq, &q, &thr }) k->onDragStart = [this] { if (onSelect) onSelect (band); };
    cut.setTooltip ("How much of this sound to remove"); q.setTooltip ("Width: low = broad, high = surgical"); freq.setTooltip ("Where the problem lives");
    startTimerHz (15);
}

void BandCard::timerCallback()
{
    const auto c = ui::zoneColour ((float) freq.getValue());
    const bool on = power.getToggleState();
    for (auto* k : { &cut, &freq, &q }) { k->accent = c; k->setEnabled (on); }
    thr.accent = c; thr.setEnabled (on && dynBtn.getToggleState());
    power.accent = c;
    auto* lp = proc.apvts.getParameter ("listen");
    const bool listening = (int) std::round (lp->convertFrom0to1 (lp->getValue())) == band + 1;
    listenBtn.setToggleState (listening, juce::dontSendNotification);
    for (auto* btn : { &dynBtn, &listenBtn }) btn->getProperties().set ("accent", (juce::int64) c.getARGB());
    // repaint only when something visible changed (keeps the GUI light on an Intel Mac)
    const auto key = juce::String (freq.getValue(), 0) + "|" + juce::String (cut.getValue(), 1) + "|" + juce::String (q.getValue(), 1) + (on ? "1" : "0") + (selected ? "s" : "")
                   + (dynBtn.getToggleState() ? "d" : "") + (listening ? "l" : "") + juce::String (thr.getValue(), 0);
    if (key != lastName || (dynBtn.getToggleState() && on)) { lastName = key; repaint(); }
}

void BandCard::resized()
{
    auto r = getLocalBounds().reduced (8, 8);
    power.setBounds (r.getRight() - 22, r.getY(), 22, 22);
    r.removeFromTop (46);
    cut.setBounds (r.removeFromTop (88).withSizeKeepingCentre (88, 88));
    r.removeFromTop (30);
    auto row = r.removeFromTop (40);
    const int w = row.getWidth() / 3;
    freq.setBounds (row.removeFromLeft (w).withSizeKeepingCentre (38, 38));
    q.setBounds (row.removeFromLeft (w).withSizeKeepingCentre (38, 38));
    thr.setBounds (row.withSizeKeepingCentre (38, 38));
    r.removeFromTop (22);
    auto btns = r.removeFromTop (24);
    listenBtn.setBounds (btns.removeFromLeft (btns.getWidth() / 2).reduced (2, 0));
    dynBtn.setBounds (btns.reduced (2, 0));
}

void BandCard::paint (juce::Graphics& g)
{
    const float hz = (float) freq.getValue();
    const auto& z = subtractive::zoneFor (hz);
    const auto col = juce::Colour (z.colour);
    const bool on = power.getToggleState();
    const bool active = on && cut.getValue() < -0.05;
    auto r = getLocalBounds().toFloat().reduced (3.0f);

    g.setColour (selected ? ui::panelHi : ui::panel); g.fillRoundedRectangle (r, 12.0f);
    if (active)
    {
        juce::ColourGradient wash (col.withAlpha (0.16f), r.getX(), r.getY(), col.withAlpha (0.0f), r.getX(), r.getY() + 70, false);
        g.setGradientFill (wash); g.fillRoundedRectangle (r, 12.0f);
    }
    g.setColour (selected ? col : ui::hairline); g.drawRoundedRectangle (r, 12.0f, selected ? 1.5f : 1.0f);

    auto t = getLocalBounds().reduced (12, 9);
    g.setColour (on ? col : ui::textDim); g.fillEllipse ((float) t.getX(), (float) t.getY() + 5, 8, 8);
    g.setFont (ui::font (14.0f, true).withExtraKerningFactor (0.07f));
    g.drawFittedText (z.name, t.getX() + 13, t.getY(), t.getWidth() - 40, 18, juce::Justification::centredLeft, 1, 0.75f);
    g.setColour (ui::textDim); g.setFont (ui::font (11.0f));
    g.drawText ("BAND " + juce::String (band + 1) + juce::String::fromUTF8 ("  \u00b7  ") + ui::hzText (hz), t.getX(), t.getY() + 19, t.getWidth(), 14, juce::Justification::centredLeft);

    // value under the big knob
    g.setColour (on ? ui::text : ui::textDim); g.setFont (ui::font (13.0f, true));
    float liveNow[kNumBands]; proc.liveCuts (liveNow);
    g.drawText (! active ? "0 dB" : dynBtn.getToggleState() ? juce::String (liveNow[band], 1) + " / " + juce::String (cut.getValue(), 0) + " dB"
                                                            : juce::String (cut.getValue(), 1) + " dB",
                cut.getBounds().translated (0, 90).withHeight (16).expanded (20, 0), juce::Justification::centred);
    g.setColour (ui::textDim); g.setFont (ui::font (9.5f, true).withExtraKerningFactor (0.04f));
    g.drawText ("FREQ", freq.getBounds().translated (0, 39).withHeight (12).expanded (8, 0), juce::Justification::centred);
    g.drawText ("WIDTH", q.getBounds().translated (0, 39).withHeight (12).expanded (8, 0), juce::Justification::centred);
    g.setColour (dynBtn.getToggleState() && on ? ui::textDim : ui::textDim.withAlpha (0.4f));
    g.drawText ("THRESH", thr.getBounds().translated (0, 39).withHeight (12).expanded (10, 0), juce::Justification::centred);
}

//==============================================================================
// Low / High cut cards
FilterCard::FilterCard (EpsilonSubtractiveProcessor& p, bool isLow) : proc (p), low (isLow)
{
    addAndMakeVisible (freq); addAndMakeVisible (power); addAndMakeVisible (slope);
    aFreq = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, low ? "lcHz" : "hcHz", freq);
    aOn   = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, low ? "lcOn" : "hcOn", power);
    slopeParam = proc.apvts.getParameter (low ? "lcSlope" : "hcSlope");
    freq.accent = power.accent = low ? juce::Colour (subtractive::kZones[0].colour) : juce::Colour (subtractive::kZones[subtractive::kNumZones - 1].colour);
    freq.setDoubleClickReturnValue (true, low ? 30.0 : 18000.0);
    if (! low) freq.getProperties().set ("fromEnd", true);
    slope.onClick = [this] {
        const int next = ((int) std::round (slopeParam->convertFrom0to1 (slopeParam->getValue())) + 1) % 3;
        slopeParam->beginChangeGesture(); slopeParam->setValueNotifyingHost (slopeParam->convertTo0to1 ((float) next)); slopeParam->endChangeGesture();
        updateSlopeText();
    };
    power.onStateChange = [this] { freq.setEnabled (power.getToggleState()); repaint(); };
    freq.onValueChange = [this] { repaint(); };
    updateSlopeText();
}

void FilterCard::updateSlopeText()
{
    static const char* names[] = { "12 dB", "24 dB", "48 dB" };
    slope.setButtonText (names[juce::jlimit (0, 2, (int) std::round (slopeParam->convertFrom0to1 (slopeParam->getValue())))]);
}

void FilterCard::resized()
{
    auto r = getLocalBounds().reduced (10, 8);
    power.setBounds (r.getRight() - 22, r.getY(), 22, 22);
    r.removeFromTop (44);
    freq.setBounds (r.removeFromTop (88).withSizeKeepingCentre (88, 88));
    r.removeFromTop (40);
    slope.setBounds (r.removeFromTop (28).withSizeKeepingCentre (84, 26));
}

void FilterCard::paint (juce::Graphics& g)
{
    updateSlopeText();
    auto r = getLocalBounds().toFloat().reduced (3.0f);
    g.setColour (ui::panel); g.fillRoundedRectangle (r, 12.0f);
    g.setColour (ui::hairline); g.drawRoundedRectangle (r, 12.0f, 1.0f);
    auto t = getLocalBounds().reduced (12, 9);
    const bool on = power.getToggleState();
    g.setColour (on ? freq.accent : ui::textDim); g.fillEllipse ((float) t.getX(), (float) t.getY() + 5, 8, 8);
    g.setFont (ui::font (14.0f, true).withExtraKerningFactor (0.07f));
    g.drawText (low ? "LOW CUT" : "HIGH CUT", t.getX() + 13, t.getY(), t.getWidth() - 40, 18, juce::Justification::centredLeft);
    g.setColour (ui::textDim); g.setFont (ui::font (11.0f));
    g.drawText (low ? "removes rumble below" : "removes hiss above", t.getX(), t.getY() + 19, t.getWidth(), 14, juce::Justification::centredLeft);
    g.setColour (on ? ui::text : ui::textDim); g.setFont (ui::font (13.0f, true));
    g.drawText (on ? ui::hzText ((float) freq.getValue()) : "OFF", freq.getBounds().translated (0, 90).withHeight (16), juce::Justification::centred);
}

//==============================================================================
// Editor
EpsilonSubtractiveEditor::EpsilonSubtractiveEditor (EpsilonSubtractiveProcessor& p)
    : AudioProcessorEditor (p), proc (p), display (p), lowCut (p, true), highCut (p, false)
{
    setLookAndFeel (&lnf);
    addAndMakeVisible (content);
    content.painter = [this] (juce::Graphics& g) { paintContent (g); };
    content.addAndMakeVisible (display);
    content.addAndMakeVisible (lowCut);
    content.addAndMakeVisible (highCut);
    for (int b = 0; b < kNumBands; ++b)
    {
        auto* c = bands.add (new BandCard (p, b));
        c->onSelect = [this] (int i) { selectBand (i); };
        content.addAndMakeVisible (c);
    }
    display.onBandSelected = [this] (int i) { selectBand (i); };

    for (auto* btn : { &findBtn, &modeBtn, &resetBtn, &helpBtn }) content.addAndMakeVisible (btn);
    helpBtn.setTooltip ("What every sound property means, which instruments live there, and how to fix it");
    helpBtn.onClick = [this] { help.setVisible (! help.isVisible()); help.toFront (false); };
    content.addChildComponent (help);
    findBtn.onClick = [this] { display.findHotSpots(); };
    findBtn.setTooltip ("Listens to the heat map and places up to 3 gentle cuts on the hottest spots");
    modeBtn.onClick = [this] { cycleMode(); };
    resetBtn.onClick = [this] {
        for (auto* param : proc.getParameters())
            if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (param))
            { rp->beginChangeGesture(); rp->setValueNotifyingHost (rp->getDefaultValue()); rp->endChangeGesture(); }
    };

    content.addAndMakeVisible (output);
    output.accent = ui::champagne;
    output.setDoubleClickReturnValue (true, 0.0);
    aOut = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, "out", output);
    output.onValueChange = [this] { content.repaint (output.getBounds().expanded (40, 20)); };

    constrainer.setFixedAspectRatio ((double) kW / kH);
    constrainer.setSizeLimits (kW * 6 / 10, kH * 6 / 10, kW * 18 / 10, kH * 18 / 10);
    setConstrainer (&constrainer);
    setResizable (true, true);
    setSize (kW, kH);
}

EpsilonSubtractiveEditor::~EpsilonSubtractiveEditor() { setLookAndFeel (nullptr); }

void EpsilonSubtractiveEditor::selectBand (int b)
{
    display.selectedBand = b;
    for (int i = 0; i < bands.size(); ++i) { bands[i]->selected = (i == b); bands[i]->repaint(); }
}

void EpsilonSubtractiveEditor::cycleMode()
{
    using M = HeatDisplay::Mode;
    const auto m = display.getMode() == M::Full ? M::Light : display.getMode() == M::Light ? M::Off : M::Full;
    display.setMode (m);
    modeBtn.setButtonText (m == M::Full ? "HEAT MAP: FULL" : m == M::Light ? "HEAT MAP: LIGHT" : "HEAT MAP: OFF");
}

void EpsilonSubtractiveEditor::paintContent (juce::Graphics& g)
{
    // Called for the scaled content (base 1120 x 700 coordinates)
    const auto r = juce::Rectangle<float> (0, 0, (float) kW, (float) kH);
    juce::ColourGradient bgGrad (juce::Colour (0xff1a1d25), 0, 0, ui::bg, 0, (float) kH, false);
    g.setGradientFill (bgGrad); g.fillRect (r);

    // EPSILON wordmark with wave underline
    g.setColour (ui::champagne);
    g.setFont (ui::font (20.0f, true).withExtraKerningFactor (0.42f));
    g.drawText ("EPSILON", 26, 18, 170, 24, juce::Justification::centredLeft);
    juce::Path wave; wave.startNewSubPath (27, 47);
    for (int i = 1; i <= 60; ++i) wave.lineTo (27.0f + i * 2.25f, 47.0f + std::sin (i * 0.31f) * 2.2f);
    g.strokePath (wave, juce::PathStrokeType (1.3f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    g.setColour (ui::text);
    g.setFont (ui::font (26.0f).withExtraKerningFactor (0.12f));
    g.drawText ("SUBTRACTIVE", 200, 14, 260, 30, juce::Justification::centredLeft);
    g.setColour (ui::textDim); g.setFont (ui::font (11.5f).withExtraKerningFactor (0.06f));
    g.drawText (juce::String::fromUTF8 ("Subtractive EQ  \u00b7  find it, name it, carve it"), 201, 42, 320, 16, juce::Justification::centredLeft);

    g.setColour (ui::textDim); g.setFont (ui::font (10.0f, true).withExtraKerningFactor (0.1f));
    g.drawText ("OUTPUT", output.getBounds().withY (output.getY() - 1).withX (output.getRight() + 4).withWidth (50).withHeight (14), juce::Justification::centredLeft);
    g.setColour (ui::text); g.setFont (ui::font (12.0f, true));
    g.drawText ((output.getValue() > 0 ? "+" : "") + juce::String (output.getValue(), 1) + " dB",
                output.getBounds().withY (output.getY() + 15).withX (output.getRight() + 4).withWidth (60).withHeight (16), juce::Justification::centredLeft);

    g.setColour (ui::textDim.withAlpha (0.7f)); g.setFont (ui::font (10.5f));
    g.drawText (juce::String::fromUTF8 ("drag a node  \u00b7  wheel or alt-drag = width  \u00b7  double-click = add / reset  \u00b7  click a glowing name to sculpt it"),
                26, kH - 22, kW - 200, 16, juce::Justification::centredLeft);
    g.drawText ("Infinitely curious.", kW - 200, kH - 22, 174, 16, juce::Justification::centredRight);
}

void EpsilonSubtractiveEditor::resized()
{
    const float s = (float) getWidth() / (float) kW;
    content.setBounds (0, 0, kW, kH);
    content.setTransform (juce::AffineTransform::scale (s));

    findBtn.setBounds (kW - 570, 20, 160, 34);
    modeBtn.setBounds (kW - 400, 20, 150, 34);
    resetBtn.setBounds (kW - 240, 20, 70, 34);
    helpBtn.setBounds (kW - 162, 20, 34, 34);
    output.setBounds (kW - 116, 14, 44, 44);

    display.setBounds (20, 70, kW - 40, 384);

    help.setBounds (0, 0, kW, kH);
    auto row = juce::Rectangle<int> (20, 462, kW - 40, 292);
    const int w = row.getWidth() / 8;
    lowCut.setBounds (row.removeFromLeft (w));
    for (auto* b : bands) b->setBounds (row.removeFromLeft (w));
    highCut.setBounds (row);
}

//==============================================================================
void HelpOverlay::paint (juce::Graphics& g)
{
    g.fillAll (ui::bg);
    auto r = getLocalBounds().reduced (28, 18);
    g.setColour (ui::champagne); g.setFont (ui::font (12.0f, true).withExtraKerningFactor (0.3f));
    g.drawText ("HELP", r.removeFromTop (16), juce::Justification::centredLeft);
    g.setColour (ui::text); g.setFont (ui::font (22.0f).withExtraKerningFactor (0.05f));
    g.drawText ("The 10 sound properties", r.removeFromTop (30), juce::Justification::centredLeft);
    g.setColour (ui::textDim); g.setFont (ui::font (12.0f));
    g.drawText (juce::String::fromUTF8 ("Brighter heat = that frequency rings out more, weighted by how harsh the ear finds it. LISTEN isolates a band; DYNAMIC cuts only when it gets too loud. Click anywhere to close."),
                r.removeFromTop (18), juce::Justification::centredLeft);
    r.removeFromTop (8);

    const int colW[] = { 150, 290, 300 };
    auto header = r.removeFromTop (18);
    g.setColour (ui::champagne); g.setFont (ui::font (10.5f, true).withExtraKerningFactor (0.12f));
    g.drawText ("PROPERTY", header.removeFromLeft (colW[0]), juce::Justification::centredLeft);
    g.drawText ("SOUNDS LIKE  /  USUALLY CAUSED BY", header.removeFromLeft (colW[1]), juce::Justification::centredLeft);
    g.drawText ("INSTRUMENTS & SYNTHS THAT LIVE HERE", header.removeFromLeft (colW[2]), juce::Justification::centredLeft);
    g.drawText ("HOW TO FIX IT", header, juce::Justification::centredLeft);

    const int rowH = (r.getHeight() - 4) / kNumZones;
    for (int z = 0; z < kNumZones; ++z)
    {
        auto row = r.removeFromTop (rowH);
        const auto col = juce::Colour (kZones[z].colour);
        g.setColour (col.withAlpha (z % 2 ? 0.05f : 0.09f)); g.fillRoundedRectangle (row.toFloat().reduced (0, 2), 8.0f);
        g.setColour (col); g.fillRoundedRectangle (row.toFloat().reduced (0, 2).withWidth (4), 2.0f);
        auto c0 = row.removeFromLeft (colW[0]).reduced (12, 4);
        g.setFont (ui::font (14.0f, true).withExtraKerningFactor (0.06f));
        g.drawText (kZones[z].name, c0.removeFromTop (c0.getHeight() / 2), juce::Justification::bottomLeft);
        g.setColour (ui::textDim); g.setFont (ui::font (11.0f));
        g.drawText (ui::hzText (kZones[z].lo) + " - " + ui::hzText (juce::jmin (kZones[z].hi, 20000.0f)), c0, juce::Justification::topLeft);

        auto c1 = row.removeFromLeft (colW[1]).reduced (6, 4);
        g.setColour (ui::text); g.setFont (ui::font (11.5f, true));
        g.drawText (juce::String::fromUTF8 (kZones[z].hint), c1.removeFromTop (16), juce::Justification::centredLeft);
        g.setColour (ui::textDim); g.setFont (ui::font (10.5f));
        g.drawFittedText (juce::String::fromUTF8 (kZones[z].sources), c1, juce::Justification::topLeft, 2, 0.9f);

        auto c2 = row.removeFromLeft (colW[2]).reduced (6, 4);
        g.setColour (ui::text.withAlpha (0.9f)); g.setFont (ui::font (11.0f));
        g.drawFittedText (juce::String::fromUTF8 (kZones[z].instruments), c2, juce::Justification::centredLeft, 3, 0.9f);

        auto c3 = row.reduced (6, 4);
        g.setColour (col.interpolatedWith (ui::text, 0.45f)); g.setFont (ui::font (11.0f));
        g.drawFittedText (juce::String::fromUTF8 (kZones[z].fix), c3, juce::Justification::centredLeft, 3, 0.9f);
    }
}
