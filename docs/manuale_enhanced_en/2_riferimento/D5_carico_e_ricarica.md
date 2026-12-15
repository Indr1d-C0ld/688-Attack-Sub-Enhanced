# D5. Loadout and Reloading

*Author: disassembler. Review of 26/10/2026. Status: reviewed (editor: kit).*

## 1. What it is for

It decides what the boat carries and how long it takes to put a weapon back in the tube. Before sailing, in the **torpedo
room**, the captain chooses the loadout: which torpedoes, how many missiles, whether to carry mines, within the spaces of
the room and the weapons that the mission's depot allows. At sea, after a launch, the tube is reloaded in a few minutes,
and reloading makes noise: the skid and the breech can be heard. With **quiet ship** the reload is silent but takes twice
as long. It is the choice between a quick second salvo and staying hidden.

## 2. The model

The code is in `nucleo/carico.hpp` (the catalog and the torpedo room) and `nucleo/armi_giocatore.hpp` (`StazioneArmi`,
the tubes and reloading); the data in `data/motore/carico.toml`, from `tools/pipeline/carico.py`. In the mission they are
connected by `StazioniMissione::imposta_carico` (`missioni/stazioni_missione.hpp`).

### 2.1 The weapons catalog

Each weapon (`SchedaArma`) has:
- guidance, speed, range, warhead, weight, length and diameter;
- the year of entry into service and of retirement, the spaces it takes in the racks (short mines half a space), whether
  it goes in the VLS tubes;
- the limits: “AI only”, “what-if”, “modern mode only”, nuclear;
- the **family**, that is the weapon of the Weapons station and of the mission handlers (`mk48`, `type53`, `harpoon`,
  `tomahawk`, `sea_lance`, `esca`, `mina`, `attacco_terra`, `esca_mobile`), and the torpedo model (`siluro`, the entry
  in `siluri.toml`, chapter D1);
- the **effectiveness**, from 0 to 3 stars against submerged submarines, surface ships, land targets and as a mine: an
  ESTIMATE from the guidance and the warhead, for the torpedo room's table;
- the silhouette for the graphics, the source and the confidence.

The tube-launched mobile decoys (the Soviet MG-74 Korund, 1974; the American MOSS Mk 70, 1976) are torpedoes as far as
the loadout is concerned: one space in the racks and one tube.

