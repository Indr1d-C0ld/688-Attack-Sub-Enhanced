# D2. Decoys and Countermeasures

*Author: kit, for the runtime. Review of 27/10/2026. Status: reviewed (runtime, 27/10/2026), editor: kit.*

## 1. What it is for

It decides whether an incoming torpedo lets itself be lured away. An acoustic decoy makes noise, returns an echo, or
both, and the torpedo's seeker mistakes it for the boat. A stationary decoy fools a listening seeker well and a
transmitting one poorly; a mobile decoy fools the transmitting one as well. Against an operator guiding the torpedo
over the wire, the stationary decoy is worth little. For the player the choice is when to launch it, at what depth,
and what to do right afterward: turn, change depth and speed while the torpedo is busy with the decoy. The AI uses the
same decoys under the same rules.

## 2. The model

Decoys are mission units with the false-target flag (80h). The Enhanced torpedo sees them as sources with
`esca = true` (`SorgenteAcustica`, `Missione::passo_siluri`) and decides during the seeker's verification (chapter D1
§2.6). The data are in `data/motore/siluri.toml [esche.*]`; the code in `nucleo/siluro.hpp` (`DatiEsca`,
`rotta_esca_mobile`), `missioni/src/missione_esche.cpp` (mobile decoys), `missioni/src/missione_asw.cpp`
(`lancia_esca_ia`) and `missioni/src/missione_difesa.cpp` (when the AI launches them). The maneuver that goes with
them is in `nucleo/evasione.hpp`.

### 2.1 The decoys in the game

| Decoy | Carried by | Launched from | Motion | Data |
|---|---|---|---|---|
| ADC Mk 2 | 688 (6, two launchers) | decoy launcher (tubes 5 and 6 of the Weapons station) | stationary | `[esche.adc_mk2]` |
| the Alfa's decoy (MG-84 Korund in the catalog) | Alfa (4, one launcher) | decoy launcher | stationary | as the ADC Mk 2 |
| MG-74 Korund | Alfa; AI Soviet nuclear submarines | torpedo tube | mobile | `[esche.mg74]` |
| MOSS Mk 70 | 688, modern mode only (what-if) | torpedo tube | mobile | `[esche.moss_mk70]` |

The stocks and stowage are in chapter D5. The launcher decoy is the same unit for all navies: the mission gives it the
data of the ADC Mk 2.

### 2.2 The stationary decoy (ADC Mk 2)

**The launch.** From the launcher it is put in the water by the mission script, the same as in the original (the
handler for the `esca` weapon):
- it is born at the boat's position and depth and stays there;
- it moves at 0.9 knots (0.47 m/s): to the seeker it is “nearly stationary”, below the 2 m/s of
  `DOPPLER_ESCA_M_S`;
- the script gives it its noise after 2 s; for the Enhanced seeker the level applies at once (the table below);
- after 160 s the script removes it (60 s in four scenes of the original), with message 44.

**To the seeker** (`Missione::passo_siluri`):

| Quantity | With the Enhanced acoustics | Without |
|---|---|---|
| Level on the seeker's scale | signature `adc_mk2` in `acustica.toml`: 150 dB broadband, plus the scale's 18 dB, 168 dB | 150 dB (`[esche.adc_mk2] livello_db`) |
| Target strength | 0 dB | 0 dB |
| Extent | 0 m (point echo) | 0 m |

**The two levels.** The 18 dB between the two columns are not a bug: they are two models, each with its own scale
(D1 §2.5).
- With the acoustics the level comes from the signature, as for all sources, and passes to the seeker's scale with
  the 18 dB of `SCALA_TESTA_DB`. On this scale a 688 at 4.5 knots is worth 130.5 dB: the decoy is about 37 dB
  louder.
- Without the acoustics the units have the ESTIMATE from the original's noise (`105 + 2.5 · noise`, plus
  0.5 dB per knot above 5), and the decoy its `livello_db`. On this scale a 688 at 5 knots
  with noise 6 is worth 120 dB: the decoy is 30 dB louder.

