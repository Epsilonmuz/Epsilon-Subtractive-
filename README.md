<div align="center">

# EPSILON · SUBTRACTIVE

### Subtractive EQ — *find it, name it, carve it.*

**[▶ Try it in your browser (Web Lab)](https://epsilonmuz.github.io/Epsilon-Subtractive-/)** · **[⬇ Download the installers](https://github.com/Epsilonmuz/Epsilon-Subtractive-/releases/tag/latest)** · **[📖 Printable manual](https://epsilonmuz.github.io/Epsilon-Subtractive-/manual.html)**

<img src="docs/img/plugin.png" alt="Epsilon Subtractive" width="100%">

*VST3 · AU · Standalone · macOS (Intel + Apple Silicon) · Windows · zero latency*

</div>

---

## What it is

Most EQs show you a spectrum and leave you guessing. **Subtractive** tells you *what* you are hearing and *where* it is:

- 🔥 **Heat map** — a live, colour-coded picture of your sound. Calm content stays deep indigo; frequencies that *ring out above their neighbours* glow orange → gold → white-hot.
- 🏷️ **Sound-property names** — every band is named by what too much of that region sounds like: **RUMBLE, BOOM, MUD, BOXY, HONK, NASAL, HARSH, SIBILANCE, FIZZ, HISS.** Drag a band and its name and colour change with it.
- ✂️ **Cut-only by design** — it can never boost. Six bell cuts (0 to −24 dB) plus a Low Cut and a High Cut. You can only make things cleaner.
- 🎯 **Find Hot Spots** — one click listens to the heat map and places up to three gentle, surgical cuts on the worst offenders.

---

## The sound-property map

<img src="docs/img/zone_map.png" alt="Sound-property map" width="100%">

| Zone | Range | Too much sounds… | Typical culprits |
|---|---|---|---|
| 🟣 **RUMBLE** | 20–60 Hz | felt more than heard, eats headroom | mic stand thumps, AC, handling noise, sub-heavy reverbs |
| 🔵 **BOOM** | 60–150 Hz | boomy, fights the kick & 808 | proximity effect on vocals, acoustic guitar body, room modes |
| 🔷 **MUD** | 150–350 Hz | cloudy, blankets the whole mix | piano, guitars, pads and vocals all stacking up here |
| 🟢 **BOXY** | 350–700 Hz | cardboard, small-room | close-miked toms, cheap rooms, snare shells |
| 🟩 **HONK** | 700 Hz–1.5 kHz | telephone, horn-like | vocals through cheap mics, saturated guitars |
| 🟡 **NASAL** | 1.5–2.5 kHz | pinched, congested | some voices, violins, crunchy synths |
| 🟠 **HARSH** | 2.5–5 kHz | piercing, ear-fatigue | bright vocals, distorted guitars, snare crack, hi-hats |
| 🔶 **SIBILANCE** | 5–9 kHz | sharp S / T / SH | vocals (especially compressed), cymbals |
| 🔴 **FIZZ** | 9–14 kHz | brittle, grainy, digital | cheap converters, over-saturated synths, cymbals |
| 💜 **HISS** | 14–20 kHz | noisy, airless | tape, preamps, noisy samples |

---

## Tour of the interface

<img src="docs/img/overview_annotated.png" alt="Annotated interface" width="100%">

| # | Control | What it does |
|---|---|---|
| **1** | **EPSILON · SUBTRACTIVE** | The brand mark. Drag the bottom-right corner of the window to resize (60 %–180 %); everything scales together. |
| **2** | **FIND HOT SPOTS** | Reads the heat map and places up to 3 cuts on the hottest zones (−3 to −9 dB, width matched to how narrow the ring is). Press again to deepen. Never touches RUMBLE (use Low Cut for that). |
| **3** | **HEAT MAP: FULL / LIGHT / OFF** | **Full** = scrolling heat waterfall + hot-spot markers (most detail). **Light** = no waterfall, half the frame rate — for big sessions on older Macs. **Off** = no analysis at all, zero GUI cost. The audio is identical in every mode. |
| **4** | **RESET** | Every band back to 0 dB at its default frequency, filters off, output 0 dB. |
| **5** | **OUTPUT** | Trim −12 to +12 dB. After cutting a lot, nudge it up so you compare at equal loudness (louder always *sounds* better — don't let it fool you). Double-click = 0 dB. |
| **6** | **Heat map display** | Time scrolls downward. **Indigo** = balanced; **magenta → orange → gold → white** = a frequency sticking out above its neighbours. Glowing dots on the floor line mark the live hot spots. Vertical lines that stay bright are resonances — perfect cut targets. |
| **7** | **Band node + live label** | Numbered 1–6, painted in its zone colour, labelled with the sound-property name and the cut amount. The area carved out of the curve is tinted in the colour of whatever you are removing. |
| **8** | **Sound-property strip** | The ten named zones. Each one **glows when that region is hot**. **Click a glowing name** to drop a cut exactly on its hottest frequency. Click again to go deeper. |
| **9** | **LOW CUT card** | High-pass filter (see below). |
| **10** | **Band cards 1–6** | One card per bell cut (see below). Click a card to select its band. |
| **11** | **HIGH CUT card** | Low-pass filter (see below). |
| **12** | **Hint bar** | The mouse moves, always on screen so nobody needs the manual twice. |

### Mouse moves on the graph

| Move | Result |
|---|---|
| **Drag a node** | Left/right = frequency, down = more cut (it stops at 0 dB — this EQ never boosts) |
| **Shift + drag** | Change the cut only, frequency locked |
| **Mouse wheel on a node** (or Alt / right-drag) | Width (Q): narrower ↔ broader |
| **Double-click a node** | Reset that cut to 0 dB |
| **Double-click empty space** | Put the nearest free band right there, cutting to where you clicked |
| **Hover anywhere** | Shows the zone name, the exact frequency and what that zone sounds like |
| **Click a zone name in the strip** | Sculpt that zone automatically |

---

## The band card

<img src="docs/img/band_card.png" alt="Band card explained" width="100%">

| # | Control | Range | Tip |
|---|---|---|---|
| **1** | **Sound-property name** | follows FREQ | If the name surprises you ("HONK? I thought it was harsh"), trust the name and listen again. |
| **2** | **Power** | on / off | Instant A/B for this band alone. Settings are kept while off. |
| **3** | **CUT** | 0 … −24 dB | The coloured arc *fills as you cut*. Most fixes live between −2 and −6 dB. Double-click = 0. |
| **4** | **Cut readout** | — | The exact amount removed right now. |
| **5** | **FREQ** | 20 Hz – 20 kHz | Name and colour of the whole band change as you sweep. Double-click = band default. |
| **6** | **WIDTH (Q)** | 0.3 – 12 | 0.3–1 = broad tone shaping, 2–4 = musical cut, 6–12 = surgical notch for one ringing note. |

Default band positions sit on the classic trouble spots: **90 Hz (BOOM) · 250 Hz (MUD) · 500 Hz (BOXY) · 1 kHz (HONK) · 3.5 kHz (HARSH) · 7 kHz (SIBILANCE).**

## Low Cut & High Cut

<img src="docs/img/filter_card.png" alt="Filter cards explained" width="100%">

| Control | LOW CUT | HIGH CUT |
|---|---|---|
| **Power** | Off by default | Off by default |
| **Frequency** | 20 – 500 Hz (default 30 Hz) | 2 – 20 kHz (default 18 kHz) |
| **Slope** (tap to cycle) | 12 / 24 / 48 dB per octave | 12 / 24 / 48 dB per octave |
| **What it's for** | RUMBLE and stray low end on anything that isn't bass, kick or 808 | HISS, FIZZ, and pushing an element "behind" the mix |

Both are clean Butterworth filters (no bump at the corner, exactly −3 dB at the frequency you set).

---

## Creator tips — how I use it

> **The 30-second clean-up.** Play the loudest part of the track. Wait two seconds for the heat map to settle. Press **FIND HOT SPOTS**. Toggle the power buttons on and off — if the sound gets clearer *without* getting smaller, keep it. If it gets thin, back each cut off by 2 dB.

1. **Cut narrow, boost never.** A narrow (WIDTH 6+) cut of −4 dB on a ringing note does more than a broad −10 dB. If the heat map shows a thin white-hot line, that's a Q 6–10 job.
2. **Mud is a team problem.** On a dense beat, don't carve 250 Hz out of everything. Pick the one or two parts that *don't* need body there (pads, guitars, backing vocals) and cut MUD on those. The lead keeps its warmth.
3. **Low Cut everything that isn't the low end.** Vocals at 80–120 Hz, hats at 300–500 Hz, pads at 150 Hz. Use 12 dB/oct on vocals so it stays natural, 48 dB/oct when you need a wall.
4. **Rap and Latin urban vocals:** a gentle BOXY cut (−2 to −3 dB at ~400–500 Hz, WIDTH 2) + a narrow HARSH cut on whatever rings around 2.5–4 kHz usually beats any amount of top-end boosting. The vocal sounds *brighter* because the honk and harshness are gone.
5. **808s and kicks fighting?** On the 808, look at the BOOM zone while the kick hits. Cut a −3 dB, WIDTH 4 notch where the kick's punch lives (usually 60–100 Hz) on the 808 only.
6. **Sibilance before the de-esser.** A narrow −3 dB cut on the single hottest S frequency (look for the bright SIBILANCE line) lets your de-esser work half as hard.
7. **Sweep to find, then cut.** Not sure where the problem is? Set a band to −12 dB at WIDTH 8 and sweep FREQ slowly. When the problem *disappears*, you found it. Then back the cut off to −3 / −5 dB.
8. **Match the loudness.** After cutting, bring OUTPUT up by roughly half of your biggest cut before you judge. Equal level = honest decision.
9. **Use the names as a vocabulary.** Artist says *"it sounds cheap"*? Look for HONK and FIZZ. *"It's muddy"*? MUD and BOOM. *"It hurts"*? HARSH and SIBILANCE. The strip turns vague feedback into a frequency.

## Tricks

- **Instant "radio" vocal:** LOW CUT 500 Hz @ 48 dB + HIGH CUT 3.5 kHz @ 48 dB. Automate the power buttons for a breakdown.
- **Make room for a vocal without touching the vocal:** put Subtractive on the beat bus and cut 2–3 dB in the vocal's hottest zone (look at the vocal's heat map first, then copy that frequency onto the beat).
- **Telephone the hook in the last bar:** automate Band 4 (HONK) to −24 dB at WIDTH 0.5 and turn Low Cut on — a classic transition.
- **Clean reverb returns:** LOW CUT 250 Hz + HIGH CUT 8 kHz on the reverb bus, then a MUD cut. Reverb stops washing out the mix.
- **Heat map as a meter on the master:** put Subtractive at the end of the master with all cuts at 0 dB and HEAT MAP: FULL. It changes nothing in the sound and shows you every ringing frequency in the whole mix.
- **Big sessions on an Intel Mac:** HEAT MAP: LIGHT on every instance except the one you're working on.

---

## Web Lab — test it in your browser

<img src="docs/img/lab_desktop_after.png" alt="Web Lab" width="72%"> <img src="docs/img/lab_phone_after.png" alt="Web Lab on iPhone" width="24%">

**[Open the Web Lab →](https://epsilonmuz.github.io/Epsilon-Subtractive-/)** — same filter maths and heat-map logic as the plugin, running in your browser (works on iPhone too).

- **▶ PLAY** a built-in demo: *Muddy beat* (boxy 480 Hz + ringing 3.15 kHz on purpose), *Harsh vocal-ish*, or *Pink noise*.
- **Load your song…** to test on your own track (nothing is uploaded — it stays on your device).
- **Mic** to analyse a live source (use headphones).
- **BYPASS** for instant before/after.
- On a phone: drag nodes with one finger, **pinch** a selected node for width, double-tap to reset or add.

---

## Install (no build needed)

1. Download the installer for your system from **[Releases → latest](https://github.com/Epsilonmuz/Epsilon-Subtractive-/releases/tag/latest)**.
2. **Mac:** open `Epsilon-Subtractive-macOS.pkg`. It puts the VST3 in `/Library/Audio/Plug-Ins/VST3`, the AU in `/Library/Audio/Plug-Ins/Components` and the app in `/Applications`. If macOS blocks it, right-click → **Open**, or run the `xattr` line in `INSTALL.txt`.
3. **Windows:** run `Install-Epsilon-Subtractive.bat` as administrator (copies to `C:\Program Files\Common Files\VST3`).
4. Rescan plugins in your DAW. In **FL Studio**: *Options → Manage plugins → Find more plugins*, then star *Epsilon Subtractive* under Effects.

## Build it yourself (Projucer)

1. Open **`EpsilonSubtractive.jucer`** — JUCE 9.0.5 is bundled in `JUCE/`, all code is already in.
2. Pick the Xcode (macOS) or Visual Studio 2022 exporter → **Save and open in IDE** → Build. Debug is optimised (-O3) so it runs smoothly while you test.

Or with CMake: `cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build`.

## Tests

Every push runs on GitHub Actions (macOS + Linux):

| Test | What it proves |
|---|---|
| `engine_test` | Cuts measure exactly what the display says (−9 dB → −9.00 dB) at 44.1 / 48 / 96 kHz · filters hit −3 dB at the corner · it **never boosts** (200 random settings) · automation storm stays stable · CPU ≈ 0.6 % of one core with every band and both 48 dB filters on |
| `ui_snapshot` | Builds the real editor, plays a test mix with a ringing 3.15 kHz and a boxy 480 Hz, presses FIND HOT SPOTS and checks it cut **HARSH** and **BOXY**, renders the screenshots above, times a full repaint, and checks session save / reload |
| `pluginval` | Strictness 5 on the VST3 and AU |
| Web Lab | Headless Chrome on desktop and iPhone sizes, plays the demo, presses FIND HOT SPOTS, fails on any JS error |

---

<div align="center"><sub>EPSILON · Infinitely curious. — made by Edison</sub></div>
