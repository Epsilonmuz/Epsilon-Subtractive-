#pragma once
// Epsilon Subtractive — DSP engine.
// Header-only, no JUCE dependency, no allocation after prepare(). Zero latency.
//  * 6 cut-only bell bands (0 .. -24 dB), each with its own Q
//  * Low Cut  (high-pass)  12 / 24 / 48 dB/oct Butterworth
//  * High Cut (low-pass)   12 / 24 / 48 dB/oct Butterworth
//  * DYNAMIC mode per band: the cut only happens when that band gets louder than THRESHOLD
//  * LISTEN (band isolator): solo the slice of sound a band is working on
//  * Output trim
// Parameters glide (log-frequency + linear dB smoothing) so moves never click.

#include <algorithm>
#include <atomic>
#include <cmath>
#include <vector>
#include "SubtractiveZones.h"

namespace subtractive
{
static constexpr double kPi = 3.14159265358979323846; // portable (MSVC has no M_PI)
static constexpr int kNumBands   = 6;
static constexpr int kMaxChannels = 2;
static constexpr float kMaxCutDb = -24.0f;

struct BandParams
{
    bool on = true; float freq = 1000.0f; float cutDb = 0.0f; float q = 2.0f;
    bool dyn = false; float threshDb = -30.0f;   // dynamic EQ: full cut is reached 6 dB above threshold
};
static constexpr float kDynKneeDb = 6.0f;

struct Params
{
    BandParams band[kNumBands];
    bool  lowCutOn   = false; float lowCutHz  = 30.0f;    int lowCutSlope  = 1; // 0=12 1=24 2=48
    bool  highCutOn  = false; float highCutHz = 18000.0f; int highCutSlope = 1;
    float outputDb   = 0.0f;
    int   listenBand = -1;   // -1 = normal, 0..5 = isolate that band's slice
};

// Default band frequencies sit in the classic trouble spots
static constexpr float kDefaultBandHz[kNumBands] = { 90.0f, 250.0f, 500.0f, 1000.0f, 3500.0f, 7000.0f };
static constexpr float kDefaultBandQ [kNumBands] = { 1.4f,  1.8f,   2.0f,   2.0f,    2.5f,    3.0f   };

struct Coeffs { double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0; };

inline Coeffs makePeak (double sr, double f, double q, double gainDb)
{
    const double A = std::pow (10.0, gainDb / 40.0);
    const double w = 2.0 * kPi * std::clamp (f, 10.0, sr * 0.49) / sr;
    const double alpha = std::sin (w) / (2.0 * q);
    const double c = std::cos (w);
    const double a0 = 1.0 + alpha / A;
    return { (1.0 + alpha * A) / a0, (-2.0 * c) / a0, (1.0 - alpha * A) / a0, (-2.0 * c) / a0, (1.0 - alpha / A) / a0 };
}

// Constant 0 dB peak band-pass (detector + LISTEN isolator)
inline Coeffs makeBand (double sr, double f, double q)
{
    const double w = 2.0 * kPi * std::clamp (f, 10.0, sr * 0.49) / sr;
    const double alpha = std::sin (w) / (2.0 * q);
    const double c = std::cos (w);
    const double a0 = 1.0 + alpha;
    return { alpha / a0, 0.0, -alpha / a0, (-2.0 * c) / a0, (1.0 - alpha) / a0 };
}

inline Coeffs makePass (double sr, double f, double q, bool high)
{
    const double w = 2.0 * kPi * std::clamp (f, 10.0, sr * 0.49) / sr;
    const double alpha = std::sin (w) / (2.0 * q);
    const double c = std::cos (w);
    const double a0 = 1.0 + alpha;
    if (high) return { (1.0 + c) * 0.5 / a0, -(1.0 + c) / a0, (1.0 + c) * 0.5 / a0, (-2.0 * c) / a0, (1.0 - alpha) / a0 };
    return { (1.0 - c) * 0.5 / a0, (1.0 - c) / a0, (1.0 - c) * 0.5 / a0, (-2.0 * c) / a0, (1.0 - alpha) / a0 };
}

// Magnitude (dB) of a biquad at frequency f
inline double magDb (const Coeffs& k, double sr, double f)
{
    const double w = 2.0 * kPi * f / sr;
    const double c1 = std::cos (w), s1 = std::sin (w), c2 = std::cos (2 * w), s2 = std::sin (2 * w);
    const double nr = k.b0 + k.b1 * c1 + k.b2 * c2, ni = -(k.b1 * s1 + k.b2 * s2);
    const double dr = 1.0 + k.a1 * c1 + k.a2 * c2,  di = -(k.a1 * s1 + k.a2 * s2);
    const double m = (nr * nr + ni * ni) / std::max (1e-30, dr * dr + di * di);
    return 10.0 * std::log10 (std::max (1e-30, m));
}

// Butterworth section Qs for 2, 4, 8 poles
inline int butterSections (int slope) { return slope == 0 ? 1 : (slope == 1 ? 2 : 4); }
inline double butterQ (int sections, int i)
{
    const int n = sections * 2;
    return 1.0 / (2.0 * std::cos (kPi * (2.0 * i + 1.0) / (2.0 * n)));
}

struct Biquad
{
    Coeffs k;
    double z1[kMaxChannels] {}, z2[kMaxChannels] {};
    void reset() { std::fill (z1, z1 + kMaxChannels, 0.0); std::fill (z2, z2 + kMaxChannels, 0.0); }
    inline float tick (int ch, float x) noexcept
    {
        const double y = k.b0 * x + z1[ch];
        z1[ch] = k.b1 * x - k.a1 * y + z2[ch];
        z2[ch] = k.b2 * x - k.a2 * y;
        return (float) y;
    }
};

class Engine
{
public:
    void prepare (double sampleRate, int /*maxBlock*/)
    {
        sr = sampleRate;
        cur = target;
        smoothing = std::exp (-1.0 / (0.025 * sr / kSub)); // ~25 ms glide, updated every kSub samples
        atk = 1.0 - std::exp (-1.0 / (0.004 * sr));          // detector: 4 ms attack
        rel = 1.0 - std::exp (-1.0 / (0.090 * sr));          //           90 ms release
        for (int b = 0; b < kNumBands; ++b) { curEff[b] = cur.band[b].dyn ? 0.0f : (cur.band[b].on ? cur.band[b].cutDb : 0.0f); detBp[b].k = makeBand (sr, cur.band[b].freq, std::max (0.7f, cur.band[b].q)); }
        recompute (true);
        reset();
    }

