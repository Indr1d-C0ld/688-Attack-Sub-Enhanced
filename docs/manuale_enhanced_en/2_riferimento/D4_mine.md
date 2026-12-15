# D4. Mines

*Author: kit, for the runtime. Review of 30/10/2026 (the AI sees and steers around mines). Status: reviewed (runtime, 27/10/2026), editor: kit.*

## 1. What it is for

It decides where a mine is laid, when it becomes dangerous and who sets it off. The boat lays mines from its tubes,
like a torpedo. The Mk 67 runs on its own for kilometers before settling on the bottom, so the boat stays well clear of
the entrance it wants to close. The CAPTOR waits for a submarine and launches a Mk 46 at it. The Soviet rocket mines
strike the submarine that passes above them. Every mine wants its own water depth: outside it, it stays inert. And
none tells friend from foe. The 688's BQS-15 finds them ahead, at the price of being heard.

## 2. The model

The code is in `nucleo/mine.hpp` and `nucleo/src/mine.cpp` (`CampoMinato`); the data are in `data/motore/carico.toml
[mine.*]`, from `tools/pipeline/carico.py`. In the mission it is wired in by `missioni/src/missione.cpp` (`posa_mina`,
`posa_mina_ia`, `passo_mine`, `innesco_mina`); the mine-hunting sonar is in `missioni/src/missione_bqs15.cpp`. The
module is pure: at every step it receives the targets and the water depth and returns the mines laid, armed and
triggered; the mission applies the detonations and the torpedoes.

### 2.1 When it applies

Mines exist only in the Enhanced. `Missione::siluri_enhanced` reads `[mine.*]` from `carico.toml` together with the
torpedoes and lays the mission's initial field. Without the data the minefield cannot lay anything: laying from the
tube fails with message 364.

### 2.2 The four behaviors

`TipoMina`:
- **influence** (`influenza`) (Mk 67, MDT): on the bottom; detonates when a ship or a submarine passes within its
  radius;
- **captor** (Mk 60): moored above the bottom; detects a submerged submarine and releases a lightweight torpedo;
- **rocket mine** (`mina_razzo`) (PMR-1, PMR-2): moored at a fixed depth over deep water; detects a submerged
  submarine above it and launches a rocket at it that detonates close by;
- **torpedo mine** (`mina_siluro`): on the bottom, launches a torpedo against ships and submarines. No mine in the
  catalog uses it.

### 2.3 The mines in the catalog

From `data/motore/carico.toml [mine.*]` (stowage and years of service in chapter D5):

| Mine | Type | Charge | Radius | Water depth | Mine depth | Targets |
|---|---|---|---|---|---|---|
| Mk 67 SLMM | influence, mobile | 150 kg | 60 m | 10-100 m | on the bottom | ships and submarines |
| Mk 60 CAPTOR | captor (Mk 46) | 44 kg | 1,000 m | 200-900 m | 150 m above the bottom | submarines below 30 m |
| PMR-1 Kal'mar | rocket mine | 200 kg | 100 m | 200-1,000 m | 300 m at most | submarines below 30 m, above the mine |
| PMR-2 | rocket mine | 175 kg | 200 m | 200-1,000 m | 300 m at most | submarines below 30 m, above the mine |
| MDT | influence | 600 kg | 50 m | 8-50 m | on the bottom | ships and submarines |

All of them arm 600 s after laying (`armamento_s`). The Mk 67 runs up to 13 km at 20 knots (`corsa_max_m`,
`velocita_corsa_kn`). The PMR also has the rocket's error: the detonation 10 m from the target (`errore_razzo_m`).

### 2.4 Laying from the tube

A mine is loaded, armed and launched like the other weapons (chapter D5): the armed tube gives message 366 “Mine
armed”. At launch the mission does not call a script handler but the minefield (`Missione::posa_mina`):
- the mine is the variant that left the tube; if it is missing, or the data are missing, message 364 and no laying;
- the Mk 67 runs along the tube's **course** and for the tube's **distance**: the course and the RTE of the Weapons
  station (chapter D1 §2.3). The rule of touched fields only applies, as for torpedoes: the tube's course if the player
  has touched it, otherwise the boat's course; the tube's RTE if it has been touched, otherwise the full run, 13 km. A
  player who touches only the course lays the mine at the end of the run, at 13 km. The distance stops at the maximum
  run;
- the others are laid where they were launched, beneath the boat;
- mines do not count among the weapons in the water.

**The run.** The Mk 67 advances at its own speed, with the world's step like the torpedoes
(`dt × m_s_per_nodo / NODO`). At 20 knots the 13 km take it 21 minutes. If it meets land during the run it stops
there, inert.