<!-- generato: armi_carico -->
| Weapon | Navy | Family | Guidance | Speed (kn), range (km), warhead (kg) | Slots | In service | Against submarines / surface / land / as a mine | Limits | Source, confidence |
|---|---|---|---|---|---|---|---|---|---|
| Mk 48 Mod 4 | USA | Mk 48 | wire-guided, then active or passive homing | 55, 38, 293 | 1 | from 1980 | ★★★ / ★★★ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.1; high |
| Mk 48 ADCAP | USA | Mk 48 | wire-guided, electronically steered active or passive seeker | 60, 32, 295 | 1 | from 1988 | ★★★ / ★★★ / ☆☆☆ / ☆☆☆ | at most 6 in the first two years | dossier 14 §2.1 and §5.1; medium |
| UGM-84 Harpoon | USA | Harpoon | inertial, J-band active radar; capsule launched from the tube | 560, 140, 221 | 1 | from 1981 | ☆☆☆ / ★★★ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.2; medium |
| UGM-109B Tomahawk TASM | USA | Tomahawk | inertial, active radar, sea-skimming | 475, 460, 450 | 1 (VLS) | from 1983, retired in 1994 | ☆☆☆ / ★★★ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.3; high |
| UGM-109C Tomahawk TLAM-C | USA | land attack | inertial, TERCOM and DSMAC | 475, 1250, 450 | 1 (VLS) | from 1986 | ☆☆☆ / ☆☆☆ / ★★★ / ☆☆☆ | — | dossier 14 §2.3; high |
| UUM-125 Sea Lance | USA | Sea Lance | inertial; capsule, then Mk 50 lightweight torpedo by parachute | 860, 185, 45 | 1 | from 0 | ★★★ / ☆☆☆ / ☆☆☆ / ☆☆☆ | what-if | dossier 14 §2.5; low |
| Mk 67 SLMM | USA | mine | mobile mine: runs up to 13 km, then settles on the bottom | 20, 13, 150 | 1 | from 1983 | ★☆☆ / ★★☆ / ☆☆☆ / ★★★ | — | dossier 14 §2.6; medium |
| Mk 60 CAPTOR | USA | mine | moored: releases a Mk 46 torpedo when a submarine passes | —, —, 44 | 1 | from 1979 | ★★☆ / ☆☆☆ / ☆☆☆ / ★★★ | — | dossier 14 §2.7; high |
| MOSS Mk 70 | USA | mobile decoy | tube-launched self-propelled decoy: mimics the boat's noise and echo and moves away | 10, —, — | 1 | from 1976 | ☆☆☆ / ☆☆☆ / ☆☆☆ / ☆☆☆ | what-if, modern mode only | dossier 05 §5.1; low |
| ADC Mk 2 | USA | decoy | fixed-depth acoustic decoy, ducted propeller | —, —, — | 0 | from 1980 | ☆☆☆ / ☆☆☆ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.8, dossier 05 §5.1; medium |
| Tigerfish Mk 24 Mod 1 | United Kingdom | Mk 48 | wire-guided, active or passive homing | 35, 17, 134 | 1 | from 1987 | ★★☆ / ★★☆ / ☆☆☆ / ☆☆☆ | — | dossier 01 §6.1, §2.3; medium |
| SET-65 | USSR | Type 53 | active or passive homing | 40, 16, 205 | 1 | from 1965 | ★★★ / ★★☆ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.9; medium |
| 53-65K | USSR | Type 53 | wake-homing, immune to decoys | 45, 19, 300 | 1 | from 1969 | ☆☆☆ / ★★★ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.9; medium |
| SAET-60M | USSR | Type 53 | passive homing | 40, 15, 300 | 1 | from 1969 | ★★☆ / ★★☆ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.9; low |
| USET-80 | USSR | Type 53 | active or passive homing | 45, 18, 250 | 1 | from 1980 | ★★★ / ★★☆ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.9; low |
| TEST-71M | USSR | Type 53 | wire-guided, active or passive homing | 40, 15, 205 | 1 | from 1977 | ★★★ / ★★☆ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.9; low |
| VA-111 Shkval | USSR | Type 53 | rocket-propelled supercavitating, unguided | 200, 11, 210 | 1 | from 1977 | ★★☆ / ★★☆ / ☆☆☆ / ☆☆☆ | AI only | dossier 14 §2.10; low |
| RPK-2 Vyuga (SS-N-15) | USSR | Sea Lance | tube-launched ASW rocket, depth charge | —, 45, — | 1 | from 1969 | ★★☆ / ☆☆☆ / ☆☆☆ / ☆☆☆ | AI only | dossier 14 §2.11; low |
| PMR-1 Kal'mar | USSR | mine | moored ASW rocket mine: fires an underwater rocket at a submarine passing above it | —, —, 200 | 1 | from 1970 | ★★☆ / ☆☆☆ / ☆☆☆ / ★★★ | — | dossier 14 §2.12 [RuPMR1] [AMPMR2]; medium |
| PMR-2 | USSR | mine | ASW rocket mine moored at 200-400 m: rocket at 80-100 m/s, attack in 7 s at most | —, —, 175 | 1 | from 1973 | ★★★ / ☆☆☆ / ☆☆☆ / ★★★ | — | dossier 14 §2.12 [AMPMR2] [WFPMR2]; medium |
| MDT | USSR | mine | acoustic-induction bottom mine, in water up to 50 m deep | —, —, 600 | 0.5 | from 1953 | ★☆☆ / ★★☆ / ☆☆☆ / ★★★ | — | dossier 14 §2.12 [WPMDT] [AMMDT]; medium |
| MG-74 Korund | USSR | mobile decoy | tube-launched self-propelled decoy: mimics the submarine's noise and echo down to 250 m | 10, —, — | 1 | from 1974 | ☆☆☆ / ☆☆☆ / ☆☆☆ / ☆☆☆ | — | dossier 05 §5.2 and §7 [KREM]; low |
| MG-84 Korund | USSR | decoy | decoy that jams or mimics the boat's signature | —, —, — | 0 | from 1974 | ☆☆☆ / ☆☆☆ / ☆☆☆ / ☆☆☆ | — | dossier 14 §2.13; low |
<!-- fine: armi_carico -->

