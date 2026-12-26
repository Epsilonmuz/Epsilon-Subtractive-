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
- 🎧 **LISTEN (frequency isolator)** — solo just the slice of sound any band is working on, so you hear exactly what you are about to remove.
- 🌊 **DYNAMIC (dynamic EQ)** — any band can cut only when that frequency gets too loud, with its own THRESHOLD. A de-esser for every zone.
- ❓ **Built-in HELP** — press **?** for every sound property: what it sounds like, what causes it, which instruments and synths live there, and how to fix it.

---

## The sound-property map

<img src="docs/img/zone_map.png" alt="Sound-property map" width="100%">

**The brighter the colour, the harsher the problem.** Heat measures how far a frequency rings out above its neighbours, then weights it by how sensitive your ear is there. So the same bump glows brightest in **HARSH (×1.45)**, **SIBILANCE (×1.3)** and **NASAL (×1.2)**, and calmer in **MUD (×0.8)** or **RUMBLE (×0.55)**, where the ear forgives more.

### Help: every sound property

The same guide is inside the plugin (press **?**) and in the Web Lab.

| Property | Range | Sounds like · usually caused by | Instruments & synths that live here | How to fix it |
|---|---|---|---|---|
| 🟣 **RUMBLE** | 20 Hz – 60 Hz | **Sub-sonic rumble, mic stand thumps, HVAC.** Mic stands, footsteps, air conditioning, handling noise, wind, sub-heavy reverb tails. | 808 sub tail, sub bass, kick sub-thump, synth sub oscillators, pipe organ pedals, low drones and risers. | Turn on LOW CUT at 30-80 Hz (24 dB/oct) on everything that is not kick, bass or 808. |
| 🔵 **BOOM** | 60 Hz – 150 Hz | **Boomy low end that swamps the kick and 808.** Proximity effect (singing close to the mic), acoustic guitar bodies, room modes, two low-end sounds stacked. | Kick body, 808 and bass fundamentals, bass guitar, low toms, cello and piano low notes, analog bass synths (Moog, TB-style). | Cut 2-4 dB with WIDTH 1.5-3 on the sound that does not own the low end. Try DYNAMIC so it only ducks on the boomy notes. |
| 🔷 **MUD** | 150 Hz – 350 Hz | **Muddy, cloudy, blankets the mix.** Pianos, guitars, pads and vocals all piling up around 200-300 Hz; untreated rooms. | Snare body, toms, piano left hand, acoustic and electric guitar body, male vocal chest, warm pads, Rhodes, strings. | Cut 2-4 dB on the supporting parts (pads, guitars, backing vocals), WIDTH 1-2. Keep it on the lead. |
| 🟢 **BOXY** | 350 Hz – 700 Hz | **Boxy, cardboard, small-room sound.** Small rooms, close-miked drums, cheap mics, snare and tom shells. | Snare and tom shells, kick beater 'cardboard', acoustic guitar, vocals (room tone), trombone, saw-wave leads. | Narrow cut (WIDTH 3-5) of 2-5 dB on the hottest point. Sweep with LISTEN to find it. |
| 🟩 **HONK** | 700 Hz – 1.5 kHz | **Honky, nasal-horn, telephone mid.** Vocals through budget mics, distorted guitars, horns, over-compressed mids. | Vocal fundamentals and nasal tone, electric guitar mids, horns and brass, piano mids, square/saw synth leads, vocal chops. | Cut 2-4 dB, WIDTH 2-3. The track will sound more expensive, not quieter. |
| 🟡 **NASAL** | 1.5 kHz – 2.5 kHz | **Nasal, pinched, congested.** Some voices, violins, crunchy synths, phone-like recordings. | Vocal clarity and nasal edge, violin, trumpet, guitar pick attack, kick click, plucks and bell synths, accordion. | Narrow cut (WIDTH 4-6) of 2-4 dB. DYNAMIC works well on voices that only get nasal on some words. |
| 🟠 **HARSH** | 2.5 kHz – 5 kHz | **Harsh, piercing, ear-fatigue.** Bright vocals, distorted guitars, snare crack, hi-hats, cheap reverbs. The ear is most sensitive here. | Vocal presence, snare crack, distorted guitars, hi-hats, brass bite, supersaw leads, FM and bell synths, piano hammer. | Find the single ringing note with LISTEN, then cut 3-6 dB at WIDTH 5-10. Use DYNAMIC if it only hurts when loud. |
| 🔶 **SIBILANCE** | 5 kHz – 9 kHz | **Sibilance — sharp S, T and SH sounds.** Vocals (especially after compression), cymbals, bright mics. | Vocal S/T/SH, hi-hats, shakers, cymbals, tambourine, acoustic guitar strings, bright plucks and arps. | DYNAMIC band at the hottest S frequency, WIDTH 4-6, CUT -6 to -9 dB, THRESHOLD so it only moves on the S sounds: a de-esser. |
| 🔴 **FIZZ** | 9 kHz – 14 kHz | **Fizz, brittle cymbals, digital grit.** Cheap converters, over-saturated synths, MP3-like artefacts, cymbals. | Cymbals and ride, hi-hat sizzle, string bow noise, distorted synth harmonics, vinyl crackle, bitcrushed sounds. | Gentle cut 2-3 dB at WIDTH 1-2, or HIGH CUT at 12-14 kHz (12 dB/oct) on background parts. |
| 💜 **HISS** | 14 kHz – 20 kHz | **Hiss and noise above the air band.** Tape, noisy preamps, old samples, amp noise. | Vocal air and breath, cymbal shimmer, reverb tails, tape and preamp noise, noise-layer synths, risers' top end. | HIGH CUT at 14-16 kHz (12 or 24 dB/oct). On a lead vocal, leave the air and cut only the hiss. |

