// Epsilon Subtractive — engine render tests (no JUCE needed)
// g++ -O3 -std=c++17 -I../Source engine_test.cpp -o engine_test && ./engine_test
#include "SubtractiveEngine.h"
#include "SubtractiveZones.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace subtractive;
static int failures = 0;
#define CHECK(cond, ...) do { if (!(cond)) { std::printf ("FAIL: " __VA_ARGS__); std::printf ("\n"); ++failures; } else { std::printf ("ok:   " __VA_ARGS__); std::printf ("\n"); } } while (0)

// Measure steady-state gain (dB) of the engine at frequency f
static double measure (Engine& e, double sr, double f)
{
    e.reset();
    const int n = (int) sr; std::vector<float> L (n), R (n);
    for (int i = 0; i < n; ++i) L[i] = R[i] = (float) std::sin (2 * M_PI * f * i / sr) * 0.5f;
    float* ch[2] = { L.data(), R.data() };
    for (int s = 0; s < n; s += 512) { float* p[2] = { ch[0] + s, ch[1] + s }; e.process (p, 2, std::min (512, n - s)); }
    double acc = 0; int cnt = 0;
    for (int i = n / 2; i < n; ++i) { acc += (double) L[i] * L[i]; ++cnt; }
    return 20 * std::log10 (std::sqrt (acc / cnt) / (0.5 / std::sqrt (2.0)));
}

