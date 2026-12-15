# D3. Missiles and Defenses

*Author: kit, for the runtime. Review of 05/11/2026 (ship defenses against missiles: alert, salvo saturation,
Phalanx, §2.6). Status: reviewed (runtime, 27/10/2026), editor: kit.*

## 1. What it is for

It decides whether a missile launched by the boat hits a ship, and how badly it hurts her. The 688 carries the Harpoon
antiship missile and the Tomahawk, antiship or land-attack; the antisubmarine Sea Lance is a what-if. To launch you need
a surface target with a solid track, far enough away, and the boat at periscope depth. The launch is heard: for 100 s
anyone listening knows where the boat is. In the Classic the flight is not simulated: the outcome is the 1989 one, a hit
that succeeds with a probability that depends on the ship. In the Enhanced the player's Harpoon and antiship Tomahawk fly
with the fire plan and the seeker (§2.9), the TLAM-C has its own mission library (§2.10), and the hit does the real
damage of a warhead. At impact the ship defends herself according to her alert, the number of missiles in the salvo and
her Phalanx mounts (§2.6); surface-to-air missiles and countermeasures are not game objects, the class probability sums
them up.

## 2. The model

The missile is not a mission object. The launch is controlled by the Weapons station (`nucleo/src/armi_giocatore.cpp`,
`StazioneArmi::lancia`); the flight and the outcome are handled by the mission script, the original one (the weapon's
handler: `docs/04_vm_missioni.md`); the Enhanced adds the loadout (chapter D5), the physics of the hit (chapters E1 and
E2), the launch effect and the log.

### 2.1 The weapons

From the loadout catalog (`data/motore/carico.toml [armi.*]`; the full table is in chapter D5):

| Weapon | Family | Speed | Range | Warhead | Where | In service |
|---|---|---|---|---|---|---|
| UGM-84 Harpoon | `harpoon` | 560 kn | 140 km | 221 kg | tube, in capsule | from 1981 |
| UGM-109B Tomahawk TASM | `tomahawk` | 475 kn | 460 km | 450 kg (454 in the damage, §2.3) | tube or VLS tube | 1983-1994 |
| UGM-109C Tomahawk TLAM-C | `attacco_terra` | 475 kn | 1,250 km | 450 kg | tube or VLS tube | from 1986 |
| UUM-125 Sea Lance | `sea_lance` | 860 kn | 185 km | 45 kg | tube | never (what-if) |

The catalog's speed and range serve the torpedo room and the AI in choosing the weapon; the flight does not use them
(§2.3). Nobody reads the catalog's warhead: the charge of the hit is given by `testata_missile` (§2.3).

### 2.2 The launch

The tube must be armed. Then the checks, in the original's order (`StazioneArmi::lancia`;
`docs/originale/sensori_e_navigazione.md` §10.2):

| Check | Applies to | Refusal |
|---|---|---|
| the TLAM-C only wants periscope depth | TLAM-C | 231 |
| a target is selected, and it still exists | missiles | 227 |
| the target is a ship | Harpoon only | 228 |
| the player holds contact on the target | missiles | no message |
| the track is solid (quality at least 800) | missiles | 229 |
| the target is at least 5.0 miles away (9.26 km; `DISTANZA_MIN_DECIMI` = 50 tenths) | missiles | 230 |
| the boat is at periscope depth, 20 feet at most (6.096 m; `QUOTA_PERISCOPICA`) | missiles | 231 |
| there are not already too many weapons in the water | Sea Lance only | 232 |

- Missiles, except the Sea Lance, do not count among the weapons in the water (4 on the 688).
- In the original, missiles sit in tube 7. With the Enhanced loadout a missile can sit in a torpedo tube, and it follows
  the same rules as tube 7; on the Flight II position 7 is the VLS tubes (chapter D5).
- Once the checks are passed, the station designates the target and calls the launch handler of the tube's family.
- **In the Enhanced, catalog missiles** (`data/motore/missili.toml`, loaded with the Enhanced torpedoes) have their own
  per-tube preparation (`Missione::tiro_missile`: PWR, ALN, RDY). A catalog missile that is ready, that is RDY (valid
  and aligned fire plan) with the slide valve on its side free, skips the checks in the table: solid track, range and
  depth are replaced by the fire plan. If it is not ready, the refusal is 232 “Can't launch another yet, Captain”
  (`SituazioneArmi::missile_tubo`, `StazioneArmi::lancia`). Tubes without a catalog missile follow the table.
  Preparation, plan and flight are in §2.9.

### 2.3 The flight and the outcome

The Harpoon and the TASM have the same handler. In the Enhanced missions of the library the antiship Tomahawk uses the
Harpoon's handler (`tomahawk = { gestore = ... }` in the converted missions). The handler does, in order:
1. the MISSILE instruction (`f_lancio_missile`): a 100 s acoustic event on the boat (§2.5), the launch in the launch
   list (`Missione::registra_lancio_missile`) and the EMCON event “missile launch” for the launcher;
2. message 49 “Missile launched, captain”;
3. after 20 s (10 s in some of the original's scenes) the ATTACK_RND instruction on the target, with damage 75 (100 in
   some scenes).

**ATTACK_RND** (`f_attacco_casuale`):

```
succeeds if  b ≥ difesa,   b = random byte 0-255
P(hit) = (256 − difesa) / 256
```

`difesa` (defense) is byte `+3D` of the target ship's model, that is its defense against random-outcome attacks.
Success: message 50 “A missile has reached its target” and the damage on the ship. Failure: nothing.

The resulting probabilities for the original's classes (`docs/originale/prestazioni.md`):

| Target | Defense | P(hit) |
|---|---|---|
| Kara, Kirov, Slava, Krivak II | 90 | 65% |
| Oscar | 128 | 50% |
| Oliver Hazard Perry in SCENE9A and SCENE9B, and in the library and test files | 128 | 50% |
| Nimitz, Kidd, Oliver Hazard Perry in SCENE8 and SCENE9C | 15-16 | 94% |
| Iowa | 17 | 93% |
| Koni, Sacramento | 5 | 98% |
| Forrest Sherman, merchants | 0 | 100% |

The byte comes from the scene's model, not from the class: the same class can have two. In the Enhanced, for model
missiles, these figures hold only for a ship at general quarters, with a free channel and without Phalanx (§2.6).