<img src="docs/img/plugin_help.png" alt="Help panel inside the plugin" width="100%">

---|---|---|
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
| **1** | **EPSILON · SUBTRACTIVE** | The brand mark. Drag the bottom-right corner to resize the window (60 %–180 %); everything scales together. |
| **2** | **FIND HOT SPOTS** | Reads the heat map and places up to 3 cuts on the hottest zones (−3 to −9 dB, width matched to how narrow the ring is). Press again to go deeper. Never touches RUMBLE (use Low Cut for that). |
| **3** | **HEAT MAP: FULL / LIGHT / OFF** | **Full** = scrolling heat waterfall + hot-spot markers. **Light** = no waterfall, half the frame rate, for big sessions on older Macs. **Off** = no analysis, zero GUI cost. The sound is identical in every mode. |
| **4** | **RESET** | Every band back to 0 dB at its default frequency, dynamics and LISTEN off, filters off, output 0 dB. |
| **5** | **? (HELP)** | Opens the guide to all 10 sound properties: what they sound like, causes, instruments & synths, and fixes. Click anywhere to close. |
| **6** | **OUTPUT** | Trim −12 to +12 dB. After cutting, nudge it up so you compare at equal loudness (louder always *sounds* better). Double-click = 0 dB. |
| **7** | **Heat map display** | Time scrolls downward. **Indigo** = balanced; **magenta → orange → gold → white** = a frequency ringing out, brighter the harsher it is to the ear. Glowing dots on the floor line are the live hot spots. A bright vertical line that stays = a resonance to cut. |
| **8** | **Band node + live label** | Numbered 1–6 in its zone colour, labelled with the sound-property name and cut. A **dynamic** band gets a ring and a rail: the rail fills to the cut happening right now (label shows *DYN live / max*). The carved area is tinted in the colour of what you are removing. |
| **9** | **Sound-property strip** | The ten named zones. Each **glows when that region is hot**. **Click a glowing name** to drop a cut right on its hottest frequency; click again to go deeper. |
| **10** | **LOW CUT card** | High-pass filter (see below). |
| **11** | **Band cards 1–6** | One card per bell cut (see below). Click a card to select its band. |
| **12** | **LISTEN** | Frequency isolator: hear only this band's slice of the sound. The graph darkens everything outside it and shows *LISTENING · NAME*. Click again (or another band's LISTEN) to switch. |
| **13** | **DYNAMIC** | Dynamic EQ for this band: the cut only happens when the band gets louder than THRESH. |
| **14** | **THRESH** | The dynamic threshold, −60 to 0 dB. The cut starts here and reaches the full CUT 6 dB above. |
| **15** | **HIGH CUT card** | Low-pass filter (see below). |
| **16** | **Hint bar** | The mouse moves, always on screen. |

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
| **7** | **THRESH** | −60 … 0 dB | Only active with DYNAMIC. Start at −30, then lower it until the cut moves only on the loud, nasty moments. |
| **8** | **LISTEN** | on / off | The frequency isolator. Turn it on, sweep FREQ until the ugly sound is loudest, turn it off, then cut. |
| **9** | **DYNAMIC** | on / off | Turns the band into a dynamic EQ. The readout becomes *live / max* and the node shows a rail of the live cut. |

### LISTEN — the frequency isolator

<img src="docs/img/plugin_listen.png" alt="LISTEN isolating the BOXY band" width="100%">

