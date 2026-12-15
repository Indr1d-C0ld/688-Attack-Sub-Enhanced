# C8. Audio

*Author: disassembler session. Review of 28/10/2026 (sonar block 3 recordings). Status: reviewed (editor: kit).*

## 1. What it is for

It lets you hear the sea as the boat hears it. On the **headphones**, at the sonar station, you listen to the steered
beam: beating screws, machinery lines, a whale, rain on the surface. **Aboard**, without headphones, you hear what
comes through the hull: the ping of whoever is hunting you, like gravel on the hull, a nearby explosion, your own
machinery, seas slamming at periscope depth. Sound is not a separate effect: it comes from the same acoustic model as
detection (chapters C1-C4), so what you hear is what is there. And you can listen to it as in 1989, with the 4-bit
sample rendering or the Sound Blaster one.

## 2. The model

All the computation is in `nucleo`, pure and deterministic; the device is separate (`piattaforma/audio.hpp`). With no
device the game is silent and nothing else changes.

### 2.1 The output

`UscitaAudio` (`piattaforma/audio.hpp`): a mono SDL3 floating-point stream on the default device, with the driver
chosen at startup (pipewire, pulseaudio, alsa, sndio). The `--audio` option chooses the rendering: `piena` (full),
`sound_blaster`, `originale` (original), or `spento` (off).

**Sound has its own thread.** The samples are requested by the device (`UscitaAudio::tira`,
`RegiaAudio::produci_dal_filo`), not by the frame loop: a long frame does not interrupt music, effects and Classic
sounds. They come out about 80 ms earlier than they used to (**ESTIMATE**: it depends on the device). Games do not
change. Disk access stays on the frame thread (`aggiorna_brano`).

### 2.2 The mixer

`Mixer` (`nucleo/mixer_audio.hpp`) has three channels: **headphones**, **aboard**, **interface**. Each receives blocks
at its own sample rate, continuously resampled (linear interpolation with the phase carried from one block to the
next) to the output rate, 48 kHz. Then the volumes and the **rendering**:
- **full**: no alteration;
- **original**: like the samples in the 1989 executable, 4-bit PCM (16 levels) held at 5.5 kHz with no anti-aliasing
  filter, as it was on the PC speaker, the Tandy or the Covox;
- **Sound Blaster**: 8 bits (256 levels) held at 22,050 or 11,025 Hz with no anti-aliasing, like the SB 1.0, plus a
  light low-pass.

With an even number of levels no step falls on zero: silence would end up on the rest level, +1/15 with 16 levels.
The period cards had AC-coupled outputs, which removed the DC component. Here the two period renderings go through a
one-pole high-pass at 10 Hz (ESTIMATE), started from the rest level (`ParametriMixer::accoppiamento_alternata`).
Silence comes out at exactly zero from the first sample and a sine has zero mean. Shifting the steps removed the DC
from silence but put it into every signal.

### 2.3 The headphones

`CuffiaSonar` (`nucleo/ascolto.hpp`) plays the steered beam in real time, on the `GeneratoreSpettrale`:
- **colored noise**: the beam spectrum without the lines (`spettro_continuo`, chapter C5) gives the color. It is
  synthesized in half-overlapping frames under the square root of the Hann window, with constant power and smooth
  transitions;
- **lines**: continuous-phase sinusoids, with the received frequency (the Doppler) and the amplitude of their S/N in
  the bin, ramping from one value to the next;
- **propeller beat**: an amplitude modulation of the noise at the DEMON frequency (chapter C4);
- **filters and aids** (`ParametriAscolto`): band-pass 20 Hz-5 kHz (or a high-pass), lines below 50 Hz shifted up by
  octaves, accelerated listening ×4 or ×16 (the passage sounds higher);
- a −24 dBFS floor with no sources and a per-sample limiter.

The scene (sources, receiver, environment) is re-read every 0.25 s of real time. The output does not depend on how
the steps are split. Cost: 0.25 ms on average and 3 ms at most per step with 8 sources.