In both models the decoy far outshines the boat, and a passive seeker nearly always picks it. With a 0 dB echo an
active seeker sees it at a shorter range than a submarine: for the Mk 48, 1,500 · 10^(−15/40), about 630 m.

**The AI** launches its stationary decoy with its own code (`Missione::lancia_esca_ia`): same unit, but it lasts
600 s, the `durata_s` of `[esche.adc_mk2]` (`ESCA_VITA_S` = 160 s if the entry is missing). The player keeps the
script's 160 s, as in the original. **Planned:** the player's ADC Mk 2 with the data in `siluri.toml` (duration and
depth).

### 2.3 The mobile decoys (MG-74, MOSS Mk 70)

They are launched from a torpedo tube like a torpedo (`Missione::lancia_esca_mobile`) and count among the weapons in
the water.

| Field | MG-74 | MOSS Mk 70 | What it does |
|---|---|---|---|
| `velocita_kn` | 10 | 10 | running speed |
| `quota_max_m` | 250 | 300 | does not go deeper |
| `durata_s` | 1,200 | 1,200 | battery: then it leaves the game |
| `livello_db` | 140 | 140 | noise on the seeker's scale, without the acoustics |
| `eco_db` | 15 | 15 | target strength of the repeater, like a submarine |
| `imita_rumore` | yes | yes | with the acoustics it sounds like the launcher |
| `virata_ogni_s`, `virata_gradi` | 240, 40 | 240, 40 | the programmed maneuver |
| `in_servizio_dal` | 1974 | 1976 | |

- **Course and depth.** The rule of touched fields only applies, as for torpedoes (D1 §2.3; `Missione::applica`,
  launch from the tube). If the player has touched the tube's course, the decoy leaves on that course; if not, on the
  boat's course. If the run depth has been touched, the decoy runs at that depth; if not, at the boat's depth. The
  depth does not exceed the decoy's maximum; the decoy starts out already at that depth.
- **Maneuver** (`rotta_esca_mobile`): straight for the first 240 s, then zigzagging ±20° about the launch course,
  switching sides every 240 s, “like a submarine”. It turns at 3°/s and changes depth at 2 m/s (ESTIMATE).
- **The noise.** With the Enhanced acoustics the decoy takes the launcher's signature at its own speed
  (`Missione::sorgente_acustica`): an Alfa that launches an MG-74 puts an “Alfa at 10 knots” in the water. Without
  the acoustics, 140 dB.
- **The echo.** 15 dB, like a submarine, but a point echo (extent 0 m).
- **The motion.** 10 knots is 5.1 m/s: above the Doppler threshold, so the active seeker does not unmask it as
  stationary.

### 2.4 What the seeker does when faced with a decoy

The seeker picks the loudest source and verifies it for 4 s (D1 §2.5-2.6). At the end of verification, if the
candidate is a decoy, it rejects it with probability `p`; if it does not reject it, it locks on (“decoy seduced”) and
homes on it.

| Seeker | ADC Mk 2 (stationary) | MG-74, MOSS (mobile) | Why |
|---|---|---|---|
| passive | `p` = 0.1 | `p` = 0.1 | passive has only the noise, and the decoy is louder |
| active | `p` = 0.7 | `p` = 0.2 | 0.5 for zero Doppler, 0.2 for an echo shorter than 20 m |
| mixed | picks in passive, verifies in active: `p` = 0.7 | `p` = 0.2 | verification is already active |
| wake homer | does not see it | does not see it | follows only moving ships |

- A rejected decoy stays rejected for that torpedo.
- A seduced decoy does not. The fuze does not fire on decoys, so the torpedo passes close by, loses them from its
  cone, circles after 6 s and can pick them up again at the next verification. In passive it can keep circling the
  decoy until the decoy dies or the torpedo runs out of endurance.