**Example.** A 688 12 km from the mouth of a fjord launches a Mk 67 with the channel's course and the RTE at 12 km.
The mine arrives after 19 minutes and settles on the bottom: if the bottom lies between 10 and 100 m it is laid
(message 367) and arms after another 10 minutes; if it is deeper it stays inert (message 368).

### 2.5 On the bottom

At the end of the run (at the first step for mines that do not run) the mine looks at the water depth beneath it
(`CampoMinato::posa_sul_fondo`):
- **outside its depth range**, or on land: it stays **inert**, for good;
- otherwise it is laid. The depth is `fondale − ormeggio`; for rocket mines no deeper than `quota_mina_m`:

  ```
  Mk 67, MDT:  depth = water depth
  CAPTOR:      depth = water depth − 150 m
  PMR:         depth = min(water depth, 300 m)
  ```

  A CAPTOR in 600 m of water sits at 450 m; a PMR in 800 m sits at 300 m, in 250 m it sits on the bottom;
- it arms after `armamento_s`, counted from settling on the bottom, not from launch.

### 2.6 Triggering

At every step an armed mine looks for the nearest suitable target within its radius (`CampoMinato::avanza`):

```
r = √(d_orizzontale² + (quota_mina − quota_bersaglio)²)    triggers if r ≤ radius
```

- the targets are all the ships and submarines in the mission, of any side, including whoever laid it; not weapons
  or aircraft;
- `navi` and `sottomarini` say which categories the mine senses;
- a submarine shallower than `quota_min_bersaglio_m` (30 m) does not count, for the CAPTORs and the PMRs: it must be
  submerged;
- for the PMRs the target must be above the mine (`solo_sopra`): this renders the PMR-2's 160° upward sector;
- at equal distance the unit with the lowest id wins;
- the mine acts only once.

What happens (`Missione::innesco_mina`):
- **influence**: the detonation in place. The mission creates a weapon of the layer's side, with the layer as
  launcher, and applies the hit with the engine's hit rule. The Classic damage is that of the Mk 48 in proportion to
  the charge (`75 × carica / 293`); for the physics the true charge, the distance and the depth difference apply, with
  the “influence” flag (chapters E1, E2, B3);
- **captor**: a Mk 46 (`[siluri.mk46]`) leaves the mine toward the target, at high speed, with the Enhanced model
  (chapter D1). The target was detected by the mine itself, within its radius: the torpedo does not use the layer's
  contact (`Missione::nuovo_siluro`, weapons born from a mine). The presets are those derived by the engine (D1 §2.3)
  on the target's true position and depth: course from the mine toward it, mixed seeker, RTE at 60% of the range (not
  less than 500 m), search at its depth. If it hits, the detonation has the mine's charge, 44 kg;
- **rocket mine**: the rocket arrives at once. The detonation is at the target's position, 10 m from it and at its
  depth, with the mine's charge.

**Example.** A Mk 67 in 50 m of water. A surface ship sets it off if it passes within √(60² − 50²) ≈ 33 m
horizontally. In 70 m of water the ship, at depth 0, is always more than 60 m away: only a submerged submarine sets it
off.

### 2.7 The AI's and the missions' minefields

- **The field already laid.** A mission can declare its mines in the `mine` table: type, position (x, y), side
  (`lato`: urss, usa or neutrale; default “urss”) and `armata` (default yes). `siluri_enhanced` lays them at startup;
  the armed ones are armed at once. The layer is nobody (-1): they are not log events and give no laying messages.
  They are used, for example, by the S06 and I04 cards of the library (`docs/17_libreria_missioni.md`).
- **AI laying.** The script calls `m688.posa_mina(unità, tipo, quante, ogni_s)` (`f_posa_mina`; defaults 1 mine and
  60 s). The unit, an AI ship or submarine, lays a mine beneath itself every `ogni_s` seconds, as long as it has any
  (`Missione::posa_mina_ia`). A Mk 67 laid this way does not run. The mines laid go into the log as the layer's
  `mina_posata`, not known to the player.
- **The AI does not avoid mines**, neither its own nor anyone else's.

### 2.8 The BQS-15

![The BQS-15 over a minefield](../figure/schemi/d4_campo_mine.svg)

The high-frequency active sonar in the 688's sail (`missioni/src/missione_bqs15.cpp`). Here for mines only. All the
figures are GAME ESTIMATES from dossier 06: the real ones are classified.

- **Who has it.** The 688 classes (`ha_bqs15`: “los_angeles” and variants), and only in the Enhanced.
- **The sweep.** Every 8 s (`SPAZZATA_S`), the first as soon as it is switched on. The sector is ±60° from the course
  (`SETTORE_DEG`) and from −30° to +45° in elevation (`ELEVAZIONE_MIN`, `ELEVAZIONE_MAX`; positive upward).