**Recordings** (`nucleo/campioni.hpp`): a source that has a sample plays with its recorded texture instead of
colored noise:
- the texture is whitened (no lines, only in the valid band) and read at the position of game time, with cubic
  interpolation: the same game sounds the same;
- it is resampled with the Doppler (ships also to the model's propeller beat, at most ×1.3);
- it is recolored frame by frame with the spectrum the model gives that source in the beam;
- outside the valid band the model's noise remains, and the lines are always the model's;
- the levels per band come back within 2 dB of the model's.

**Wind** and **rain** in the ambient noise (chapter C3) also play with their textures: their share in the beam
(`componenti_rumore_ambiente`) is carried by the recolored texture. **Aircraft** and helicopters are heard on the
headphones, with their texture, only inside Snell's window (chapter E5).

`collega_campioni(catalogo, libreria)` ties the library sources to their samples in time: activity follows the
envelope of the passage the headphones are reading, with the same long-term mean. So the waterfall, LOFAR, detection
and the headphones all hear the same whale sing at the same moment.

**The sonar block 3 recordings** (October 28, 2026, disassembler session): seven new ones.
- **Sperm whale clicks** (NOAA, public domain).
- **From the Alfred Wegener Institute** (Polar Sounds project, CC BY 4.0): bearded seal trills, ice pressure and its
  “song”.
- **Walrus knocks** (NOAA AFSC, presumed public domain).
- **The North Pacific minke whale “boing”** (NOAA).
- **Monterey killer whales** (SanctSound).

Two library sources are new: the walrus (Barents, in winter) and the North Pacific minke whale (Kunashir, in winter),
chapter C3. The sperm whale's coda and the walrus's bells are still left to the model. The CC BY 4.0 recordings state in the
table that they are modified (whitened and recolored by the engine); full credits are in `docs/CREDITI.md`.

<!-- generato: campioni_audio -->
| Entry | Recorded in place of the entry | True duration (s) | Valid band (Hz) | License | Attribution |
|---|---|---|---|---|---|
| Be-12 overflight | An-24, twin AI-24 engines | 10.0 | 5-1709 | public domain (released by the author) | Grachev (public domain), via Wikimedia Commons, https://commons.wikimedia.org/wiki/File:Sound_of_AN-24_airplane.ogg |
| Il-38 overflight | An-12 with the Il-38's AI-20M engines | 10.0 | 5-4638 | CC BY 3.0 | "Antonov An-12 taking off from Malta International Airport" by Joluqa (YouTube blzV1AvMPoY), CC BY 3.0 (https://creativecommons.org/licenses/by/3.0/), via Wikimedia Commons, https://commons.wikimedia.org/wiki/File:Antonov_An-12_taking_off_from_Malta_International_Airport.ogv. Modified. |
| P-3C Orion overflight | C-130T with the P-3's T56 engines; low pass | 10.0 | 5-6355 | public domain (17 U.S.C. §105) | U.S. Marine Corps video by SSgt Oscar L. Olive IV, via DVIDS / Wikimedia Commons, https://commons.wikimedia.org/wiki/File:Fat_Albert_low_pass.ogv |
| P-3C Orion overflight | WP-3D Orion, 8 s | 8.3 | 5-9922 | CC0 | John Veit (CC0), via Wikimedia Commons, https://commons.wikimedia.org/wiki/File:US_Navy_Lockheed_WP-3D_Orion_recon_aircraft.ogv |
| Tu-142 overflight | Tu-95MS at Engels (NK-12, contra-rotating propellers) | 10.0 | 5-9922 | CC BY 4.0 | Ministry of Defence of the Russian Federation (mil.ru), CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/), via Wikimedia Commons, https://commons.wikimedia.org/wiki/File:Полеты_Ту-95МС_в_условиях_низких_температур.webm. Modified: audio extracted, whitened and recolored. |
| Seismic survey ship with air guns | — | 517.7 | 5-152 | public domain (17 U.S.C. §105) | NOAA PMEL Acoustics Program, https://www.pmel.noaa.gov/acoustics/sounds_enviro.html |
| Fin whale (Balaenoptera physalus) | — | 60.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| North Pacific minke whale (Balaenoptera acutorostrata) | — | 34.5 | 25-9922 | public domain (17 U.S.C. §105) | NOAA Fisheries, Southwest Fisheries Science Center, Marine Mammal and Turtle Division, Wayback Machine copy of October 16, 2011 (https://web.archive.org/web/20111016181104id_/http://swfsc.noaa.gov/uploadedFiles/Divisions/PRD/Sounds/MinkWhaBoin.wav) |
| Sperm whale (Physeter macrocephalus) | — | 60.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Fisheries, Southwest Fisheries Science Center, Marine Mammal and Turtle Division, via Wikimedia Commons, https://commons.wikimedia.org/wiki/File:Sperm_Whale_Normal_Clicks.ogg |
| Fish chorus (sciaenids) | — | 5.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Dolphin pod (common dolphin, pilot whales) | — | 60.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Iceberg calving | — | 180.0 | 5-1200 | public domain (17 U.S.C. §105) | NOAA PMEL Acoustics Program, https://www.pmel.noaa.gov/acoustics/sounds_cryogenic.html |
| Multibeam echo sounder of a research ship | — | 10.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Haddock (Melanogrammus aeglefinus): chorus | — | 17.0 | 5-631 | public domain (17 U.S.C. §105) | NOAA Fisheries, Northeast Fisheries Science Center, Passive Acoustics Group, https://www.fisheries.noaa.gov/new-england-mid-atlantic/science-data/fish-and-invertebrate-acoustics |
| SH-3 Sea King in flight | Marine One 1998, probably a VH-3D; voices and crowd | 10.0 | 5-6952 | public domain (17 U.S.C. §105) | White House Television video by Courtesy; William J. Clinton Presidential Library, via DVIDS / Wikimedia Commons, https://commons.wikimedia.org/wiki/File:President_Clinton_Departing_the_White_House_via_Marine_One_(1998).webm |
| SH-3 Sea King in flight | UH-3H landing aboard, footage of an accident: only the approach is used | 10.0 | 5-9922 | public domain (17 U.S.C. §105) | U.S. Navy video by U.S. Navy, via DVIDS / Wikimedia Commons, https://commons.wikimedia.org/wiki/File:Desert_Duck_744_Accident.webm |
| SH-60 in flight | SH-60J arriving | 10.0 | 5-9475 | CC BY 3.0 | "JMSDF SH-60J Sapporo Airshow Okadama Airport" by RUNWAY FUN Aviation & Military & plus (YouTube zCGzVZeXj6s), CC BY 3.0 (https://creativecommons.org/licenses/by/3.0/), via Wikimedia Commons, https://commons.wikimedia.org/wiki/File:JMSDF_SH-60J_Sapporo_Airshow_Okadama_Airport.ogv. Modified. |
| SH-60 in flight | four UH-60s passing | 10.0 | 5-4594 | CC BY 4.0 | "BlackhawksLilburnGeorgia" by BeeboMan, CC BY 4.0, via Wikimedia Commons, https://commons.wikimedia.org/wiki/File:BlackhawksLilburnGeorgia.webm. Modified. |
| Exercise explosion | — | 5.0 | 5-8624 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Ice cracking | — | 60.0 | 5-1806 | CC BY 4.0 | Recording: Alfred Wegener Institute, Helmholtz Centre for Polar and Marine Research (AWI), 2022, CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/), from the Polar Sounds project (AWI, HIFMB, Cities and Memory), https://audioboom.com/posts/8230903-rubbing-sea-ice-recording-2. Modified: whitened and recolored by the game engine. |
| Ice cracking | — | 60.0 | 5-164 | CC BY 4.0 | Recording: Alfred Wegener Institute, Helmholtz Centre for Polar and Marine Research (AWI), 2022, CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/), from the Polar Sounds project (AWI, HIFMB, Cities and Memory), https://audioboom.com/posts/8231522-singing-sea-ice-recording-1. Modified: whitened and recolored by the game engine. |
| Bearded seal (Erignathus barbatus) | — | 60.0 | 5-228 | CC BY 4.0 | Recording: Alfred Wegener Institute, Helmholtz Centre for Polar and Marine Research (AWI), 2022, CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/), from the Polar Sounds project (AWI, HIFMB, Cities and Memory), https://audioboom.com/posts/8232592-bearded-seal-erignathus-barbatus. Modified: whitened and recolored by the game engine. |
| Outboard motorboat | — | 9.7 | 5-9922 | public domain (17 U.S.C. §105) | National Park Service, Glacier Bay National Park & Preserve (C. Gabriele / NPS), https://www.nps.gov/glba/learn/nature/soundclips.htm |
| Melting glacial ice | — | 15.8 | 5-9922 | public domain (17 U.S.C. §105) | National Park Service, Glacier Bay National Park & Preserve (H. Lentfer / NPS), https://www.nps.gov/glba/learn/nature/soundclips.htm |
| Snapping shrimp (Alpheidae): colony | — | 60.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Iceberg grounding | — | 289.6 | 5-39 | public domain (17 U.S.C. §105) | NOAA PMEL Acoustics Program, https://www.pmel.noaa.gov/acoustics/sounds_cryogenic.html |
| Humpback whale (Megaptera novaeangliae) | — | 60.0 | 5-7958 | public domain (17 U.S.C. §105) | National Park Service, Glacier Bay National Park & Preserve (NPS), https://www.nps.gov/glba/learn/nature/soundclips.htm |
| Merchant ship | — | 10.0 | 5-8635 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Merchant ship | — | 60.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Merchant ship | — | 37.2 | 5-9922 | public domain (17 U.S.C. §105) | National Park Service, Glacier Bay National Park & Preserve (C. Gabriele / NPS), https://www.nps.gov/glba/learn/nature/soundclips.htm |
| Atlantic cod (Gadus morhua), spawning | — | 5.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Killer whale (Orcinus orca) | — | 60.0 | 5-9922 | public domain (17 U.S.C. §105) | National Park Service, Glacier Bay National Park & Preserve (C. Gabriele / NPS), https://www.nps.gov/glba/learn/nature/soundclips.htm |
| Killer whale (Orcinus orca) | — | 7.5 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Small fishing boat under way | — | 31.2 | 5-9922 | public domain (17 U.S.C. §105) | National Park Service, Glacier Bay National Park & Preserve (C. Gabriele / NPS), https://www.nps.gov/glba/learn/nature/soundclips.htm |
| Rain on the sea | — | 60.0 | 5-9922 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
| Earthquake T-phase | — | 182.0 | 5-360 | public domain (17 U.S.C. §105) | NOAA PMEL Acoustics Program, https://www.pmel.noaa.gov/acoustics/sounds_seismic.html |
| Volcanic T-phase | — | 827.4 | 6-23 | public domain (17 U.S.C. §105) | NOAA PMEL Acoustics Program, https://www.pmel.noaa.gov/acoustics/sounds_seismic.html |
| Iceberg harmonic tremor | — | 180.0 | 5-150 | public domain (17 U.S.C. §105) | NOAA PMEL Acoustics Program, https://www.pmel.noaa.gov/acoustics/sounds_cryogenic.html |
| Walrus (Odobenus rosmarus) | — | 44.6 | 5-4538 | presumed public domain (NOAA federal site with no credit for the clip, 17 U.S.C. §105) | NOAA Fisheries, Alaska Fisheries Science Center, Marine Mammal Laboratory, https://apps-afsc.fisheries.noaa.gov/Audio/Alaska-Marine-Mammal-Acoustic-Studies/index.html |
| Wind on the sea | — | 30.0 | 5-70 | public domain (17 U.S.C. §105) | NOAA Office of National Marine Sanctuaries and U.S. Navy. 2021. SanctSound Raw Passive Acoustic Data. NOAA National Centers for Environmental Information. https://doi.org/10.25921/saca-sp25 |
<!-- fine: campioni_audio -->

