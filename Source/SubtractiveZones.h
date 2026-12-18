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
    const char* sources;  // what usually causes it
    const char* fix;      // how to treat it
    const char* instruments; // which instruments and synths hold energy here
    float earWeight;      // how much the ear notices a bump here (drives heat brightness)
};

static constexpr Zone kZones[] = {
    { "RUMBLE", "Sub-sonic rumble, mic stand thumps, HVAC", 20.0f, 60.0f, 0xff6f5bd6,
      "Mic stands, footsteps, air conditioning, handling noise, wind, sub-heavy reverb tails.",
      "Turn on LOW CUT at 30-80 Hz (24 dB/oct) on everything that is not kick, bass or 808.",
      "808 sub tail, sub bass, kick sub-thump, synth sub oscillators, pipe organ pedals, low drones and risers.", 0.55f },
    { "BOOM", "Boomy low end that swamps the kick and 808", 60.0f, 150.0f, 0xff4f7cf0,
      "Proximity effect (singing close to the mic), acoustic guitar bodies, room modes, two low-end sounds stacked.",
      "Cut 2-4 dB with WIDTH 1.5-3 on the sound that does not own the low end. Try DYNAMIC so it only ducks on the boomy notes.",
      "Kick body, 808 and bass fundamentals, bass guitar, low toms, cello and piano low notes, analog bass synths (Moog, TB-style).", 0.7f },
    { "MUD", "Muddy, cloudy, blankets the mix", 150.0f, 350.0f, 0xff2fa7e0,
      "Pianos, guitars, pads and vocals all piling up around 200-300 Hz; untreated rooms.",
      "Cut 2-4 dB on the supporting parts (pads, guitars, backing vocals), WIDTH 1-2. Keep it on the lead.",
      "Snare body, toms, piano left hand, acoustic and electric guitar body, male vocal chest, warm pads, Rhodes, strings.", 0.8f },
    { "BOXY", "Boxy, cardboard, small-room sound", 350.0f, 700.0f, 0xff26c2a4,
      "Small rooms, close-miked drums, cheap mics, snare and tom shells.",
      "Narrow cut (WIDTH 3-5) of 2-5 dB on the hottest point. Sweep with LISTEN to find it.",
      "Snare and tom shells, kick beater 'cardboard', acoustic guitar, vocals (room tone), trombone, saw-wave leads.", 0.9f },
    { "HONK", "Honky, nasal-horn, telephone mid", 700.0f, 1500.0f, 0xff6ccf5a,
      "Vocals through budget mics, distorted guitars, horns, over-compressed mids.",
      "Cut 2-4 dB, WIDTH 2-3. The track will sound more expensive, not quieter.",
      "Vocal fundamentals and nasal tone, electric guitar mids, horns and brass, piano mids, square/saw synth leads, vocal chops.", 1.0f },
    { "NASAL", "Nasal, pinched, congested", 1500.0f, 2500.0f, 0xffc8d43c,
      "Some voices, violins, crunchy synths, phone-like recordings.",
      "Narrow cut (WIDTH 4-6) of 2-4 dB. DYNAMIC works well on voices that only get nasal on some words.",
      "Vocal clarity and nasal edge, violin, trumpet, guitar pick attack, kick click, plucks and bell synths, accordion.", 1.2f },
    { "HARSH", "Harsh, piercing, ear-fatigue", 2500.0f, 5000.0f, 0xfff2a531,
      "Bright vocals, distorted guitars, snare crack, hi-hats, cheap reverbs. The ear is most sensitive here.",
      "Find the single ringing note with LISTEN, then cut 3-6 dB at WIDTH 5-10. Use DYNAMIC if it only hurts when loud.",
      "Vocal presence, snare crack, distorted guitars, hi-hats, brass bite, supersaw leads, FM and bell synths, piano hammer.", 1.45f },
    { "SIBILANCE", "Sibilance - sharp S, T and SH sounds", 5000.0f, 9000.0f, 0xfff26a3d,
      "Vocals (especially after compression), cymbals, bright mics.",
      "DYNAMIC band at the hottest S frequency, WIDTH 4-6, CUT -6 to -9 dB, THRESHOLD so it only moves on the S sounds: a de-esser.",
      "Vocal S/T/SH, hi-hats, shakers, cymbals, tambourine, acoustic guitar strings, bright plucks and arps.", 1.3f },
    { "FIZZ", "Fizz, brittle cymbals, digital grit", 9000.0f, 14000.0f, 0xffeb4f7a,
      "Cheap converters, over-saturated synths, MP3-like artefacts, cymbals.",
      "Gentle cut 2-3 dB at WIDTH 1-2, or HIGH CUT at 12-14 kHz (12 dB/oct) on background parts.",
      "Cymbals and ride, hi-hat sizzle, string bow noise, distorted synth harmonics, vinyl crackle, bitcrushed sounds.", 1.0f },
    { "HISS", "Hiss and noise above the air band", 14000.0f, 22000.0f, 0xffc75ce0,
      "Tape, noisy preamps, old samples, amp noise.",
      "HIGH CUT at 14-16 kHz (12 or 24 dB/oct). On a lead vocal, leave the air and cut only the hiss.",
      "Vocal air and breath, cymbal shimmer, reverb tails, tape and preamp noise, noise-layer synths, risers' top end.", 0.8f },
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