    void reset()
    {
        for (auto& b : bands) b.reset();
        for (auto& b : detBp) b.reset();
        listenBp.reset();
        std::fill (env, env + kNumBands, 0.0);
        for (auto& b : lowCut)  b.reset();
        for (auto& b : highCut) b.reset();
    }

    void setParams (const Params& p) noexcept { target = p; }

    void process (float* const* ch, int numCh, int n) noexcept
    {
        numCh = std::min (numCh, kMaxChannels);
        for (int start = 0; start < n; start += kSub)
        {
            const int len = std::min (kSub, n - start);
            detect (ch, numCh, start, len);  // dynamic bands listen to the incoming sound
            glide();
            const float gain = (float) std::pow (10.0, curOut / 20.0);
            const float m0 = listenMix;
            const float m1 = listenMix = (target.listenBand >= 0) ? std::min (1.0f, listenMix + len / (0.02f * (float) sr))
                                                                  : std::max (0.0f, listenMix - len / (0.02f * (float) sr));
            for (int c = 0; c < numCh; ++c)
            {
                float* x = ch[c] + start;
                for (int i = 0; i < len; ++i)
                {
                    const float in = x[i];
                    float s = in;
                    if (lowOn)  for (int k = 0; k < lowSections;  ++k) s = lowCut[k].tick  (c, s);
                    for (int b = 0; b < kNumBands; ++b)
                        if (bandActive[b]) s = bands[b].tick (c, s);
                    if (highOn) for (int k = 0; k < highSections; ++k) s = highCut[k].tick (c, s);
                    if (m0 > 0.0f || m1 > 0.0f)
                    {
                        const float m = m0 + (m1 - m0) * (float) i / (float) len;
                        const float iso = listenBp.tick (c, in);  // the raw slice, before any cutting
                        s = s * (1.0f - m) + iso * m;
                    }
                    x[i] = s * gain;
                }
            }
        }
        for (int b = 0; b < kNumBands; ++b) liveCutDb[b].store (cur.band[b].on ? curEff[b] : 0.0f, std::memory_order_relaxed);
    }

    // What each band is cutting right now (dynamic bands move), for the display
    std::atomic<float> liveCutDb[kNumBands] {};

    // Total response for the display, using the *target* params (instant visual feedback)
    static double responseDb (const Params& p, double sampleRate, double f)
    {
        double db = 0.0;
        for (int b = 0; b < kNumBands; ++b)
            if (p.band[b].on && p.band[b].cutDb < -0.01f)
                db += magDb (makePeak (sampleRate, p.band[b].freq, p.band[b].q, p.band[b].cutDb), sampleRate, f);
        if (p.lowCutOn)
        {
            const int s = butterSections (p.lowCutSlope);
            for (int i = 0; i < s; ++i) db += magDb (makePass (sampleRate, p.lowCutHz, butterQ (s, i), true), sampleRate, f);
        }
        if (p.highCutOn)
        {
            const int s = butterSections (p.highCutSlope);
            for (int i = 0; i < s; ++i) db += magDb (makePass (sampleRate, p.highCutHz, butterQ (s, i), false), sampleRate, f);
        }
        return db + p.outputDb;
    }