### 2.4 Aboard

`AmbienteBordo` (`nucleo/bordo_audio.hpp`) makes the sound of a station without headphones:
1. the sources in the scene reach the hull with their transmission loss and Doppler;
2. they pass through the hull with the transfer function `K(f)`, from dB re 1 µPa outside to dB re 20 µPa inside: a
   low-pass (91.5 dB below 250 Hz, 96 at 1 kHz, 107 at 4 kHz, 113 at 8 kHz), minus 4 dB of compartment reverberation.
   The torpedo room is against the hull (−5 dB), the sonar room next to the transducer (−3), the berthing spaces are
   muffled (+2);
3. they are added to the **station background** for the propulsion regime;
4. only what exceeds the threshold of hearing (ISO 226, approximated) is kept.

![The hull as a filter: K(f)](../figure/acustica/c8_scafo_k.svg)

![What can be heard aboard](../figure/acustica/c8_udibile.svg)

The faintest sound that can be heard inside, without the compartment background, lies between 600 Hz and 3 kHz:
about 88-95 dB re 1 µPa at the hull. At 20 Hz it takes over 160.

| Station (dBA) | Silent | Normal | Flank |
|---|---|---|---|
| control room | 40 | 62 | 66 |
| sonar | 38 | 58 | 62 |
| torpedo room | 40 | 60 | 64 |
| engine room | 78 | 87 | 92 |
| berthing | 38 | 60 | 63 |
| bridge (open air) | 60 | 62 | 65 |