### 2.2 The torpedo rooms

By class and variant (`LocaleSiluri`): tubes and caliber, racks, VLS tubes, decoy launchers and decoys, the maximum
number of weapons in the water, and what is in each position of the Weapons station.

<!-- generato: locali_siluri -->
| Boat | Tubes (caliber) | Racks | Vertical launch tubes | Decoy launchers, decoys | Max weapons in the water | Source |
|---|---|---|---|---|---|---|
| Los Angeles (Flight I) | 4 (533 mm) | 21 | — | 2, 6 | 4 | dossier 14 §1.2 |
| Los Angeles (Flight II) | 4 (533 mm) | 21 | 12 | 2, 6 | 4 | dossier 14 §1.2 |
| Los Angeles (688I) | 4 (533 mm) | 21 | 12 | 2, 6 | 4 | dossier 14 §1.2 |
| Alfa (Project 705) | 5 (533 mm) | 13 | — | 1, 4 | 6 | dossier 14 §1.3 and §4.2 |
<!-- fine: locali_siluri -->

### 2.3 The torpedo room

`SalaSiluri` starts from the mission's limits (`Missione::limiti_carico()`: depot, denied types, mission type, boat
variant, guests, what-if; `docs/09_schema_missioni.md` §5.3):
- **the spaces**: tubes plus racks minus the guests, shared by torpedoes, missiles, mines and mobile decoys. The VLS
  tubes are separate and only for VLS weapons; the launcher decoys are separate, up to the room's allowance;
- **the depot**: it accepts families or variants. Without a depot (the original missions) the original's `dotazione`
  (allowance) applies, which is at once the maximum and the default loadout;
- **the variants**: a variant draws from its family's depot if the weapon card allows it (`da_famiglia`), with the cap
  of the first two years of service (the ADCAP in 1989: at most 6). The TLAM-C, the USET-80, the TEST-71M and the mines
  are there only if the mission declares them;
- **the restrictions**: `disponibili()` gives for each of the navy's weapons how many are left and why not: “in service
  from …”, “retired in …”, “denied by the mission”, “what-if”, “AI only”, “nuclear”, “not in depot”;
- **the game mode**: what-ifs marked “modern” (the MOSS on the 688) are allowed only by the modern mode. The other
  what-ifs (the Sea Lance) are allowed by the player's option;
- **the loadouts**: `carico_standard(tipo)` adapted to the depot (a missing weapon leaves its space to the family's
  default, then to the main torpedo); `carico_predefinito()` as in the original (on the Flight I the tube 7 missile goes
  in the last torpedo tube, on the Flight II in the VLS tubes);
- **the tasks**: besides the loadouts of dossier 14 §5.1 there are four for the 688 (`caccia`, hunt; `saturazione`,
  saturation; `costiero`, coastal; `barriera`, barrier) and four for the Alfa (`caccia`, `agguato`, ambush, `barriera`,
  `costiero`). The mixes are **ESTIMATE**: the sources say what can be embarked, not how it is combined by task. Name,
  note and source are in `[compiti]` of `carico.toml` (`nucleo/compiti_carico.hpp`). The keys do not match a
  `tipo_missione` of the missions or of the editor: the standard loadout of an AI unit is chosen by mission type
  (chapter D1), so games do not change. This is why the Alfa has no `scorta` (escort): today an “escort” mission gives
  her the antisubmarine loadout;