    // Same as responseDb but with each band's live (dynamic) cut
    static double responseDbLive (const Params& p, const float* liveCut, double sampleRate, double f)
    {
        Params q = p;
        for (int b = 0; b < kNumBands; ++b) q.band[b].cutDb = q.band[b].on ? liveCut[b] : 0.0f;
        return responseDb (q, sampleRate, f);
    }

    static double bandResponseDb (const BandParams& b, double sampleRate, double f)
    {
        return magDb (makePeak (sampleRate, b.freq, b.q, b.cutDb), sampleRate, f);
    }

private:
    static constexpr int kSub = 16;

    void glide() noexcept
    {
        bool changed = false;
        const double a = smoothing;
        auto towardsLog = [&] (float& v, float t) {
            if (std::abs (v - t) > t * 1e-4f) { v = (float) std::exp (std::log (t) + a * (std::log (v) - std::log (t))); changed = true; }
            else if (v != t) { v = t; changed = true; }
        };
        auto towardsLin = [&] (float& v, float t, float eps) {
            if (std::abs (v - t) > eps) { v = (float) (t + a * (v - t)); changed = true; }
            else if (v != t) { v = t; changed = true; }
        };
        for (int b = 0; b < kNumBands; ++b)
        {
            auto& c = cur.band[b]; const auto& t = target.band[b];
            const float tCut = t.on ? t.cutDb : 0.0f;
            towardsLog (c.freq, t.freq);
            towardsLog (c.q, t.q);
            towardsLin (c.cutDb, tCut, 0.005f);
            c.on = t.on; c.dyn = t.dyn; c.threshDb = t.threshDb;
            // dynamic: depth 0..1 from the detector; static: always full
            const float want = c.dyn ? c.cutDb * dynDepth[b] : c.cutDb;
            if (std::abs (curEff[b] - want) > 0.005f) { curEff[b] = want; changed = true; }
        }
        const int lb = target.listenBand;
        if (lb >= 0 && lb < kNumBands) { listenBp.k = makeBand (sr, cur.band[lb].freq, std::max (0.5f, cur.band[lb].q)); }
        towardsLog (cur.lowCutHz, target.lowCutHz);
        towardsLog (cur.highCutHz, target.highCutHz);
        if (cur.lowCutOn != target.lowCutOn || cur.lowCutSlope != target.lowCutSlope
            || cur.highCutOn != target.highCutOn || cur.highCutSlope != target.highCutSlope)
        {
            cur.lowCutOn = target.lowCutOn;   cur.lowCutSlope = target.lowCutSlope;
            cur.highCutOn = target.highCutOn; cur.highCutSlope = target.highCutSlope;
            changed = true;
        }
        if (std::abs (curOut - target.outputDb) > 0.001f) curOut = (float) (target.outputDb + a * (curOut - target.outputDb));
        else curOut = target.outputDb;
        if (changed) recompute (false);
    }

    void recompute (bool force)
    {
        for (int b = 0; b < kNumBands; ++b)
        {
            const auto& p = cur.band[b];
            const bool active = curEff[b] < -0.005f;
            if (active || force) bands[b].k = makePeak (sr, p.freq, p.q, curEff[b]);
            if (p.dyn) detBp[b].k = makeBand (sr, p.freq, std::max (0.7f, p.q));
            if (! active && bandActive[b]) bands[b].reset();
            bandActive[b] = active;
        }
        const int ls = butterSections (cur.lowCutSlope);
        if (ls != lowSections || cur.lowCutOn != lowOn) for (auto& b : lowCut) b.reset();
        lowSections = ls; lowOn = cur.lowCutOn;
        for (int i = 0; i < ls; ++i) lowCut[i].k = makePass (sr, cur.lowCutHz, butterQ (ls, i), true);
        const int hs = butterSections (cur.highCutSlope);
        if (hs != highSections || cur.highCutOn != highOn) for (auto& b : highCut) b.reset();
        highSections = hs; highOn = cur.highCutOn;
        for (int i = 0; i < hs; ++i) highCut[i].k = makePass (sr, cur.highCutHz, butterQ (hs, i), false);
    }