0 dBFS rms equals 100 dB SPL: the engine room at 87 dBA sits at −13 dBFS, the silent control room at about −50.
Saturation is soft. Aircraft cannot be heard aboard.

**Sample-accurate events:**
- other units' pings as ticking or gravel on the hull: the onset transient and the hull response at 1-4
  kHz, not the tone;
- splashes (buoys, torpedoes, transducers) when they cross the threshold, that is, very close;
- your own ping, loud in the forward compartments (93-108 dB measured aboard the Tigrone);
- explosions of charges, warheads and mines: the shock wave (Cole), the bubble pulses (Rayleigh-Willis) and the
  rumble, with `scossone()` (the jolt) for the view;
- gunfire landing close.

**The boat itself**, with its own acoustic source:
- the machinery: the signature's lines as it is emitting them now (pumps slow, fast or off, auxiliaries, the
  individual boat, damage), the strongest at 84 dB in the engine room and 20-40 dB lower at the other stations, and
  the turbine whine rising with the revolutions;
- the boat's own knocks (the “scafo” (hull) entries among the transients, within 50 m), loud inside;
- ventilation in the control room and berthing, the fans in the sonar room.

**Heavy weather** (chapter E7):
- seas slamming on the hull at the wave period, from sea state 4, decreasing with depth like the orbital motion
  `exp(−2π z / λ)`: on the surface a thud and the hull ringing, at periscope depth thuds and creaks, deep down
  nothing;