- **the warnings**: empty tubes, free spaces and VLS tubes, missing decoys, minelaying without mines, what-if weapons;
- `scarto_dal_standard()` measures how far the loadout departs from the type's standard, for the debriefing and the
  career.

Deliberately excluded from the task loadouts are the Sea Lance (the player's what-if option is off), the MOSS (modern
mode only, and the 688's loadouts stay the same in both modes), Shkval and Vyuga (AI only), USET-80 and TEST-71M (not
confirmed on the Alfa).

The Alfa's MG-74, historical, goes into the racks before the torpedoes. The 688's MOSS, a what-if, stays in the depot:
in the modern mode the player loads it, in 1989 it is denied.

<!-- generato: carichi_standard -->
| Boat | Mission | In the tubes | In the racks | In the VLS tubes |
|---|---|---|---|---|
| Los Angeles (Flight I) | ASW (default) | 4 Mk 48 Mod 4 | 19 Mk 48 Mod 4, 2 UGM-84 Harpoon | — |
| Los Angeles (Flight I) | antiship | 3 Mk 48 Mod 4, 1 UGM-84 Harpoon | 13 Mk 48 Mod 4, 4 UGM-84 Harpoon, 4 UGM-109B Tomahawk TASM | — |
| Los Angeles (Flight I) | land attack | 2 Mk 48 Mod 4, 2 UGM-109C Tomahawk TLAM-C | 13 Mk 48 Mod 4, 6 UGM-109C Tomahawk TLAM-C, 2 UGM-84 Harpoon | — |
| Los Angeles (Flight I) | minelaying | 2 Mk 48 Mod 4, 2 Mk 67 SLMM | 9 Mk 48 Mod 4, 10 Mk 67 SLMM, 2 UGM-84 Harpoon | — |
| Los Angeles (Flight I) | escort | 4 Mk 48 Mod 4 | 17 Mk 48 Mod 4, 4 UGM-84 Harpoon | — |
| Los Angeles (Flight I) | hunt | 4 Mk 48 ADCAP | 2 Mk 48 ADCAP, 19 Mk 48 Mod 4 | — |
| Los Angeles (Flight I) | saturation | 2 Mk 48 Mod 4, 2 UGM-84 Harpoon | 9 Mk 48 Mod 4, 8 UGM-84 Harpoon, 4 UGM-109B Tomahawk TASM | — |
| Los Angeles (Flight I) | coastal | 3 Mk 48 Mod 4, 1 UGM-84 Harpoon | 11 Mk 48 Mod 4, 4 UGM-84 Harpoon, 6 Mk 67 SLMM | — |
| Los Angeles (Flight I) | barrier | 2 Mk 48 Mod 4, 2 Mk 60 CAPTOR | 9 Mk 48 Mod 4, 10 Mk 60 CAPTOR, 2 UGM-84 Harpoon | — |
| Los Angeles (Flight II) | ASW (default) | 4 Mk 48 Mod 4 | 19 Mk 48 Mod 4, 2 UGM-84 Harpoon | 4 UGM-109B Tomahawk TASM |
| Los Angeles (Flight II) | antiship | 3 Mk 48 Mod 4, 1 UGM-84 Harpoon | 17 Mk 48 Mod 4, 4 UGM-84 Harpoon | 8 UGM-109B Tomahawk TASM |
| Los Angeles (Flight II) | land attack | 4 Mk 48 Mod 4 | 19 Mk 48 Mod 4, 2 UGM-84 Harpoon | 12 UGM-109C Tomahawk TLAM-C |
| Los Angeles (Flight II) | minelaying | 2 Mk 48 Mod 4, 2 Mk 67 SLMM | 9 Mk 48 Mod 4, 10 Mk 67 SLMM, 2 UGM-84 Harpoon | 4 UGM-109B Tomahawk TASM |
| Los Angeles (Flight II) | escort | 4 Mk 48 Mod 4 | 17 Mk 48 Mod 4, 4 UGM-84 Harpoon | 4 UGM-109B Tomahawk TASM |
| Los Angeles (Flight II) | hunt | 4 Mk 48 ADCAP | 2 Mk 48 ADCAP, 19 Mk 48 Mod 4 | 4 UGM-109B Tomahawk TASM |
| Los Angeles (Flight II) | saturation | 2 Mk 48 Mod 4, 2 UGM-84 Harpoon | 13 Mk 48 Mod 4, 8 UGM-84 Harpoon | 12 UGM-109B Tomahawk TASM |
| Los Angeles (Flight II) | coastal | 3 Mk 48 Mod 4, 1 UGM-84 Harpoon | 11 Mk 48 Mod 4, 4 UGM-84 Harpoon, 6 Mk 67 SLMM | 6 UGM-109B Tomahawk TASM, 6 UGM-109C Tomahawk TLAM-C |
| Los Angeles (Flight II) | barrier | 2 Mk 48 Mod 4, 2 Mk 60 CAPTOR | 9 Mk 48 Mod 4, 10 Mk 60 CAPTOR, 2 UGM-84 Harpoon | 4 UGM-109B Tomahawk TASM |
| Los Angeles (688I) | ASW (default) | 4 Mk 48 Mod 4 | 19 Mk 48 Mod 4, 2 UGM-84 Harpoon | 4 UGM-109B Tomahawk TASM |
| Los Angeles (688I) | antiship | 3 Mk 48 Mod 4, 1 UGM-84 Harpoon | 17 Mk 48 Mod 4, 4 UGM-84 Harpoon | 8 UGM-109B Tomahawk TASM |
| Los Angeles (688I) | land attack | 4 Mk 48 Mod 4 | 19 Mk 48 Mod 4, 2 UGM-84 Harpoon | 12 UGM-109C Tomahawk TLAM-C |
| Los Angeles (688I) | minelaying | 2 Mk 48 Mod 4, 2 Mk 67 SLMM | 9 Mk 48 Mod 4, 10 Mk 67 SLMM, 2 UGM-84 Harpoon | 4 UGM-109B Tomahawk TASM |
| Los Angeles (688I) | escort | 4 Mk 48 Mod 4 | 17 Mk 48 Mod 4, 4 UGM-84 Harpoon | 4 UGM-109B Tomahawk TASM |
| Los Angeles (688I) | hunt | 4 Mk 48 ADCAP | 2 Mk 48 ADCAP, 19 Mk 48 Mod 4 | 4 UGM-109B Tomahawk TASM |
| Los Angeles (688I) | saturation | 2 Mk 48 Mod 4, 2 UGM-84 Harpoon | 13 Mk 48 Mod 4, 8 UGM-84 Harpoon | 12 UGM-109B Tomahawk TASM |
| Los Angeles (688I) | coastal | 3 Mk 48 Mod 4, 1 UGM-84 Harpoon | 11 Mk 48 Mod 4, 4 UGM-84 Harpoon, 6 Mk 67 SLMM | 6 UGM-109B Tomahawk TASM, 6 UGM-109C Tomahawk TLAM-C |
| Los Angeles (688I) | barrier | 2 Mk 48 Mod 4, 2 Mk 60 CAPTOR | 9 Mk 48 Mod 4, 10 Mk 60 CAPTOR, 2 UGM-84 Harpoon | 4 UGM-109B Tomahawk TASM |
| Alfa (Project 705) | ASW (default) | 3 SET-65, 2 53-65K | 6 SET-65, 5 53-65K, 2 MG-74 Korund | — |
| Alfa (Project 705) | antiship | 2 SET-65, 3 53-65K | 6 SET-65, 7 53-65K | — |
| Alfa (Project 705) | minelaying | 3 SET-65, 2 53-65K | 2 SET-65, 6 PMR-2, 10 MDT | — |
| Alfa (Project 705) | hunt | 5 SET-65 | 11 SET-65, 2 MG-74 Korund | — |
| Alfa (Project 705) | ambush | 3 SAET-60M, 2 53-65K | 8 SAET-60M, 3 53-65K, 2 MG-74 Korund | — |
| Alfa (Project 705) | barrier | 3 SET-65, 2 53-65K | 3 SET-65, 10 PMR-2 | — |
| Alfa (Project 705) | coastal | 3 SET-65, 2 53-65K | 2 SET-65, 1 53-65K, 20 MDT | — |
<!-- fine: carichi_standard -->