- **Jamming** (`ACCECAMENTO_M`, `P_RIAVVIO_S`): with the seeker active, a decoy within 1,000 m and inside the cone
  masks the real echoes. Every second, with probability 0.25:
  - the verification of a real target starts over;
  - a torpedo homing on a real target loses it and goes to reacquisition.

  This holds for a decoy already rejected as well.

**Example.** A Mk 48 in active verifies an ADC Mk 2: it rejects it 7 times out of 10. If it meets it twice, it rejects
it at least once 91 times out of 100. The same torpedo in passive is seduced 9 times out of 10, at every verification.
Against an MG-74, even in active, it is seduced 8 times out of 10.

### 2.5 The decoy against the wire

Up the wire the seeker reports for each source whether it is “nearly stationary” (D1 §2.9). An operator can reject it
with the `rifiuta` command.
- **AI.** The average sonar operator rejects a nearly stationary echo lying more than 15° from his estimate of the
  target, the expert beyond 10°; the recruit does not reject (`[filo_ia.*]` in `interazioni.toml`, D1 §2.10). Mobile
  decoys are not “nearly stationary”: the AI operator does not recognize them.
- **Player.** The command exists in the engine, but the Weapons station has no key to give it (**planned**, D1 §5).

### 2.6 When the AI launches decoys

An AI submarine launches decoys when the evasion maneuver receives the stimulus of a torpedo
(`Missione::stimola_evasione`). The stimulus comes:
- from a hostile torpedo in the water at less than 3,000 m, if the boat holds contact on it, or at less than 1,500 m
  in any case (`SILURO_SENTITO_M`, `SILURO_VICINO_M`; `Missione::passo_difesa`);
- from the launch transient of a hostile submarine within 20 km, with probability 0.5 (`TRANSITORIO_LANCIO_M`,
  `P_OCCHIATA`);
- from an air-dropped torpedo from the aircraft hunting it (chapter on airborne ASW).

What it launches (`lancia_esca_ia`, ESTIMATES):
- a Soviet nuclear boat: an **MG-74** on the course it is leaving, at most 2 per boat and one every 120 s
  (`ESCHE_MOBILI_IA`, `ESCA_MOBILE_OGNI_S`). Diesels do not;
- every submarine: a **stationary decoy** at its own depth, at most 4 per boat and one every 45 s (`ESCHE_IA`,
  `ESCA_OGNI_S`).

Ships have no decoys: they open at flank speed for 3-5 minutes from a hostile torpedo they hold contact on within
4,000 m (`SILURO_NAVE_M`, `EVITA_NAVE_MIN_S`, `EVITA_NAVE_MAX_S`).

### 2.7 The maneuver that goes with the decoy

With the torpedo stimulus the AI chooses the maneuver (`Evasione::stimolo`, `nucleo/src/evasione.cpp`, ESTIMATES on
the doctrine of dossier 17 §6.7 and §9):
- course: stern to the torpedo, with a random offset of up to 10°;
- speed: maximum;
- depth: 50 m below the torpedo's floor, if the hull can get there with a 20 m margin; otherwise the maximum depth.
  The floor is the maximum depth of the torpedo's class (`passo_difesa`), not the one set: against a Mk 48 (760 m) no
  boat can get there, and the depth is always the maximum;
- in shallow water (bottom between 50 and 150 m) it settles on the bottom, two times out of three for a diesel, one in
  four for a nuclear boat: an active seeker sees it poorly (D1 §2.5);
- it lasts 480 s, 1,800 s if it is on the bottom.