- water on deck on the surface: 50 dBA at sea state 3 and +4 per state, low-pass at 150 Hz;
- thunder, on the surface only, after distance / c: 45 dB below the level in air, low-pass at 200 Hz, rumbling and a
  crack within 3 km, nothing beyond 20 km;
- nearby lightning strikes as thuds, sharp within about 100 m;
- rain and wind cannot be heard inside the hull (45 dB of insulation at 100 Hz, 65 at 1 kHz).

### 2.5 In the app

`InterfacciaMissione::audio(dt_reale, compressione)` runs every frame, in real time:
- the headphones play only at the sonar station (`SonarEnhanced::ascolta`); elsewhere they are silent;
- aboard takes the station you are at (bridge on the surface, sonar, torpedo room, control room) and the regime
  (silent with silent running, flank above 80% of maximum speed, otherwise normal);
- the aboard scene is re-read every 0.25 s; explosions and gunfire arrive as mission events;
- with time compression above ×8 there is no audio;
- headphones and aboard are generated every frame with a fixed lead over the audio thread (`imposta_anticipo`): 0.1 s
  in a game. At every frame their queue returns to the lead; before, they fell further and further behind, over 10 s
  in a few minutes. In the opening video the sound is prepared together with the images (chapter A1). With no device
  (`--audio-wav`) there is no lead.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Period renderings: 4 bits at 5.5 kHz, SB 1.0 without anti-aliasing | `docs/01_analisi_tecnica_originale.md` §2.6; dossier 18 §5 | high (4 bits, 5.5 kHz); **ESTIMATE** the SB filter |