### 2.4 Reloading

Each weapon tube goes through these states (`StatoTubo`):

```
empty → reloading → loaded → arming (20 s) → armed
```

- **reloading**: the weapon moves from the racks to the tube. At most two reloads at once; a third one is queued;
- **loaded**: the weapon is in the tube, dry. On patrol the tubes start loaded, taken from the stocks;
- **arming**: the original's 20 s to flood, equalize and open the muzzle door;
- after a launch the reload starts by itself and, once finished, the tube arms by itself.

The click on the tube is the usual `carica_tubo` order: on an empty tube it reloads (or queues), on a reloading tube it
cancels (the weapon goes back to the racks), on a loaded tube it arms, on an armed or arming tube it disarms (the weapon
stays in the tube). `scegli_arma_tubo` changes a tube's weapon: an empty tube takes it at the next reload, a loaded tube
swaps it with a full reload, a reloading tube starts over with the new weapon, an armed tube must be disarmed first.

**Times** (`parametri_ricarica(classe)`):

| Class | Seconds per tube | Why |
|---|---|---|
| Alfa | 75 | automatic loader |
| Trafalgar, Victor III | 240 | |
| Los Angeles and classes without data | 300 | |
| Sturgeon | 420 | before the 1976 hydraulic skid |

**Noise**: outside quiet ship, one bang every 60 s of work, a 2 s acoustic event that the acoustics see as +10 dB on the
boat's source: five bangs for a 688 tube.

