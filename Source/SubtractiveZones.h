#pragma once
// Epsilon Subtractive — the "sound property" map.
// Every frequency region has a name an engineer would use for what it sounds like
// when there is too much of it, plus a colour used across the whole UI.

#include <cmath>
#include <cstdint>

namespace subtractive
{
struct Zone
{
    const char* name;     // what too much of this region sounds like
    const char* hint;     // one-line description shown on hover
    float lo, hi;         // Hz
    uint32_t colour;      // 0xAARRGGBB
};

static constexpr Zone kZones[] = {
    { "RUMBLE",    "Sub-sonic rumble, mic stand thumps, HVAC",        20.0f,    60.0f,   0xff6f5bd6 },
    { "BOOM",      "Boomy low end that swamps the kick and 808",      60.0f,    150.0f,  0xff4f7cf0 },
    { "MUD",       "Muddy, cloudy, blankets the mix",                 150.0f,   350.0f,  0xff2fa7e0 },
    { "BOXY",      "Boxy, cardboard, small-room sound",               350.0f,   700.0f,  0xff26c2a4 },
    { "HONK",      "Honky, nasal-horn, telephone mid",                700.0f,   1500.0f, 0xff6ccf5a },
    { "NASAL",     "Nasal, pinched, congested",                       1500.0f,  2500.0f, 0xffc8d43c },
    { "HARSH",     "Harsh, piercing, ear-fatigue",                    2500.0f,  5000.0f, 0xfff2a531 },
    { "SIBILANCE", "Sibilance — sharp S, T and SH sounds",            5000.0f,  9000.0f, 0xfff26a3d },
    { "FIZZ",      "Fizz, brittle cymbals, digital grit",             9000.0f,  14000.0f,0xffeb4f7a },
    { "HISS",      "Hiss and noise above the air band",               14000.0f, 22000.0f,0xffc75ce0 },
};
static constexpr int kNumZones = (int) (sizeof (kZones) / sizeof (kZones[0]));

inline int zoneIndexFor (float hz) noexcept
{
    for (int i = 0; i < kNumZones; ++i)
        if (hz < kZones[i].hi) return i;
    return kNumZones - 1;
}

inline const Zone& zoneFor (float hz) noexcept { return kZones[zoneIndexFor (hz)]; }

// Display range
static constexpr float kMinHz = 20.0f, kMaxHz = 20000.0f;
inline float hzToNorm (float hz) noexcept { return std::log (hz / kMinHz) / std::log (kMaxHz / kMinHz); }
inline float normToHz (float n)  noexcept { return kMinHz * std::pow (kMaxHz / kMinHz, n); }

// Heat palette: deep night -> indigo -> magenta -> ember -> gold -> white-hot
inline uint32_t heatColour (float v) noexcept
{
    static constexpr float stops[][4] = {
        { 0.00f,  12,  14,  22 },
        { 0.18f,  38,  30,  92 },
        { 0.38f, 128,  36, 140 },
        { 0.58f, 226,  72,  66 },
        { 0.78f, 250, 170,  40 },
        { 1.00f, 255, 248, 210 },
    };
    if (v <= 0.0f) v = 0.0f;
    if (v >= 1.0f) v = 1.0f;
    int i = 0;
    while (i < 4 && v > stops[i + 1][0]) ++i;
    const float t = (v - stops[i][0]) / (stops[i + 1][0] - stops[i][0]);
    auto ch = [&] (int c) { return (uint32_t) (stops[i][c] + t * (stops[i + 1][c] - stops[i][c]) + 0.5f); };
    return 0xff000000u | (ch (1) << 16) | (ch (2) << 8) | ch (3);
}
} // namespace subtractive