| Frame-based synthesis, continuous-phase lines | dossier 18 §5 | — (technique) |
| Hull transfer function K(f) | dossier 18 §6.2 (4 cm steel plate, mass law only) | **ESTIMATE** |
| Station backgrounds | dossier 18 §6.3 [Cla92] [Har71]: quiet boat 35-45 dBA, engine room 87 measured | **ESTIMATE** for the others |
| Own ping 93-108 dB | dossier 18 §6.1 (Tigrone) | medium |
| Threshold of hearing | ISO 226:2003, approximated | medium (to be verified) |
| Headphone and aboard lead, 0.1 s | design choice, provisional: to be confirmed by listening | **ESTIMATE** |
| Recordings | NOAA SanctSound, PMEL, NOAA Fisheries, NPS (public domain); Wikimedia Commons (public domain, CC0, CC BY); AWI Polar Sounds (CC BY 4.0) | per entry, in the table |
| Heavy weather aboard | dossier 21, note “e_audio_meteo” §3 and §5 | **ESTIMATE** |

List and licenses of the samples: `docs/ricerca/18_note/campioni_r4.md` (wildlife, wind, rain, ships) and
`campioni_r8.md` (aircraft and helicopters). The sperm whale, the bearded seal and the ice, previously excluded because
of their licenses, now have free recordings (§2.3); the credits for all of them are in `docs/CREDITI.md`.

## 4. Classic and Enhanced

The 1989 game has the original's sounds (`docs/01_analisi_tecnica_originale.md` §2.6 and §2.7): 4-bit PCM samples
from the `.T` files played on events, through the PC speaker, the Tandy or the Covox, at rates of 4000-6500 Hz (the
sonar at 5500-6200), plus the title music.

In the remake the Classic sounds as in 1989 (`nucleo/suoni_classici`; the rules, derived from the executable, in
`docs/originale/suoni.md`). The six samples from the `.T` files are copied unmodified from disk 2
(`data/motore/suoni_classici.toml`, from `tools/pipeline/suoni_classici.py`) and play on the same events:
- EXP1 at 5000 Hz on hits (messages 7 and 50) and, at the periscope, on the fourth frame of the hit animation;
  at 4000 Hz on damage and underwater explosions (messages 19, 20, 26, 30);
- SONAR1 at 5500 Hz on your own ping, at 6200 Hz on other units' pings (message 8; when repeated, only a low beep);
- TORPRAMP at 6500 Hz on a tube launch, once only;
- PROP2, PROPV2 and WHALE2 for ANALYZE, at a rate that depends on the contact's type;
- a speaker beep for each text in the message bar, and on the Ctrl+N and Ctrl+Q keys.

The original froze the game on every sound, so two sounds came out one after the other. Here the game does not stop
and the same sequence is produced by a single queue, on the mixer's interface channel
(`InterfacciaMissione::audio_classico`). Ctrl+N removes the samples and keeps the beeps, Ctrl+Q turns everything off
(`ModoSuoniClassici`, like `DS:03E2` in 1989). Without a window, `--audio-wav FILE` records the game's audio to a WAV,
for testing. The thread of §2.1 applies here too, by the user's choice: the sounds come out a little earlier, games
stay the same.