The decoy stays where the torpedo expects the boat, while the boat turns and changes depth: the turn's “false wake”
(knuckle) has no model of its own; the decoy stands in for it.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| ADC Mk 2: stationary at a fixed depth, ducted propeller, battery | dossier 05 §5.1 [GOVT]; dossier 14 §2.8 | high |
| ADC Mk 2: 150 dB | dossier 05 §5.1 | **ESTIMATE**: louder than the boat |
| ADC Mk 2: 600 s of battery | dossier 05 §5.1 [TWZ]: 6-45 minutes | **ESTIMATE** |
| MG-74: 533 tube, 3.9 m, down to 250 m, imitates noise and echo, programmed maneuver | dossier 05 §5.2 [WARFOR] [KREM] | medium |
| MG-74: 10 knots, 20 minutes, 15 dB echo, zigzag | dossier 05 §7 | **ESTIMATE** |
| MOSS Mk 70: 10", the boat's echo and signature, from 1976, on SSBNs | dossier 05 §5.1 [WPMOSS] | medium |
| MOSS: speed, depth, echo, maneuver, duration | no source | **ESTIMATE** |
| Effectiveness by seeker type | dossier 05 §5.3 (qualitative matrix) | **ESTIMATE** on the values |
| Rejection by Doppler and extent; jamming that restarts verification | dossier 05 §5.6 [TWZ] [PAT5235924] | medium on the principle, **ESTIMATE** on the numbers |
| AI decoys: how many and how often | dossier 05 §5.2 and §7 | **ESTIMATE** |
| Evasion maneuver | dossier 17 §6.7, §8.3 and §9; dossier 02 §6.4 | **ESTIMATE** on the doctrine |

Dossier 05 §7.3 proposes a probability of seduction at every step, with factors for the geometry, the torpedo's
generation and the wire. The code uses a different model: choice of the loudest source and rejection at the end of
verification, with the numbers in §2.4. The qualitative rules of the dossier's §5.3 are respected: the stationary
decoy is strong against passive and middling against active, the mobile one strong against both, and neither works
against the wake homer.

## 4. Classic and Enhanced

In the Classic (`docs/04_vm_missioni.md`, `docs/originale/prestazioni.md`):
- the decoy is a script unit, silent for 2 s, then with noise 40, more than any ship;
- after 2 s it executes `RETARGET` (`devia_riferimenti`): the units that had the boat as their target switch to the
  decoy;
- it lasts 160 s (60 in four scenes); weapons do not hit it (false target);
- there are no mobile decoys, no AI decoys and no anti-torpedo maneuvers: the original's AI turns 180° and goes to
  flank speed for 30 ticks.

In the Enhanced the decoy script is the same, but the torpedo's seeker decides (§2.4): `RETARGET` does not touch the
model's torpedoes. Mobile decoys, AI decoys and the evasion maneuver exist only in the Enhanced. The MOSS exists only
in modern mode; in 1989 mode the 688 has only the ADC Mk 2 (roadmap, item 25, decision of 26/10/2026).

## 5. How it shows in the game

Volume 1, §6.5 (decoys) and §6.2 (tubes).

- **Weapons station** (F7): the decoy launchers are “auxiliary” tubes (message 224). Clicking the tube arms the decoy
  in 20 s (message 15 “Noisemaker ready to launch”); L launches it (message 43); when it dies, 44.
- **Mobile decoys**: they are loaded from the racks like a torpedo (Ctrl+V picks the tube's weapon), armed (message 15,
  “Noisemaker ready to launch”) and launched with L. They leave with the course and depth set for the tube.
- **Sonar and headphones**: a mobile decoy launched from a tube makes the launch transients like a torpedo (chapter
  C8).
- **Seeker messages** from your own torpedo: 264 target acquired (on a decoy too), 265 contact lost.
- **Log and debriefing**: the player's and the AI's decoy launches (“launches a decoy”, “launches a mobile decoy”) and
  the seduced decoys (chapter F1).

## 6. Calibration and tests

Calibration:
- **MOSS against an aircraft's Mk 46**: the Mk 46's hit probability drops from 0.53 to 0.33 with the decoy (roadmap,
  item 25, 26/10/2026).
- **Bottomed boat against an air-dropped torpedo**: Pk ≤ 0.1 (dossier 17 §6.7), hence the choice to settle on the
  bottom.

Tests:
- `test/prove_siluro.cpp` (`siluro:`): “the ADC Mk 2 decoy seduces passive; active rejects it more often (zero
  Doppler, point echo)”; “the noisemaker in the active seeker's beam restarts verification and breaks the lock-on”;
  “the mobile decoy (MG-74) fools active too, which unmasks the stationary ADC Mk 2”;