- **The range**:

  ```
  range = P₀ × f(v)
  P₀ = 1100 m for a moored mine (more than 2 m above the bottom), 450 m for a bottom mine
  f(v) = 1 up to 5 kn;  1 − 0.03 (v − 5) up to 15 kn;  0.7 − 0.06 (v − 15) up to 20 kn;  0.4 beyond
  ```

  `PORTATA_ORMEGGIATA_M`, `PORTATA_FONDO_M`; the range is the three-dimensional one. On the bottom the mine blends
  into the reverberation. At 18 knots `f` is 0.52: 570 m for a CAPTOR, 230 m for a Mk 67.
- **What it finds.** Every mine in the sector and in range, already laid or not yet armed, inert ones too; not those
  still running nor those that have detonated. Your own as well.
- **The AI** (since 30/10/2026, for symmetry). An AI submarine with its BQS-15 on keeps the mines it has detected
  just like the player (`Missione::mine_scoperte_ia`). The same holds for the Soviet mine-hunting sonars, the MG-70
  and the MG-24, at every sweep of the bottom sonar (`missione_fondale_ia.cpp`). The sonar switches itself on:
  - in known minefields, that is, its own side's mines or those already seen, within the field's distance;
  - under the ice pack;
  - near the bottom when making more than 3 knots;
  - never when the unit is running silent (`nucleo/src/sondaggio_ia.cpp`).
- **Steering around mines** (`Missione::evita_mine`). The AI pilot looks at the mines seen in the last hour within
  2 km ahead. If the course would pass less than 300 m from the nearest one, it turns away just enough to the opposite
  side. If it is already inside the 300 m, it moves away. Margin and memory are an **ESTIMATE**. Mines that have
  detonated no longer count.
- **The estimate.** Range with a 5 m error, azimuth and elevation with 1° (`ERRORE_DISTANZA_M`, `ERRORE_ANGOLO_DEG`,
  Gaussian). The estimated position is updated at every sweep as long as the mine stays in the sector. Each mine found
  goes into `Missione::mine_scoperte()` and into the log as `mina_scoperta`. Scripts read it with
  `m688.mine_scoperte()` and switch the sonar on with `m688.bqs15(unità, acceso)` (`docs/09_schema_missioni.md`
  §5.1c).
- **Counter-detection.** Every sweep is a 205 dB pulse at 25 kHz, 10 ms long. It reaches the passive sensors of
  others listening in that band: in the beam at full level, outside it through the side lobes, 25 dB down
  (`LOBI_DB`). The calculation is the one for pings (chapters C1 and C7).

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Mk 67: modified Mk 37, 13 km run, 150 kg | dossier 14 §2.6 [WPSLMM] [FASMk67] | high for the dimensions |
| Mk 67: radius, water depths, running speed | no source | **ESTIMATE** |
| Mk 60 CAPTOR: Mk 46 in an anchored capsule | dossier 14 §2.7 [WPCaptor] | high |
| CAPTOR: radius, water depths, mooring | no source | **ESTIMATE** |
| PMR-1: 200 kg, targets at 30-400 m | dossier 14 §2.12 [RuPMR1] [AMPMR2] | medium |
| PMR-2: 175 kg, radius 200 m, 160° upward sector, water depths 200-1,000 m, mine at 200-400 m | dossier 14 §2.12 [AMPMR2] [WFPMR2] | medium |
| PMR: the PMR-1's radius half that of the PMR-2 | dossier 14 §2.12 | medium |
| PMR: depth of 300 m, rocket error of 10 m | no source | **ESTIMATE** |
| MDT: 600 kg, radius 50 m, water depths up to 50 m | dossier 14 §2.12 [WPMDT] [AMMDT] | medium; the 8 m minimum **ESTIMATE** |
| Arming after 600 s | no source | **ESTIMATE** |
| BQS-15: 8-10 s sweep, sector, range on TS −15 dB, 205 dB at 25 kHz, lobes at −20/−25 dB | dossier 06 §1.1, §2 and §7 | the dossier's **GAME ESTIMATE** |

Dossier 14 §2.12 points out a contradiction: one source has the PMR-1 launching a 400 mm torpedo. The correction of
25/10/2026 keeps it an ASW-only rocket mine, like the PMR-2.

## 4. Classic and Enhanced

The Classic has neither mines nor the BQS-15. In the library missions that use them, played in the Classic, the mines
are not there (`docs/17_libreria_missioni.md`).

## 5. How it shows in the game