    // Dynamic-EQ detector: band-passed input level per band (pre-EQ, so the cut never chases itself)
    void detect (float* const* ch, int numCh, int start, int len) noexcept
    {
        for (int b = 0; b < kNumBands; ++b)
        {
            const auto& t = target.band[b];
            if (! t.dyn || ! t.on) { dynDepth[b] = 1.0f; env[b] = 0.0; continue; }
            double e = env[b];
            for (int i = 0; i < len; ++i)
            {
                float s = 0.0f;
                for (int c = 0; c < numCh; ++c) s += ch[c][start + i];
                const double v = detBp[b].tick (0, s / (float) numCh);
                const double p = v * v;
                e += (p > e ? atk : rel) * (p - e);
            }
            env[b] = e;
            const float levelDb = (float) (10.0 * std::log10 (std::max (1e-12, 2.0 * e)));  // sine-calibrated RMS
            const float over = levelDb - t.threshDb;
            const float d = std::clamp (over / kDynKneeDb, 0.0f, 1.0f);
            dynDepth[b] = d;
        }
    }

    double sr = 48000.0, smoothing = 0.9, atk = 0.01, rel = 0.001;
    float curEff[kNumBands] {}, dynDepth[kNumBands] { 1, 1, 1, 1, 1, 1 };
    double env[kNumBands] {};
    Biquad detBp[kNumBands], listenBp;
    float listenMix = 0.0f;
    Params target, cur;
    float curOut = 0.0f;
    Biquad bands[kNumBands], lowCut[4], highCut[4];
    bool bandActive[kNumBands] {};
    int lowSections = 2, highSections = 2;
    bool lowOn = false, highOn = false;
};

// ---------------------------------------------------------------------------------------------
// Heat analysis: turns a magnitude spectrum into "how much is this region sticking out".
// Shared by the plugin editor and mirrored in the web lab.
struct HeatAnalyzer
{
    static constexpr int kCols = 240;      // log-spaced display columns 20 Hz .. 20 kHz
    float levelDb[kCols] {};               // smoothed level per column
    float heat[kCols] {};                  // 0..1 resonance heat per column
    float excessDb[kCols] {};              // dB above the local (1-octave) average

    HeatAnalyzer() { std::fill (levelDb, levelDb + kCols, -100.0f); }

    static float colHz (int c) { return 20.0f * std::pow (1000.0f, (c + 0.5f) / kCols); }

    // Smooth ear-weight curve through the centre of each zone (log-frequency interpolation)
    static float earWeight (float hz)
    {
        float px = 0, pw = kZones[0].earWeight;
        for (int z = 0; z < kNumZones; ++z)
        {
            const float x = std::log (std::sqrt (kZones[z].lo * std::min (kZones[z].hi, 20000.0f)));
            const float lx = std::log (hz);
            if (lx <= x) return z == 0 ? kZones[0].earWeight : pw + (kZones[z].earWeight - pw) * (lx - px) / (x - px);
            px = x; pw = kZones[z].earWeight;
        }
        return pw;
    }

    // mags: magnitude in dB for bins 0..numBins-1 (bin k = k*sr/fftSize)
    void update (const float* magsDb, int numBins, double sr, int fftSize)
    {
        float raw[kCols];
        for (int c = 0; c < kCols; ++c)
        {
            const double f0 = 20.0 * std::pow (1000.0, (double) c / kCols);
            const double f1 = 20.0 * std::pow (1000.0, (double) (c + 1) / kCols);
            int b0 = (int) std::floor (f0 * fftSize / sr), b1 = (int) std::ceil (f1 * fftSize / sr);
            b0 = std::clamp (b0, 1, numBins - 1); b1 = std::clamp (b1, b0 + 1, numBins);
            float m = -120.0f;
            for (int b = b0; b < b1; ++b) m = std::max (m, magsDb[b]);
            // +3 dB/oct tilt so pink-ish material reads flat (like an engineer's eye)
            raw[c] = m + 3.0f * std::log2 ((float) colHz (c) / 1000.0f);
        }
        for (int c = 0; c < kCols; ++c)
        {
            const float coeff = raw[c] > levelDb[c] ? 0.55f : 0.12f; // fast attack, slow release
            levelDb[c] += coeff * (raw[c] - levelDb[c]);
        }
        // local average over +-0.6 octave (24 cols per octave-ish: 240 cols / ~10 oct)
        const int w = 14;
        for (int c = 0; c < kCols; ++c)
        {
            double s = 0; int n = 0;
            for (int j = std::max (0, c - w); j <= std::min (kCols - 1, c + w); ++j) { s += levelDb[j]; ++n; }
            const float avg = (float) (s / n);
            const float ex = levelDb[c] - avg;
            excessDb[c] = ex;
            const float audible = std::clamp ((levelDb[c] + 72.0f) / 24.0f, 0.0f, 1.0f);
            // ear weighting: the same bump glows brighter where the ear finds it harsher (2.5-9 kHz)
            const float h = std::clamp ((ex - 1.5f) / 9.0f * earWeight (colHz (c)), 0.0f, 1.0f) * audible;
            heat[c] += (h > heat[c] ? 0.35f : 0.06f) * (h - heat[c]);
        }
    }
};
} // namespace subtractive