- `test/prove_missioni.cpp` (`esche semoventi:`): “the player's tube launches the MOSS with the course and depth set”;
  “the player's Alfa loads an MG-74 from the racks and launches it from the tube”;
- `test/prove_asw_missione.cpp` (`asw missione:`): “with the Mk 46 on its tail the Alfa launches a mobile MG-74 on
  the course it is leaving”; “the AI Alfa evades the P-3C's hunt, and without evasion it does not”;
- `test/prove_difesa.cpp` (`difesa:`): “the AI submarine evades and launches decoys against any torpedo, the ship
  opens the range”; “without it, no evasion or decoy outside the air hunt”;
- `test/prove_asw_aereo.cpp` (`evasione dell'IA:`): “splash, stimulus priority, duration and bottom in shallow water”;
- `test/prove_armi_ia.cpp` (`armi dell'IA:`): “decoys rejected by the expert, cut to evade, launcher constraints”;
- `test/prove_carico.cpp` (`carico:`): “mobile decoys from the tube, the MOSS only in modern mode and the MG-74 on the
  Alfa”;
- `test/prove_libreria_missioni.cpp` (`libreria:`): “the Alfa has two MG-74 mobile decoys in stowage, the 1989 688
  no MOSS”.

## 7. Known limits and planned work

- The player's stationary decoy lasts 160 s, the AI's 600 s: the player's duration stays that of the original's
  script, and the 600 s of `[esche.adc_mk2]` apply only to the AI.
- The stationary decoy is born at the boat's depth: it cannot be set. The `quota_m` of 60 m in `[esche.adc_mk2]` is
  used only by the core's `Esca` class, not by the mission.
- **Planned:** the player's ADC Mk 2 with the data in `siluri.toml`: 600 s and the depth as set.
- With the acoustics the stationary decoy is worth 168 dB on the seeker's scale, without them 150 dB. It is not a bug:
  they are two scales (§2.2), and on both the decoy beats the boat by 30 dB or more.
- The rejection probabilities do not depend on the torpedo's class, nor on the geometry between torpedo, decoy and
  boat.
- The player cannot reject a decoy over the wire: the key is missing (**planned**).
- Mobile decoys do not change mode or maneuver according to the pings they receive, as the real MG-74 did.
- **Planned** (roadmap, item 25, “acoustic countermeasures”): bubble generators and the ships' towed decoys (Nixie,
  and the Soviet equivalents) against the player's torpedoes. Today there is no Nixie: ships defend themselves only by
  opening the range.

## 8. References

- Code: `nucleo/siluro.hpp` and `nucleo/src/siluro.cpp` (`DatiEsca`, `rotta_esca_mobile`, verification and jamming),
  `nucleo/evasione.hpp`, `nucleo/src/evasione.cpp`, `missioni/src/missione_esche.cpp`, `missioni/src/missione_asw.cpp`
  (`lancia_esca_ia`, `stimola_evasione`), `missioni/src/missione_difesa.cpp`, `missioni/src/missione.cpp`
  (`passo_siluri`, `sorgente_acustica`, `devia_riferimenti`), `nucleo/src/armi_ia.cpp` (`GuidaFiloIa`).
- Data: `data/motore/siluri.toml [esche.*]`, `data/motore/acustica.toml [firme.adc_mk2]`,
  `data/motore/interazioni.toml [filo_ia.*]`, `data/motore/carico.toml` (decoys in the load).
- Research: dossier 05 §5 and §7; dossier 14 §2.8 and §2.13; dossier 17 §6.7 and §9; dossier 02 §6.3-6.4.
- Project: `docs/00_ROADMAP.md` item 25; `docs/13_asw_aereo.md` (evasion and calibration A6);
  `docs/18_interazioni_ia.md` (phase 4); `docs/04_vm_missioni.md` (the original's decoy).
- Chapters: D1 torpedoes, D5 load and reload, C4 acoustic signatures, C8 audio, F1 log.