**Quiet ship** (order `silenzio_a_bordo`): reloading takes twice as long (`fattore_silenzio` 2) and makes no bangs. The
noise comes from the skid's speed and from the bangs of the chain and the breech, which slow movement avoids. Stopping it
altogether would make a long silent approach after a salvo impossible.

**VLS tubes and special cases:**
- position 7 on the Flight II is the VLS tubes: after a launch the next cell is loaded at once;
- a missile in a torpedo tube has the rules of the original's tube 7; the TLAM-C wants periscope depth;
- mines are launched from the tube like the other weapons, but do not count among the weapons in the water: laying and
  the minefield are in chapter D4;
- the mobile decoy is reloaded, armed (message 15, “Noisemaker ready to launch”) and launched like a torpedo, and counts among the weapons in the
  water;
- the launcher decoys have their own launchers and stay as in the Classic.

### 2.5 In the mission

`StazioniMissione::imposta_carico(m, carico, catalogo)` is called by the app after the torpedo room, before the first
step:
- the positions start with the chosen weapons, “loaded”, and reloading is switched on;
- the stocks are kept per variant; the family remains the one of the original's rules;
- `Missione::imposta_tubi` gives the launch handler the family of each tube; at every launch `Missione::variante_tubo`
  passes on the variant that left the tube, so an ADCAP or a SET-65 runs with its own model;