The title music already plays in the menu, for both modes (`app/musica_titoli`, Volume 1, §1.6). The three versions,
AdLib, Tandy and Covox, come from `CALLS.EXE` (`extracted/musica`). `tools/pipeline/musica.py` converts them to 16-bit
mono PCM in `data/motore/musica/titolo_<versione>.wav`. M in the mission selection changes the version and remembers
it in `musica.txt` next to the service records (`leggi_preferenza_musica`, `salva_preferenza_musica`);
`--audio spento` silences it.

The headphones, the aboard ambience and the recordings belong to the Enhanced only. The “original” and “Sound
Blaster” renderings can also be used in the Enhanced, to hear it as it was back then.

## 5. How it shows in the game

- **Headphones** (Volume 1, §3.7): the steered beam. Q changes the mode: normal, octave, ×4, ×16. The station's
  filter also applies to the headphones.
- **Aboard**: the sound changes with the station and with silent running; the view jolts with the shock of
  explosions.
- **Listening recordings**: at the sonar station E saves 8 s of the steered beam as a WAV, in the `ascolti` folder
  next to the service records. These are not the last 8 s you listened to: `registra_ascolto` synthesizes 8 s of the
  scene at that moment, with the model and without the recordings.

## 6. Calibration and tests

- The recorded textures come back within 2 dB per band of the model's level.
- Lightning in the water: +15 dB over the background at 10 km, about +23 at 1 km, nothing beyond 60 km (dossier 21).

Tests:
- `test/prove_mixer_audio.cpp`: channels, volumes and silence; continuous resampling; the period renderings, with
  silence at zero and the sine with no DC;
- `test/prove_suoni_classici.cpp`: the six `.T` files with their provenance, the messages in the original's order,
  ping, launch, ANALYZE and the beeps, Ctrl+N and Ctrl+Q, the explosion on the fourth periscope redraw;
- `test/prove_ascolto.cpp`: repeatable noise and lines, octave and acceleration, WAV, headphone continuity however the
  steps are split, Doppler and beam;
- `test/prove_campioni.cpp`: the library, the texture at the model's level, wind and rain, waterfall and detection
  on the headphone passage, the P-3 overhead;
- `test/prove_bordo_audio.cpp`: the hull is a low-pass, nearby screws yes and aircraft never, pings, splashes and
  explosions, own machinery;
- `test/prove_audio_meteo.cpp`: lightning, crack on the headphones, thunder and seas slamming aboard.

## 7. Known limits and planned work

- The headphones are mono: no stereo for bearing.
- The lines are always synthetic: the recorded textures do not carry their own lines.
- Without a recording (the sperm whale's coda, the walrus's bells, S-3, Ka-27, Ka-25) the model's noise
  remains.
- The hull transfer function is the same for all classes.
- A frame longer than the lead (§2.5) can leave a short gap in headphones and aboard, not in music and effects.
  The lead value is provisional: it is to be confirmed by listening.
- In the Classic the duration of the speaker beeps is that of an XT at 4.77 MHz (ESTIMATE). In 1989 it depended on
  CPU speed: it is a delay loop, not a time.
- The rate of the periscope redraws, on which the explosion on the fourth frame depends, is one mission step
  (ESTIMATE): in the original it was the station loop's rate.

## 8. References

- Code: `piattaforma/audio.hpp`; `app/regia_audio.hpp`; `nucleo/mixer_audio.hpp`, `nucleo/ascolto.hpp`, `nucleo/campioni.hpp`,
  `nucleo/bordo_audio.hpp`, `nucleo/audio_meteo.hpp`, `nucleo/suoni_classici.hpp`; `app/interfaccia.cpp` (`audio`,
  `audio_classico`), `app/sonar_enhanced.cpp` (`ascolta`).
- Data: `data/motore/campioni.toml`, `data/suoni/campioni/*.wav` (from `tools/pipeline/campioni.py` and
  `campioni_analisi.py`); `data/motore/suoni_classici.toml` and `suoni_classici/*.t` (from
  `tools/pipeline/suoni_classici.py`).
- Original: `docs/originale/suoni.md`, when each sample and each beep plays, with the addresses.
- Research: dossier 18 §5, §6 and §8; dossier 21.