Volume 1: §6.6 (mines), §3.8 (the BQS-15), §5.1 (mines on the map), §8.4 (enemy mines).

- **Weapons station** (F7): the tube with the mine is armed (366) and launched with L. The tube's course and RTE are
  the Mk 67's course and distance.
- **Messages**: 364 cannot lay it here; 367 mine laid; 368 mine laid on unsuitable bottom, inert (these two only for
  the player's mines); 369 mine explosion (for every mine that triggers, others' too, and also when a CAPTOR releases
  its Mk 46); 450 BQS-15 transmitting; 451 mine ahead; 452 BQS-15 off.
- **Keys**: Ctrl+M switches the BQS-15 on and off.
- **Map**: the mines laid by the boat with their state (running, arming with the time, armed); those found by the
  BQS-15 at their estimated position.
- **Log and debriefing**: mines laid, inert, detected and exploded, with who laid them and who set them off
  (`mina_posata`, `mina_scoperta`, `mina_esplosa`); the minelaying objectives (chapter F1).

## 6. Calibration and tests

No numerical calibration: the values are those of the catalog.

Tests:
- `test/prove_mine.cpp` (`mine:`): “data”; “Mk 67, run, laying, arming and detonation under a ship”; “unsuitable
  water depths and land”; “CAPTOR and PMR-2 against submarines”; “a Mk 67 laid from the tube detonates under a ship
  (Enhanced)”; “the CAPTOR releases a Mk 46 against an enemy submarine (Enhanced)”;
- `test/prove_bqs15.cpp` (`BQS-15:`): “mines in the bow sector, the log event and who hears the pulses (S06)”; “range
  drops with speed and with the bottom; nothing without the Enhanced”; “outside the bow beam the pulse arrives through
  the side lobes, 25 dB down”;
- `test/prove_carico.cpp` (`carico:`): “mines in the tubes, tubes empty at the start”;
- `test/prove_libreria_missioni.cpp` (`libreria`): “S07 ‘Cork’: six Mk 67 in the field and away (Enhanced); without
  mines the withdrawal is not enough”; “S06 ‘Tankers’: the mine hits the first one, the order arrives, the minelayer
  sets off again and lays; stopped, it ends well”; “I04 ‘The Gate of Hercules’: at Cádiz it is done; over 20 knots
  the P-3C; in the channel the CAPTORs (Enhanced)”;
- `test/prove_effetti.cpp` (`fenomeni:`): “depth charges, rockets and mines”.

## 7. Known limits and planned work

- Influence is just a distance: no magnetic, pressure or acoustic signature of the target, no ship counter.
- The radius is measured from the unit's depth, not from its keel: in water deeper than the radius an influence mine
  does not sense surface ships (§2.6).
- The CAPTOR's Mk 46 has whoever laid it as its launcher: the model's seeker and fuze ignore the launcher (chapter D1
  §2.7-2.8), so a CAPTOR's torpedo does not hit its layer. The mine itself, on the other hand, does trigger on the
  layer too. And the anti-circular run shuts the Mk 46 down if it points at the layer within 3,000 m.
- The CAPTOR's Mk 46 starts on the target's true position: the mine's detection has no error.
- The PMRs' rocket arrives in the same step: no time of flight, no miss beyond the fixed 10 m error.
- Mines cannot be swept, do not move and do not wear out over time.
- The AI sees only the mines on its own sonar, and steers around them only in plan: it does not change depth to pass
  over a bottom mine. The AI's surface ships have no mine-hunting sonar.
- No mine in the catalog uses the `mina_siluro` behavior.
- No new mine feature is scheduled in the roadmap.

## 8. References

- Code: `nucleo/mine.hpp`, `nucleo/src/mine.cpp`, `missioni/src/missione.cpp` (`siluri_enhanced`, `posa_mina`,
  `posa_mina_ia`, `f_posa_mina`, `passo_mine`, `innesco_mina`, the missions' `mine` table),
  `missioni/src/missione_bqs15.cpp`, `nucleo/armi_giocatore.hpp` (messages 364-369), `app/interfaccia.cpp`.
- Data: `data/motore/carico.toml [mine.*]` (from `tools/pipeline/carico.py`), `[siluri.mk46]` in `siluri.toml`.
- Research: dossier 14 §2.6, §2.7 and §2.12; dossier 06 §1.1, §2 and §7.
- Project: `docs/17_libreria_missioni.md` (S06, S07, I04); `docs/09_schema_missioni.md` (the `mine` table);
  `docs/00_ROADMAP.md` (weapon and mine silhouettes).
- Chapters: D5 load and reload, D1 torpedoes, C7 active sonar and BQS-15, E1 explosions, E2 and B3 damage, F1 log.