- the launched TLAM-C is only the `lancio_giocatore` event in the log, with no target at sea;
- without the torpedo room the previous behavior remains: the tubes loaded from the allowance.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Weapons: performance, years of service | dossier 14 §2 (per weapon, in the table) | per weapon |
| Rooms, tubes, racks, VLS tubes | dossier 14 §1.2 | high (688), medium (Alfa) |
| Standard loadouts | dossier 14 §5 | medium |
| Task loadouts | no open source on the mixes | **ESTIMATE** |
| SAET-60M on the Alfa | dossier 14 §1.3 | low |
| Cap of the first two years (ADCAP 6 in 1989) | dossier 14 §5.1 | **ESTIMATE** |
| Reload times per class | dossier 14 §1.5 and §5.4 | **ESTIMATE** |
| Reload noise, quiet ship | dossier 14 §5.4 | **ESTIMATE** |
| Effectiveness in stars | dossier 14 §2, dossier 15 §7.5 | **GAME ESTIMATE** |
| MG-74 and MOSS mobile decoys | dossier 05 §5 | medium |

## 4. Classic and Enhanced

In the Classic the boat sails with the mission's `dotazione` and `tubi`. Reloading is the original's
(`docs/originale/sensori_e_navigazione.md` §10.1): the second click on an empty tube takes one round of that weapon type
from the stocks and the tube is armed after 20 s, in all scenes; after a launch the tube reloads by itself in the same
way. There is no torpedo room, no variants, no racks, no reload times, no noise and no quiet ship. The 110-game survey
stays identical.

In the Enhanced realistic reloading switches on by itself when the mission moves to the Enhanced torpedoes, and the
torpedo room is there with the simulation rule.

## 5. How it shows in the game

- **Torpedo room** (Volume 1, ch. 6): the weapon cards with the stars, the spaces, the restrictions with their reason,
  the standard loadouts with the list by task, the warnings.
- **Weapons station**: the state of each tube, the seconds remaining, the queue, the reloads in progress, quiet ship.
- **Messages**: 348 reload started (manual only), 349 queued, 350 canceled; 351 and 352 start and end of quiet ship;
  353-359 tube n reloaded; 360 disarmed; 361 weapon change with reload, 362 weapon selected for the tube, 363 must be
  disarmed first, 365 weapon not in the racks.
- **Debriefing and career**: the departure from the standard loadout (chapter F2).

## 6. Calibration and tests

Tests:
- `test/prove_carico.cpp` (`carico:`): the catalog, the spaces, the depot, the variants and the cap of the first years,
  the restrictions, the standard and default loadouts, the warnings, the mobile decoys, the effectiveness;
- `test/prove_carico.cpp` (`carichi per compito:`): each one fits in its room, with the game's weapons, and with this
  depot goes aboard whole; the start and the AI do not change, and the new keys are not mission types; the depot and
  the year rule;
- `test/prove_schermata_siluri.cpp` (`sala siluri:`): the list opens with C and with the click, and the recommended one
  is not applied by itself; from the list it is applied with the keys and with the click, and then edited by hand; the
  list says what really goes aboard, and the departure that weighs in the career; the drawing of the list highlights the
  recommended one and does not touch the loadout;
- `test/prove_ricarica.cpp` (`ricarica:`): the states, the times per class, the two reloads and the queue, quiet ship,
  the bangs, the Flight II VLS tubes, the weapon change.

## 7. Known limits and planned work

- Quiet ship for now affects only reloads; later it may also affect self-noise.
- Reload times do not depend on the crew or on damage to the room.
- The Enhanced AI has its own loadouts, the variants and wire guidance since phase 4 of the AI interactions
  (`missioni/src/missione_armi_ia.cpp`, chapter E6 §2.13). An AI tube reloads in a fixed 300 s (`RICARICA_S`,
  ESTIMATE), without the player's per-weapon times.

## 8. References

- Code: `nucleo/carico.hpp`, `nucleo/src/carico.cpp`, `nucleo/armi_giocatore.hpp`, `nucleo/src/armi_giocatore.cpp`,
  `missioni/stazioni_missione.hpp`, `app/schermata_siluri.cpp`.
- Data: `data/motore/carico.toml` (from `tools/pipeline/carico.py`).
- Research: dossier 14 §1, §2, §5; dossier 05 §5; dossier 15 §7.5.
- Design: `docs/09_schema_missioni.md` §5.3.