There is no flight in the handler: no altitude, course, seeker activation, in-flight target selection, nor range. A
missile launched at 10 km and one at 100 km arrive after the same 20 s. This holds in the Classic, for the AI and for
the TLAM-C. In the Enhanced the player's Harpoon and TASM fly with the model of §2.9: the handler still runs, but its
ATTACK_RND does nothing (`Missione::attacco_da_missile`), because the outcome comes from the impact.

**The damage.** With the simulation rule the hit goes to the damage physics (`missioni/src/danni_missione.cpp`):
- on a ship with the kit hull: a missile-type explosion 2.5 m above the waterline, on a random side, at a random point
  within 25% of the length from amidships;
- the charge is decided by the missile launched (`testata_missile`): 454 kg for the antiship Tomahawk (family
  `tomahawk`), 221 kg for the Harpoon. The missile is the family of that launcher's last launch
  (`Missione::applica_attacco`, from the launch list). For the player it is the family of the tube that fires
  (`Missione::registra_lancio_missile`, during the launch from the tube): even though Harpoon and antiship Tomahawk have
  the same handler, the missile remains the one in the tube. For the others it is the family whose handler in the
  mission's weapons block is the one that executed MISSILE;
- if the missile is not known (as a rule the AI's launches, which run in the handlers of their behaviors), the
  launcher's class decides:
  221 kg for 688, Sturgeon and Trafalgar (the Harpoon); 750 kg for Oscar and Kirov (P-700 Granit); 1,000 kg for the Slava
  (P-500 Bazalt); 500 kg for the Charlie II (P-120 Malakhit) and for the others;
- on a submarine, only if she is surfaced (depth up to 5 m): 220 kg at 2 m, for each missile
  (`DanniSottomarini::colpisci`).

Fires, flooding and sinking are in chapters E1 and E2.

### 2.4 TLAM-C and Sea Lance

- **TLAM-C.** It has no target at sea. The launch is the log event `lancio_giocatore`, with the weapon `tlam_c`
  (the log's `lancio_senza_arma`). It never uses the `tomahawk` handler, which in the missions is the antiship TASM.
  A mission that wants to count land attacks declares `attacco_terra = { gestore = "..." }` in `armi`
  (`docs/09` §5, `data/missioni/API.md`): the handler starts at every player launch, and an `m688.lancio_missile(u)`
  of its own does not count a second launch. Without it, the launch stays only in the log. No mission in the game
  declares it today (28/10/2026).
- **TLAM-C in the Enhanced** (with the missile catalog): the model of §2.10 starts before the handler. Without a mission
  chosen from the onboard library the launch is refused.
- **Sea Lance.** In the Enhanced it is a what-if, only with the player's option (chapter D5). It is launched by the
  mission's `sea_lance` handler. In the original's scenes that handler mostly creates a torpedo (Mk 48 in eleven
  scenes, Spearfish, Mk 50 or “Sealance Torpedo” in the others: `docs/originale/prestazioni.md`). If the class is in
  the torpedo table, that torpedo runs with the Enhanced model (chapter D1); otherwise it stays Classic. In the Classic
  it is not a wire-guided weapon.

### 2.5 Counter-detection

- **The acoustic event.** MISSILE opens an event of 900 steps (100 s) on the boat. In the original an event reveals the
  unit to everyone within 20 miles, in every direction (`docs/originale/sensori_e_navigazione.md` §4).
- **The message.** When another unit launches, the player gets message 48 “Detected a missile launch, captain!”.
- **The effect.** The app draws every launch in the list (`app/partita.cpp`, `Effetti::lancio_missile`,
  `docs/10_danni_affondamento_esplosioni.md` §10.15). The list holds the launches of the MISSILE instruction and every
  missile of the §2.9 model (`missione_missili.cpp`): player and AI, from submarine and from ship, inert ones included.
  The TLAM enters it with the course toward landfall. If the script and the model launch at the same instant from the
  same unit, there is only one entry, with the model's weapon and course.
  - **from a submarine:** capsule or booster breaking the surface, flash and smoke;
  - **from a ship** (`da_nave`): no ascent, capsule or spray; the flash at ignition, a cloud of smoke that wraps the
    deck and the same trajectory of the profile, starting from 6 m above the sea;
  - **from aircraft:** no effect yet.

  The profile follows the start of the weapon id (model ids carry the variant, like `harpoon_84c` or `tlam_c`):
  `harpoon` like the Harpoon; `tasm`, `tlam` and `tomahawk` like the Tomahawk; `p500`, `p700`, `p1000` and `granit`
  like the Granit.
  Without a known weapon the class decides: Granit for the Oscar, Malakhit for the Charlie II, Ametist for the Charlie,
  Harpoon for American submarines, Vodopad for the other submarines, Malakhit for ships.
- **The transients.** The core has the missile launch sequences for the acoustic scene
  (`nucleo/src/transitori_armi.cpp`, `transitori_lancio`): tube door and air slug, then the Harpoon capsule broaching
  after 20-60 s, or the Tomahawk booster; from the VLS tubes the hatch and the booster. The mission emits them for the
  weapons that become units (`Missione::passo_transitori_armi`). The handler's missile is not one: for it, today, only
  the original's acoustic event applies. **Planned** with the flight (roadmap, item 25).

### 2.6 Ship defenses

**In the Classic, in scripts and in launches without the model** the only defense is the `difesa` byte of §2.3. It does
not depend on the ship's alert or on the salvo: two missiles against a Kirov are two independent rolls, each at 65%.

**In the Enhanced, for every model missile (§2.9) that reaches a ship,** there are three rules
(`nucleo/difese_navi.hpp`, `ImpegnoDifese::arrivo`). The player and the AI go through the same code, which does not look
at who launched. Missile by missile, in order of arrival:

1. **The channel.** If the ship has a free channel, the missile ties it up for 30 s and the byte, scaled by the alert, can
   stop it. With all channels tied up the byte is not rolled: that is saturation.
2. **The Phalanx.** If the missile got through and there is a free mount, the mount engages it once and can stop it.
3. **The hit.** If it got through there as well, the missile hits (§2.9).

**The alert.** The byte holds for a ship at general quarters; below that, the ship uses only part of it. The factor scales
the byte (rounded down) and the Phalanx probability:

| Alert (chapter E6) | Factor |
|---|---|
| A0 | 0.5 |
| A1 | 0.75 |
| A2, A3, or forces off | 1.0 |

- **Which alert counts:** the one the ship could have had, that is the maximum between the level of her force when the
  missile was launched and the unit's level at arrival. The launch is a provocation and at once takes the target force to
  war and to A2 (`passo_forze`), but the ship cannot know that. So every missile carries with it the snapshot of the
  levels of all forces at launch (`MissileMissione::forze_al_lancio`): the target is chosen by the seeker in flight, it
  is not known at launch.
- **The first missile wakes the ship up:** a hit or a stopped missile gives her the `arma` event, and the next missile
  finds A3. Surprise works only once. A stopped exercise missile does not give the event.

**Channels and mounts.** A channel is tied up for every missile that arrives, even if the byte then does not stop it. Four
tubes with the slide valve (0, 4, 20, 24 s, §2.9) fit within the 30 s, like an AI salvo at 4 s; two salvos separated by
a reload do not. A mount stays tied up for the time the missile takes to cross its range, 1,490 m / speed: 6.2 s at
240 m/s, 3.3 s at 450 m/s. A single mount against Harpoons at 4 s engages every other one; against P-500s at 4 s it
engages them all.

| Phalanx | Value |
|---|---|
| probability of stopping, Block 0 | 0.35 |
| probability of stopping, Block 1 (the Iowa only, from 1988) | 0.45 |
| against a supersonic missile, above 340 m/s | × 0.5: P-700 and P-500 yes; P-120 (300 m/s), Harpoon and TASM no |

**The classes** (`data/motore/missili.toml`, `[[difesa_nave]]`, from `tools/pipeline/missili.py`, with source and
confidence for each row):

| Class | Phalanx | Channels | Basis of the channels |
|---|---|---|---|
| Perry | 1 | 1 | Mk 13 |
| Knox | 1 (§7) | 1 | BPDMS |
| Spruance | 2 (**ESTIMATE**) | 1 | Sea Sparrow Mk 29 |
| Kidd | 2 | 2 | 2 Mk 26 |
| Ticonderoga | 2 | 2 | 2 Mk 26 or vertical launch |
| Nimitz | 3 | 3 | 3 Mk 29 |
| Kitty Hawk | 3 (**ESTIMATE**) | 3 | as the Nimitz |
| Iowa | 4 | 1 | no surface-to-air missiles |
| Sacramento | 2 | 1 | Sea Sparrow |
| Krivak II | 0 | 2 | 2 Osa-M |
| Kara | 0 | 4 | 2 Shtorm, 2 Osa-M |
| Kirov, Slava | 0 | 3 | S-300F, 2 Osa-M |
| Udaloy | 0 | 4 | Kinzhal, 4 targets |
| Koni, Nanuchka, Grisha III | 0 | 1 | 1 Osa-M |
| Type 22, Type 22 batch 2 | 0 | 2 | 2 Sea Wolf |
| Oslo | 0 | 1 | Sea Sparrow |
| Hauk, Stockholm | 0 | 1 | no surface-to-air missiles |

One channel per launcher, the dossier's rule for the Osa, with at least 1 even without missiles: the byte of a ship
without missiles is her guns and countermeasures. All **ESTIMATE**, except the Kinzhal.

**Who is left out.** A class outside the table, such as merchants, rolls the full byte without limits, at any alert. So
does a surfaced submarine, and it does not receive the `arma` event from a stopped missile.

**The outcomes.** Exact calculation of the rules (`tools/re/prove/difese_navi/calcolo_esiti.py`), with no flight and no
failures: the missile reaches impact with a reliability of 0.95 (§2.9). A single missile, P(hit):

| Ship (byte) | Byte only | A0 | A1 | A2-A3 | A2-A3, P-500 |
|---|---|---|---|---|---|
| Krivak, Kara, Slava, Kirov (90) | 65% | 82% | 74% | 65% | 65% |
| Nanuchka, Koni (40) | 84% | 92% | 88% | 84% | 84% |
| Perry (15), Nimitz (15), Kidd (16) | 94% | 80% | 70-71% | 61% | 77-78% |
| Perry, Knox (128) | 50% | 62% | 46% | 32% | 41% |
| Spruance (0) | 100% | 82% | 74% | 65% | 82% |
| Iowa (17) | 93% | 75% | 63% | 51% | 72% |
| Sacramento (5) | 98% | 82% | 73% | 64% | 81% |
| Merchant (0) | 100% | 100% | 100% | 100% | 100% |

Expected hits per salvo, ship at A2, byte only → with the rules:

| Ship (byte) | Harpoon, 2 at 4 s | Harpoon, 4 at 4 s | P-500, 4 at 4 s |
|---|---|---|---|
| Krivak (90) | 1.30 → 1.30 | 2.59 → 3.30 | 2.59 → 3.30 |
| Slava, Kirov (90) | 1.30 → 1.30 | 2.59 → 2.95 | 2.59 → 2.95 |
| Kara (90) | 1.30 → 1.30 | 2.59 → 2.59 | 2.59 → 2.59 |
| Perry (15) | 1.88 → 1.59 | 3.77 → 3.24 | 3.77 → 3.25 |
| Perry (128) | 1.00 → 1.15 | 2.00 → 2.80 | 2.00 → 2.89 |
| Kidd (16) | 1.88 → 1.22 | 3.75 → 2.52 | 3.75 → 3.20 |
| Nimitz (15) | 1.88 → 1.22 | 3.77 → 2.49 | 3.77 → 3.15 |
| Iowa (17) | 1.87 → 1.06 | 3.73 → 2.16 | 3.73 → 3.05 |

In words: American ships, with the Phalanx, come down close to the Soviets; Soviet ships at general quarters do not change
against two missiles and suffer against four, so concentrating the salvo pays; surprise pays little: two Harpoons on a
Krivak score 1.47 hits from A0 and 1.30 from A2.

### 2.7 Enemy missiles

- **Antiship.** The AI scripts use the same instructions: MISSILE and, after the delay, ATTACK_RND on the target.
  The probability is the target's `(256 − difesa) / 256`, the damage the script's. In the Enhanced the charge is that
  of the launcher's class (§2.3).
- **The scripts' MISSILE in the Enhanced.** If the class has the model missile (`per_classe`), the MISSILE flies with
  the model of §2.9, with the plan on the unit's solution. With an invalid plan the launch does not go: no noise, no
  warning to the player, ATTACK_RND silent (`missile_dello_script`, `EsitoMissileScript`). A class without the model
  missile keeps the script's launch.
- **Antiship without a script** (Enhanced, `Missione::passo_missili_ia`, by the runtime; docs/18, entries of
  29/10/2026). The AI fires on its own, with the flight model and the same plan as the player: out of range, or below
  the minimum range, the missile does not go. At impact the defenses of §2.6 apply, as for the player.
  - **Who fires:** ships with the class's antiship missile (Slava, Kirov, Nanuchka, Perry, Spruance, Kidd, Iowa);
    Oscar and Charlie II; Western SSNs with the Harpoon from the tubes of their loadout. Submarines first come up to
    launch depth and slow to launch speed, then resume their previous depth and speed.
  - **At whom:** a classified surface target:
    - by the sonar operator, by sight (the booklet), by a radar identified on ESM, or by a long-held radar contact. A
      long-held contact on passive sonar alone is not enough: with the SQR-19 a Perry held a Soviet freighter for hours
      at 30 km and fired Harpoons at it (30/10/2026);
    - or with a 5-minute track of a contact that behaves like a military unit (above 18 knots, maneuvering, or close
      to a known military unit of its side);
    - always, if the mission declares `zona_di_guerra = true`.

    Never at what it believes neutral nor at noncombatants. Never at a contact that sight or the sonar operator believe
    to be a merchant, even if the believed class is wrong.
  - **The clear search area:** the plan is the player's (§2.9). If in the seeker's search area, besides the target,
    there is a contact believed neutral or of unknown side, the AI does not fire and tries again later, like someone
    who sees the box on the chart. In SCENE8A a Perry's Harpoon against the Alfa locked onto a fishing boat from the
    traffic.
  - **When:** only with weapons free, only in the Enhanced with the AI's forces and weapons. Never in the original
    missions; the Classic stays with ATTACK_RND.
  - **How many:** every launcher in `missili.toml` (`[[lanciatore]]`) has two numbers:
  - `salva`, the missiles in a salvo: 4 for Slava, Kirov, Oscar and Iowa, 3 for the Nanuchka, 2 for the others. A
    surfaced submarine always fires one;
  - `riserva`, the missiles for the salvos after the first: Oscar 24, Kirov 20, Slava and Iowa 16, Charlie II, Spruance
    and Kidd 8, Nanuchka 6, Perry 4. Western SSNs have reserve 0 and fire from the tubes of their loadout; 0 means the
    engine's estimate for the class.

  The missiles of a salvo go 4 s apart, after one minute of reaction (`FRA_MISSILI_SALVA_S`). After the last one there are 120 s of
  damage assessment (`DOPO_SALVA_S`) before another salvo. All these numbers are game **ESTIMATES**.
- **Against the player's boat.** In the boat's damage physics (chapter B3) a missile counts only if the boat is
  surfaced.
- **Standoff antisubmarine weapons.** In the original the ships' standoff antisubmarine weapons (SS-N-14, ASROC) do not
  fly: a torpedo is born in the water close to the target (`docs/originale/comportamenti_ia.md`, ASW ship, item 3).
  That torpedo, if the class is in the table, runs with the Enhanced model (chapter D1).

### 2.8 In the debriefing

The log (`missioni/src/registro_missione.cpp`) puts every missile launch without a unit among the events: for the player
`lancio_giocatore` with the weapon family (`harpoon`, `tomahawk`); for a hostile unit `lancio_nemico`, with the weapon
“missile”, known if the player holds contact on it. A launch already logged in the previous 2.5 s is not repeated. An
ATTACK_RND hit without a launcher goes to whoever last launched against the victim, within 300 s. The count of launches
per weapon goes to the statistics (chapter F1).

### 2.9 The plan, the flight and the firing page (Enhanced)

Only in the Enhanced with catalog missiles, for the player's tubes with a Harpoon (UGM-84A or 84C, depending on the year)
or a TASM. The TLAM-C has its own model (§2.10). The design is `docs/21_stazione_missili.md`, the research dossier 27.
The parts:
- the pure module `nucleo/missili.hpp`, by trailer-1: data, plan, flight, search and lock-on;
- the hookup to the mission, by the runtime: `missioni/src/missione_missili.cpp`;
- the F7 page, by the main session: `app/stazione_missili`.

**Two worlds.** The **plan** uses only what the boat knows:
- her **estimated** position, with the uncertain navigation of chapter C12;
- the target solution with its ellipse;
- the contacts she knows, with the believed class.

The **flight** instead starts from the boat's **true** position, but follows the plan's course. The offset between
estimated and true position at launch shifts the whole geometry: the leg over the sea is inertial and nothing corrects it.

**Class data** (`data/motore/missili.toml`, from `tools/pipeline/missili.py`, confidence medium):

| Missile | Speed | Range | Minimum range | Launch | Seeker (small, medium, large) | Warhead | PWR + ALN |
|---|---|---|---|---|---|---|---|
| UGM-84A Harpoon (1981-1997), pop-up | 240 m/s | 111 km | 5.6 km | 20-60 m, 10 kn at most | 12, 18, 23 km | 221 kg | 30 + 30 s |
| UGM-84C Harpoon (1982-1997), sea-skimming | 240 m/s | 111 km | 5.6 km | 20-60 m, 10 kn at most | 12, 18, 23 km | 221 kg | 30 + 30 s |
| UGM-109B TASM (1983-1994), with ESM | 245 m/s | 460 km | 9.3 km | down to 60 m, 10 kn at most | 15, 25, 35 km | 454 kg | 600 + 600 s |

**The data source** (`Missione::bersaglio_missile`):

| Source | What it gives | Error (1 σ) |
|---|---|---|
| TMA | the MATE solution, sent by the station; without it, the contact's position or the crew's TMA | from the MATE (below); without it: 15% in range, 1° across |
| periscope | the stadimeter range, correctable by hand in 500 m steps | 5% in range, 0.5° across |
| ESM | bearing only | BOL only |
| radio | the radio plot report, geographic, with the ellipse swelling from the time of the position (30 knots without the motion) | the report's, plus the boat's navigation |

Against a target from her own sonar the geometry is relative and the navigation error does not count; against radio data
it adds up. **The MATE** sends its solution to the missile tubes when it changes, at most every 10 s, rounded (100 m,
1°, half a knot):
- the cross error comes from the root mean square of the bearings against the solution;
- the range error is 20% (ESTIMATE, dossier 05 §1.4: error 10-20%).

It goes as orders, so the replay repeats it. Not in the sandbox.

**The plan** (`pianifica`): course, time of flight, predicted point, seeker activation, search area and probability.
- **RBL:** the missile flies to the predicted point and searches in a **box** on the ellipse at arrival. The half depth is
  1.7, 2.5 or 3.5 σ (small, medium, large), with a minimum of 5, 10 or 15 km. The half width has a minimum of 3, 6 or
  10 km.
- **BOL:** the missile searches in a **fan** from the activation point (SRCH): the half-angle starts at 15° and widens by
  7.5° every 10 s, up to 45°. It ends at self-destruct (DSTR) or at maximum range.
- **TASM:** a **serpentine** from the predicted point, with 40 km legs 25 km apart.
- **Estimated probability of success:** P(the target is in the area) × P(it is the first echo taken among the known
  contacts) × reliability (0.95). It is on the estimated solution, without the ship defenses.
- **Blocking warnings:** out of range, too close, depth beyond the maximum, BOL only (without range), no target. They
  block the launch.
- **Warnings only:** speed beyond the maximum, below the Harpoon's minimum depth (more failures in the ascent), sea state
  beyond the seeker's maximum, data older than 30 minutes, neutrals in the area, friendlies in the area, target course
  unknown. Friendlies come from the class you gave the contact: the warning does not tell you whose a contact is that you
  have not classified. The player can fire anyway; the AI and the commanding officer cannot (chapter E6, §2.13.1).

**Preparation** (PWR and ALN lights): power-up, then alignment. A missile loaded before the mission starts out already
ready; after the first launch from a tube the next one is prepared from scratch (game ESTIMATE). **RDY** wants a valid
plan and ALN. **SLIDE:** only one valve open per side. After a launch the same side waits 20 s and the other 4 s
(ESTIMATE, docs/21 §3.3: 15-25 and 3-5 s). On the 688 tubes 1 and 3 are to starboard, 2 and 4 to port.

**The flight** (`Missile`): capsule or booster ascent, cruise at the missile's altitude on the plan's course, seeker
activation, search, tracking, terminal phase, impact. Without lock-on it runs out of fuel and falls.
- **Seeker:** the DSQ-28 is a sequential-search radar without classification. It takes the **first valid echo** in the
  area, starting from the nearest, enemy or neutral alike (dossier 27 §3). The largest echo in the area is always taken;
  a smaller one with P 0.4 (`p_acquisizione_scorta`, Becker, ESTIMATE), otherwise the seeker moves on to the next. The
  plan estimates the same thing, and counts that an echo larger than the target “steals” it with P 0.97. The launcher is
  not among the echoes (`Missione::passo_missili`, since 04/11/2026): before, a TASM on a serpentine could come back onto
  the surfaced boat that had launched it.
- **False targets:** a unit with bit 0x80 (the “CRUISE MISSILE TARGET” of SCENE0A) is not an echo for anyone, except for
  the missile that designated it (`PianoTiro::contatto`, since 04/11/2026). Before, the TASMs of 0A overflew it and took
  the ferry at 28 km.
- **TASM:** the ESM prefers whoever has switched on the radars of the wanted class.
- **Sea:** beyond the seeker's maximum the range drops by 30% and lock-on can be lost.
- **Failures:** one missile in twenty fails in the ascent or in flight (reliability 0.95, GAO 1995).
- **Lock-on:** at the first lock-on of a player missile comes message 479 “The missile has acquired the target”, once
  per missile, only if the player can know it. He sees it himself, with the periscope head out of the water and the
  target within the periscope horizon (against a 20 m superstructure). Or a friendly unit that holds the target in
  contact reports it to him, not a submerged submarine. **ESTIMATE**: in 1989 the missile has no link with the boat.
- **The end without impact:** a missile that runs out of fuel without lock-on, or fails, writes `fine_missile` in the
  log (chapter F1): fuel exhausted or failure, the class, the seconds of flight, the point. For all launchers. Whoever
  launched it does not know: for him the missile simply does not arrive.

**The impact** (`Missione::passo_missili`): on the ship locked onto, which may not be the target. First the defenses: on
a ship the three rules of §2.6; on a surfaced submarine the full byte, like ATTACK_RND (§2.3). A stopped missile blows up
500 m short and writes `fine_missile` with code 2 (`missile_abbattuto`). If it gets through, message 50 and the attack
damage: 75 × warhead / 221, at least 30, with
the damage physics where there is one. The hit belongs to whoever launched that missile, with the weapon: before, the log
gave it to the victim's +62, which does not apply there (`Colpo::lanciatore`; the victim's field stays as it was for the
scripts). Missiles in flight are mission units (weapon category).

**The firing page** (Weapons station, F7; Volume 1, §6.4):
- **it opens by itself** when the selected tube has a catalog missile; Tab goes back to the torpedoes;
- **at the top, the firing chart:** the Navigation chart with the target estimate, predicted point, missile course,
  seeker activation, search area, contacts in the area (warning on neutrals), the target's radar horizon, a 3-mile datum
  on the launch point. After the launch the missiles in flight are shown as an estimate from the time of flight, dashed
  and marked “ESTIMATE”, never from the truth;
- **at the bottom left, the console:** MK 117 FIRE CONTROL on the Flight I, CCS MK 1 on the Flight II, BSY-1 on the
  688I. One row per parameter; the selectable rows are SOURCE, RANGE (periscope only), MODE, SEARCH (RBL) or SRCH and
  DSTR (BOL), PREPARATION;
- **at the bottom right, the Weapons Launch Console:** per tube the PWR, ALN, RDY, DOOR and SLIDE lights and the FIRE
  button with its cover.

| Key | Action |
|---|---|
| up and down arrows | the console row |
| left and right arrows | the value: the source in rotation (TMA, periscope, ESM, radio); the range ±500 m; RBL or BOL; small, medium, large; SRCH and DSTR in one-mile steps (0 = default); the preparation (right starts, left shuts down) |
| Shift+L | raises or lowers the FIRE cover |
| L | launches, only with the cover raised (otherwise “COVER CLOSED”); then the cover drops back, and likewise on a change of tube |
| I, O | zooms the chart in or out: 2, 5, 10, 20, 50, 100, 200 km; on opening it is automatic |
| C | centers the chart on the target or on the launch area, in rotation |
| Tab | goes back to the torpedoes |
| 1-4, 7, G | tube and target, as on the torpedo page |

With the mouse the console rows and the FIRE button can be clicked. The launch goes through `StazioneArmi::lancia`, which
with a missile wants RDY and the slide valve free (§2.2).

### 2.10 The model's TLAM-C (Enhanced)

The runtime hooked it up on 28/10/2026 (`missioni/src/missione_missili.cpp`). The pure module is in `nucleo/missili.hpp`
(`valuta_tlam`, `esito_tlam`); the research in dossier 27 §4. In 1989 everything was planned ashore: the boat sails with
a **mission package** and can only choose which one to execute, when, and whether to launch.

**The onboard library** is the mission's `tlam` field, one TLAM mission per element:

| Field | What it is |
|---|---|
| `id` | the mission number, the one the execute order cites |
| `bersaglio` | the target's name ashore |
| `plp = {x, y}` | the planned launch point, in meters on the theater |
| `landfall = {x, y}` | the first point over land, the first TERCOM map |
| `tot_s` | the time on target, in seconds from the start of the mission |
| `finestra_s` | the tolerance on the time, as a rule 600 s |
| `tratta_terra_m` | the overland leg to the target |
| `mezza_mappa_m` | the half width of the first map, as a rule 2.5 miles (ESTIMATE) |

**The execute order** arrives by radio: a mission message with `esecuzione_tlam = "<id>"` makes that mission executable
when the boat receives it (chapter C11). Without the order the missiles are prepared but do not go.

**The panel**, on the boat's **estimated** position and on her declared navigation sigma (chapter C12):

| Status | Condition |
|---|---|
| VALID | within 10 miles of the launch point, inside the window |
| REPLAN | between 10 and 40 miles: the CCS recomputes the sea leg in 10 minutes, which count against the window |
| INVALID | beyond 40 miles, or the route (sea plus land) beyond the 875 km range |
| OUT OF WINDOW | the launch time needed to arrive at the time on target is off by more than the window |

- **Time of flight:** ascent and booster, plus (sea up to landfall + overland leg) / 245 m/s. The launch time is the time
  on target minus the time of flight.
- **Probability of acquiring the first map:** `1 − exp(−H² / 2σ²)`, with `H` the half map. The `σ` sums:
  - the boat's position error;
  - the drift of the missile's inertial system over the sea, 0.5 miles per hour;
  - a tenth of a degree of course.
- **RDY** wants status VALID or REPLAN, ALN and the order received.

**The outcome** instead uses the **true** position and the true navigation error (`Missione::lancia_tlam`). The missile:
- **launches** if the true status is not INVALID;
- **flies** with 95% reliability (GAO 1995);
- **acquires the first map** with the true probability.

If it gets lost, it falls into the sea (in-flight failure) or beyond the landfall, on inertial. This is the key point of
dossier 27 §4: a crew “confident and wrong” sees “VALID” and a high probability and misses the landfall. The boat's
error passes one for one to the missile, and the sea leg does not correct it. A fix before launch costs exposure and buys
probability.

**The firing page** (`app/stazione_missili.cpp`, the TLAM in the selected tube): two rows, MISSION and PREPARATION.
- **MISSION:** right and left give the `campo_missile` order with the `missione_tlam` field, cycling through the library;
  without a library “LIBRARY EMPTY”.
- **The read-only rows**, on the estimated position:
  - STATUS with the validity (green, yellow with the minutes of replanning, red) and the distance from the PLP;
  - NAVIGATION “P TERCOM”, green from 0.8;
  - LAUNCH, the time and the time of flight;
  - ORDER: received, waiting, or not authenticated (I12: an order with the wrong authentication does not arm the
    mission);
  - the depth and speed CHECKS.

**The outcome** (`Missione::passo_missili`), at the time of arrival:
- **the truth to the log:** the `esito_tlam` event, with the mission, the target, arrived or not, the time of flight,
  the point and whether it arrived within the window. The debriefing writes it as “TLAM mission 0521: hit …” or “lost
  before …”;
- **to the player, the BDA:** by radio, 1,800 s later (`BDA_TLAM_S`, **ESTIMATE**), from COMSUBLANT, PRIORITY, SECRET:
  “BDA TLAM MISSION n: TARGET … HIT.” or “… NO EFFECT OBSERVED ON ….”;
- **the `tlam` objective** of the missions counts the TLAMs that arrived, within the window if required, of one mission
  or of all.

The tests: `prove_missili.cpp` (the four validities, the acquisition of the first map, the “confident and wrong”),
`prove_missili_missione.cpp` (from the library to the order to the launch; the unauthentic order),
`prove_stazione_missili.cpp` (the M2: the mission from the library, the order from the radio, the launch area),
`prove_libreria_missioni.cpp` (I12), `prove_scenario_missione.cpp` (the library and the objective in the writer). Run on
29/10/2026: 10 cases out of 10.

**The AI** that drives the 688 (the AI commanding officer of the sandbox and of games without a player) chooses the first
mission in the library, then waits for the order (`comandante_ia.cpp`).

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Launch rules, order of the checks, 5 miles, 20 feet | the original's executable (`1000:790C`), `docs/originale/sensori_e_navigazione.md` §10.2 | high |
| Delay, damage and ATTACK_RND | scene scripts, `docs/04_vm_missioni.md`, `docs/originale/prestazioni.md` | high |
| Class defense | models of the original's scenes | high (as 1989 data) |
| 100 s acoustic event, 20-mile range | `docs/originale/sensori_e_navigazione.md` §4 | high |
| Performance of the catalog weapons | dossier 14 §2.2, §2.3, §2.5 | medium (Sea Lance low) |
| Warheads by launcher class | dossier 07 §4.1; dossier 05 §3.1 | medium |
| Salvo and reserve of the AI's antiship fire, intervals between missiles and after the salvo | `missili.toml`, `missione_missili.cpp` | **ESTIMATE** |
| Impact point: 2.5 m above the waterline, ±25% of the length | no source | **ESTIMATE** |
| Harpoon and TASM data (`missili.toml`) | dossier 27, dossier 05 §1-§3, dossier 14 | medium |
| RBL box in sigma, BOL fan, TASM serpentine | dossier 27 §3.1 (Becker, NPS 1986) | **GAME ESTIMATE** |
| First valid echo, P 0.4 for an echo that is not the largest, 0.97 in the plan | dossier 27 §3 | **ESTIMATE** |
| Slide valve 20 s and 4 s, PWR and ALN preparation | dossier 27 §2 | **ESTIMATE** |
| Error of the MATE solution: 20% in range | dossier 05 §1.4 | **ESTIMATE** |
| TLAM: validity at 10 and 40 miles, 10-minute window, replanning in 10 minutes | dossier 27 §4.2 | **ESTIMATE** |
| TLAM: acquisition of the first map, drift 0.5 nm/h, half map 2.5 nm | dossier 27 §4.2, OTH notes §6.2 | **ESTIMATE** |
| TLAM: range from a submarine 875 km, reliability 95% | GAO 1995 (dossier 05 §2.4) | medium |
| Defenses: factor 0.5 at A0 | dossier 05 §4.3 (ratio between low readiness and alert, 0.48, rounded) | **ESTIMATE** |
| Defenses: factor 0.75 at A1 | halfway between A0 and A2 | **ESTIMATE** |
| Defenses: channels per class, 30 s per missile | dossier 05 §4.2 and §4.4 (Osa-M, 2 rounds per minute); the Kinzhal medium | **ESTIMATE** |
| Defenses: Phalanx per class | dossier 01 §4.1, dossier 22, encyclopedia, kit model | medium; Spruance and Kitty Hawk **ESTIMATE** |
| Defenses: Phalanx probability 0.35 and 0.45, × 0.5 against a supersonic missile | dossier 05 §4.4 | the dossier's **ESTIMATE** |
| Defenses: supersonic threshold 340 m/s | no source, it separates the catalog missiles | **ESTIMATE** |
| Defenses: Block 1 on the Iowa from 1988, the others never | dossier 05 §4.1 for the Iowa; the rest of the program is missing | conservative **ESTIMATE** |
| Defenses: mount tied up 1,490 m / speed | effective range of the Block 0, dossier 05 §4.1 | calculation |

Dossier 05 also has the salvo doctrine (§1.6) and the historical probability of hitting a defended ship, about 0.44 for
Exocet and Harpoon (§4.3). The rules of §2.6 are not calibrated on that number: with 65% at impact and 0.95 reliability,
the Soviet byte stays above it, and it is the original's data.

## 4. Classic and Enhanced

In the Classic §2.2 applies, and §2.3 up to ATTACK_RND: the damage takes 75 integrity points from the ship. The original
missions have the Harpoon in tube 7 (in a single scene the Tomahawk); the handlers of the Sea Lance and Tomahawk
families, in the scenes that do not use them, are mostly those of a torpedo (`docs/originale/prestazioni.md`).

Only in the Enhanced:
- the loadout (TASM, TLAM-C, VLS tubes, missiles in the torpedo tubes; chapter D5);
- the physical damage of the warhead (§2.3);
- the plan, the preparation, the flight and the firing page of the player's Harpoon and TASM (§2.9);
- ship defenses against model missiles (§2.6);
- the launch effect and the log entry.

## 5. How it shows in the game

Volume 1, §6.4 (missiles) and §6.2 (tubes and launch).

- **Weapons station** (F7): M selects tube 7 (message 223 “Missile tube selected”); the second click arms it (messages
  12-14 “Missile armed”); G selects the target; L launches. In the Enhanced, with a catalog missile in the selected
  tube, the firing page (§2.9): firing chart, console and Weapons Launch Console; Shift+L the cover, L the launch.
- **Refusal messages**: 226 weapon not armed; 227 a target is needed; 228 surface units only; 229 range needed;
  230 target too close; 231 periscope depth.
- **After the launch**: 49 missile launched; 479 missile acquired the target, if it can be known; 50 missile on target;
  for others' launches, 48.
- **Periscope**: the capsule or booster breaking the surface, the flash and the smoke, also for launches from the firing
  page and the TLAM; from ships the flash and the cloud over the deck; on the ship hit, flames and smoke (chapter E1).
- **Debriefing**: launches per weapon and hits (chapter F1).

## 6. Calibration and tests

No calibration: the Classic's probabilities are the 1989 ones, the values of §2.6 come from the dossier or are
**ESTIMATE**.

Tests:
- `test/prove_armi_giocatore.cpp` (`armi:`): “tube 7 missile checks in the original's order”;
- `test/prove_danni_sottomarini.cpp` (`missioni:`): “missile launches logged for the effects”; (`effetti:`): “missiles
  launched by a submerged submarine”, with the subcase of the launch from a ship's deck;
- `test/prove_effetti.cpp` (`effetti:`): “ship hit by a missile, flames and a column of smoke downwind”;
- `test/prove_transitori_armi.cpp` (`transitori armi:`): “the launch from the tube in sequence”;
- `test/prove_carico.cpp` (`carico:`): “Flight II, the allowance Tomahawks in the VLS tubes”.

The model of §2.9:
- `test/prove_missili.cpp` (`missili:`):
  - the catalog with source and confidence, and the classes by year;
  - the ellipse that grows with known motion and without it;
  - the RBL box on the predicted point, scaling with sigma; out of range and too close block;
  - below the Harpoon's minimum depth, a warning and more failures;
  - the BOL fan and the TASM serpentine;
  - contacts in the area from the nearest, the neutrals warning, the probability that drops;
  - the preparation;
  - the flight to the predicted point, and a navigation offset that shifts everything;
  - the first valid echo even if neutral, and the TASM that prefers whoever is emitting;
  - the TLAM;
  - deterministic from the seed.
- `test/prove_missili_missione.cpp`: the tube's fire, the launch and the first echo; same seed, same flight; without a
  valid plan the launch does not go, and BOL goes with bearing only; the TLAM, from the library to the execute order to
  the launch (without a mission it does not go, without the order it is not RDY); a Perry near the Slava reports the
  lock-on (479), and with the plan at 60 km the missile finds nothing and ends up in the log (`fine_missile`);
- `data/missioni/prove/PROVA_M2_TLAM.lua`: the test scene, with two library missions in the Barents Sea.
- `test/prove_stazione_missili.cpp`: the console commands become the right orders; the FIRE cover, the zoom and the
  centering; the firing chart and the panel on scene M1; the contacts in the area and the missiles in flight as
  ESTIMATE.

The defenses of §2.6:
- `test/prove_difese_navi.cpp` (`difese delle navi:`): the alert that scales byte and Phalanx; channels and mounts tied
  up; the supersonic case and the Block 1; the class outside the table with the same random sequence; the frequencies over
  20,000 trials against `calcolo_esiti.py`, within 1%; same seed, same outcome;
- `test/prove_missili_missione.cpp` (`difese delle navi nella missione:`): saturation for the player and for the AI; the
  salvo on the Perry; the provocation of the launch that does not count; the stopped missile that raises the alert,
  except the exercise one; the surfaced submarine; forces off.
- **Before and after series** (05/11/2026, 10 seeds per scene, fixed binaries; `tools/re/prove/difese_navi/nota_fase2.md`):
  `PROVA_T2_MISSILI` from 8 stopped and 12 on target to 4 and 16, out of 20 P-500s; `PROVA_M3_ORIZZONTE` with the spy
  ship from 40 and 49 to 17 and 55, with 90 P-500s instead of 108 because the Perrys sink sooner; S5 identical. In both
  the only target is the Perry: Soviet ships under a salvo are seen only by the tests. Ten seeds show only the large
  effects; the frequencies are checked by the test.

## 7. Known limits and planned work

- The flight exists in the Enhanced for the antiship missiles of the player and of the AI that have the model (§2.7,
  §2.9). The Classic still uses the handler: fixed time of flight, no range, the target is always the designated one.
- **The AI and missiles:** ships have no ESM receiver in the data (`[esm_di]` in emettitori.toml has only submarines).
  The AI's sonar operator can take a long time to classify a fast ship. TMA on a constant course can estimate the target
  too close, and then a missile with a minimum range (the Charlie II's P-120, 10 km) does not go (docs/18, 29/10/2026).
- The impact damage remains that of ATTACK_RND scaled by the warhead.
- The charges are code constants (`testata_missile`), not the catalog's `testata_kg`: the TASM is worth 454 kg in the
  damage and 450 in the catalog.
- On a surfaced submarine every missile is worth 220 kg, whatever the missile.
- The handler's launch does not produce the capsule and booster transients in the acoustic scene (§2.5).
- Aircraft launches do not yet have an effect in the periscope.
- The Soviet missiles are already in `missili.toml`: P-700, P-500, P-120 and P-70. The P-70 is only in the catalog: no
  `[[lanciatore]]` uses it. The Alfa has no missile launchers.
- **Ship defenses (§2.6) are three rules at impact, not objects:**
  - no surface-to-air missiles, chaff or jamming: the byte sums them up. No tracers or new effects;
  - no firing arcs: all mounts see everything. The Phalanx does not use up rounds;
  - the byte is per scene, not per class. A Perry with byte 128 (32% hits at A2) is better defended than a Kidd (61%),
    because the Phalanx adds to an already high byte. Accepted: changing the bytes would touch some twenty missions
    (04/11/2026);
  - no AK-630, by the user's decision (04/11/2026). An Iowa (51%) is better defended than a Kirov with 8 AK-630s (65%);
  - the Knox has the Phalanx in the defense table, from the encyclopedia, and in play it stops missiles like the others;
    the kit's 3D model, however, does not draw it, so it cannot be seen in the periscope. The Spruance has 2 Phalanx
    mounts only from the kit's 3D model (**ESTIMATE**);
  - the scripts' ATTACK_RND and launches without the model keep the full byte;
  - the second missile of a salvo, launched after the provocation of the first, has the A2 snapshot even if the first
    fails in flight: in that 5% of cases surprise is worth less;
  - the plan's probability remains “without the ship defenses” (§2.9), and the AI does not know the defenses: it does not
    adapt its salvos.

## 8. References

- Code: `nucleo/armi_giocatore.hpp`, `nucleo/src/armi_giocatore.cpp` (`StazioneArmi::lancia`),
  `missioni/src/missione.cpp` (`f_lancio_missile`, `f_attacco_casuale`, `registra_lancio_missile`, the launch by
  family in `Missione::applica`), `missioni/src/danni_missione.cpp` (`testata_missile`),
  `missioni/src/danni_sottomarini.cpp` (`DanniSottomarini::colpisci`), `missioni/src/registro_missione.cpp`, `missioni/src/missione_transitori.cpp`,
  `nucleo/src/transitori_armi.cpp`, `app/partita.cpp`.
- The model of §2.9: `nucleo/missili.hpp`, `nucleo/src/missili.cpp`, `missioni/src/missione_missili.cpp`
  (`bersaglio_missile`, `tiro_missile`, `lancia_missile_modello`, `passo_missili`), `app/stazione_missili.hpp` and
  `.cpp`, `app/interfaccia.cpp` (the MATE solution to the tubes).
- The defenses of §2.6: `nucleo/difese_navi.hpp`, `nucleo/src/difese_navi.cpp`, `missioni/src/missione_forze.cpp`
  (`livelli_forze`, `allerta_contro_missile`); the proposal and the decisions in `tools/re/prove/difese_navi/proposta.md`.
- Data: `data/motore/carico.toml [armi.harpoon]`, `[armi.tasm]`, `[armi.tlam_c]`, `[armi.sea_lance]`;
  `data/motore/missili.toml`, with `[[difesa_nave]]`.
- Research: dossier 05 §1-4; dossier 14 §2.2-2.5; dossier 07 §4.1; dossier 27.
- Design: `docs/21_stazione_missili.md`; `docs/00_ROADMAP.md` item 25; `docs/04_vm_missioni.md`; `docs/10_danni_affondamento_esplosioni.md`
  §10.15; `docs/originale/prestazioni.md`; `docs/originale/sensori_e_navigazione.md` §4 and §10.2.
- Chapters: D5 loadout and reloading, D1 torpedoes, E1 explosions, E2 ship damage and sinking, B3 boat damage,
  F1 log and debriefing.