LISTEN plays **only the slice of the incoming sound that the band covers** (a band-pass at the band's FREQ and WIDTH, taken *before* any cutting), so you hear the problem on its own. It fades in and out smoothly, and only one band can listen at a time.

**How to use it:** press LISTEN → turn WIDTH up (6–8) for a narrow slice → sweep FREQ slowly → when the ugly ring is loudest, stop → turn LISTEN off → pull CUT down until it's gone, then back off 1–2 dB.

### DYNAMIC — the dynamic EQ

A normal cut is always on. A **dynamic** cut follows the music: the band has its own level detector (listening to the incoming sound in that band, 4 ms attack / 90 ms release). Below **THRESH** nothing happens; 6 dB above THRESH the full **CUT** is applied; in between it scales smoothly.

Great for: **sibilance** that only bites on S sounds, a **boomy** note that only rings on one bass note, **harshness** that only appears when the singer pushes, a **guitar** that gets honky on loud strums. The rest of the time the sound stays untouched and full.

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
6. **Your own de-esser.** Band on the brightest SIBILANCE line, WIDTH 5, CUT −8 dB, **DYNAMIC** on, lower THRESH until the readout only moves on the S sounds.
7. **Find it with LISTEN.** Not sure where the problem is? Press LISTEN, WIDTH 8, and sweep FREQ. When the ugly sound jumps out, that's it. Turn LISTEN off and cut −3 to −5 dB there.
8. **Match the loudness.** After cutting, bring OUTPUT up by roughly half of your biggest cut before you judge. Equal level = honest decision.
9. **Use the names as a vocabulary.** Artist says *"it sounds cheap"*? Look for HONK and FIZZ. *"It's muddy"*? MUD and BOOM. *"It hurts"*? HARSH and SIBILANCE. The strip turns vague feedback into a frequency.

## Tricks

- **Instant "radio" vocal:** LOW CUT 500 Hz @ 48 dB + HIGH CUT 3.5 kHz @ 48 dB. Automate the power buttons for a breakdown.
- **Make room for a vocal without touching the vocal:** put Subtractive on the beat bus and cut 2–3 dB in the vocal's hottest zone (look at the vocal's heat map first, then copy that frequency onto the beat).
- **Telephone the hook in the last bar:** automate Band 4 (HONK) to −24 dB at WIDTH 0.5 and turn Low Cut on — a classic transition.
- **Clean reverb returns:** LOW CUT 250 Hz + HIGH CUT 8 kHz on the reverb bus, then a MUD cut. Reverb stops washing out the mix.
- **Heat map as a meter on the master:** put Subtractive at the end of the master with all cuts at 0 dB and HEAT MAP: FULL. It changes nothing in the sound and shows you every ringing frequency in the whole mix.
- **Dynamic mud control on the beat bus:** MUD band −4 dB, WIDTH 1.5, DYNAMIC on. It only cleans up when everything plays at once (the chorus) and leaves the sparse parts warm.
- **Duck the 808 only when the kick hits:** on the 808, BOOM band at the kick's punch frequency, DYNAMIC on, THRESH just under the kick hits. It behaves like a frequency-specific sidechain without any routing.
- **Big sessions on an Intel Mac:** HEAT MAP: LIGHT on every instance except the one you're working on.

---

## Web Lab — test it in your browser

<img src="docs/img/lab_desktop_after.png" alt="Web Lab, LISTEN isolating BOXY and HARSH riding dynamically" width="72%"> <img src="docs/img/lab_phone_help.png" alt="Web Lab help on iPhone" width="24%">

**[Open the Web Lab →](https://epsilonmuz.github.io/Epsilon-Subtractive-/)** — same filter maths and heat-map logic as the plugin, running in your browser (works on iPhone too).

- **▶ PLAY** a built-in demo: *Muddy beat* (boxy 480 Hz + ringing 3.15 kHz on purpose), *Harsh vocal-ish*, or *Pink noise*.
- **Load your song…** to test on your own track (nothing is uploaded — it stays on your device).
- **Mic** to analyse a live source (use headphones).
- **BYPASS** for instant before/after, **LISTEN** and **DYNAMIC** on every band, and **? HELP** with the full sound-property guide.
- On a phone: drag nodes with one finger, **pinch** a selected node for width, double-tap to reset or add.

---

## Install (no build needed)

1. Download the installer for your system from **[Releases → latest](https://github.com/Epsilonmuz/Epsilon-Subtractive-/releases/tag/latest)**.
2. **Mac:** open `Epsilon-Subtractive-macOS.pkg`. It puts the VST3 in `/Library/Audio/Plug-Ins/VST3`, the AU in `/Library/Audio/Plug-Ins/Components` and the app in `/Applications`. If macOS blocks it, right-click → **Open**, or run the `xattr` line in `INSTALL.txt`. Needs macOS 12 or newer. The **manual** (`Epsilon-Subtractive-Manual.html`) is on the same download page.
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
| `engine_test` | Cuts measure exactly what the display says (−9 dB → −9.00 dB) at 44.1 / 48 / 96 kHz · filters hit −3 dB at the corner · **DYNAMIC** leaves a quiet note alone and cuts a loud one by exactly −12 dB · **LISTEN** passes the band at 0 dB and pushes 10× away down 26 dB · it **never boosts** (200 random settings) · automation storm stays stable · ear weighting makes HARSH brighter than MUD · CPU ≈ 0.5 % of one core with 6 dynamic bands and both 48 dB filters |
| `ui_snapshot` | Builds the real editor, plays a test mix with a ringing 3.15 kHz and a boxy 480 Hz, presses FIND HOT SPOTS and checks it cut **HARSH** and **BOXY**, turns DYNAMIC and LISTEN on, opens HELP, renders the screenshots in this manual, times a full repaint, and checks session save / reload |
| `pluginval` | Strictness 5 on the VST3 and AU |
| Web Lab | Headless Chrome at desktop and iPhone size: plays the demo, FIND HOT SPOTS, DYNAMIC riding, LISTEN isolating, HELP showing all 10 properties, no JS errors |

---

<div align="center"><sub>EPSILON · Infinitely curious. — made by Edison</sub></div>