int main()
{
    for (double sr : { 44100.0, 48000.0, 96000.0 })
    {
        std::printf ("--- %.0f Hz\n", sr);
        Engine e; Params p;
        for (int b = 0; b < kNumBands; ++b) { p.band[b].freq = kDefaultBandHz[b]; p.band[b].q = kDefaultBandQ[b]; }
        e.setParams (p); e.prepare (sr, 512);
        CHECK (std::abs (measure (e, sr, 1000)) < 0.05, "flat when all cuts at 0 dB (%.3f dB)", measure (e, sr, 1000));

        p.band[1].cutDb = -9.0f; p.band[1].freq = 250.0f;
        e.setParams (p); e.prepare (sr, 512);
        const double g = measure (e, sr, 250);
        CHECK (std::abs (g + 9.0) < 0.3, "MUD band -9 dB at 250 Hz measures %.2f dB", g);
        const double g2 = measure (e, sr, 4000);
        CHECK (std::abs (g2) < 0.2, "4 kHz untouched by 250 Hz cut (%.2f dB)", g2);
        const double model = Engine::responseDb (p, sr, 250);
        CHECK (std::abs (model - g) < 0.3, "display curve matches audio (%.2f vs %.2f)", model, g);

        p.band[1].cutDb = 0; p.lowCutOn = true; p.lowCutHz = 100; p.lowCutSlope = 1;
        e.setParams (p); e.prepare (sr, 512);
        const double lc = measure (e, sr, 25);
        CHECK (lc < -40, "Low Cut 100 Hz 24 dB/oct removes 25 Hz (%.1f dB)", lc);
        const double lc3 = measure (e, sr, 100);
        CHECK (std::abs (lc3 + 3.0) < 0.4, "Low Cut is -3 dB at corner (%.2f)", lc3);

        p.lowCutOn = false; p.highCutOn = true; p.highCutHz = 8000; p.highCutSlope = 2;
        e.setParams (p); e.prepare (sr, 512);
        const double hc = measure (e, sr, 16000);
        CHECK (hc < -40, "High Cut 8 kHz 48 dB/oct removes 16 kHz (%.1f dB)", hc);

        // Never boosts: any setting stays <= 0 dB + output
        Params r; std::mt19937 rng (7);
        std::uniform_real_distribution<float> u (0, 1);
        double worst = -999;
        for (int t = 0; t < 200; ++t)
        {
            for (auto& b : r.band) { b.freq = normToHz (u (rng)); b.cutDb = -24 * u (rng); b.q = 0.3f + 11.7f * u (rng); }
            for (int k = 0; k < 64; ++k) worst = std::max (worst, Engine::responseDb (r, sr, normToHz (k / 63.0f)));
        }
        CHECK (worst < 0.01, "subtractive only: never boosts (max %.4f dB)", worst);

        // Automation storm: no NaN / blow-up
        Engine s; Params q; s.prepare (sr, 512);
        std::vector<float> L (512), R (512); bool finite = true; float peak = 0;
        std::mt19937 rr (3); std::normal_distribution<float> nd (0, 0.3f);
        for (int blk = 0; blk < 2000; ++blk)
        {
            for (auto& b : q.band) { b.freq = normToHz (u (rng)); b.cutDb = -24 * u (rng); b.q = 0.3f + 11.7f * u (rng); b.on = u (rng) > 0.2f; }
            q.lowCutOn = u (rng) > 0.5f; q.lowCutHz = 20 + 400 * u (rng); q.lowCutSlope = blk % 3;
            q.highCutOn = u (rng) > 0.5f; q.highCutHz = 2000 + 18000 * u (rng); q.highCutSlope = (blk / 3) % 3;
            s.setParams (q);
            for (int i = 0; i < 512; ++i) L[i] = R[i] = nd (rr);
            float* ch[2] = { L.data(), R.data() }; s.process (ch, 2, 512);
            for (float v : L) { finite &= std::isfinite (v); peak = std::max (peak, std::abs (v)); }
        }
        CHECK (finite && peak < 4.0f, "automation storm stays stable (peak %.2f)", peak);
    }

    // Zones cover the range in order
    bool ordered = true;
    for (int i = 1; i < kNumZones; ++i) ordered &= kZones[i].lo == kZones[i - 1].hi;
    CHECK (ordered, "sound-property zones are contiguous 20 Hz - 22 kHz");
    CHECK (std::string (zoneFor (250).name) == "MUD" && std::string (zoneFor (6500).name) == "SIBILANCE", "250 Hz = MUD, 6.5 kHz = SIBILANCE");

    // Heat analyzer finds a resonance
    {
        const int N = 4096; const double sr = 48000; std::vector<float> mags (N / 2);
        for (int k = 0; k < N / 2; ++k)
        {
            const double f = std::max (1.0, k * sr / N);
            mags[k] = (float) (-30 - 3 * std::log2 (f / 1000) + (std::abs (f - 3150) < 60 ? 14 : 0));
        }
        HeatAnalyzer h; for (int i = 0; i < 40; ++i) h.update (mags.data(), N / 2, sr, N);
        int best = 0; for (int c = 0; c < HeatAnalyzer::kCols; ++c) if (h.heat[c] > h.heat[best]) best = c;
        CHECK (std::abs (HeatAnalyzer::colHz (best) - 3150) < 250 && h.heat[best] > 0.5f,
               "heat map finds a 3.15 kHz ring (peak col %.0f Hz, heat %.2f) in zone %s", HeatAnalyzer::colHz (best), h.heat[best], zoneFor (HeatAnalyzer::colHz (best)).name);
    }

    // Performance: all 6 bands + both 48 dB/oct cuts, stereo, 48 kHz
    {
        Engine e; Params p;
        for (int b = 0; b < kNumBands; ++b) { p.band[b].freq = kDefaultBandHz[b]; p.band[b].cutDb = -6; }
        p.lowCutOn = p.highCutOn = true; p.lowCutSlope = p.highCutSlope = 2;
        e.setParams (p); e.prepare (48000, 512);
        std::vector<float> L (512, 0.1f), R (512, 0.1f); float* ch[2] = { L.data(), R.data() };
        const int blocks = 48000 * 20 / 512;
        auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < blocks; ++i) e.process (ch, 2, 512);
        const double secs = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count();
        const double cpu = 100.0 * secs / 20.0;
        std::printf ("perf: 20 s of stereo audio in %.3f s = %.2f%% of one core\n", secs, cpu);
        CHECK (cpu < 5.0, "worst-case CPU under 5%% of one core (%.2f%%)", cpu);
    }

    std::printf (failures ? "\n%d FAILURE(S)\n" : "\nALL ENGINE TESTS PASSED\n", failures);
    return failures ? 1 : 0;
}
