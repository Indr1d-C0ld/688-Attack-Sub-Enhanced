# F4. Statistics

*Author: disassembler. Review of 27/10/2026. Status: reviewed (editor: kit).*

## 1. What it is for

It tells how the game was played, in numbers: how much time at periscope depth, how much cavitation, when and how the
enemy found us, how many correct classifications, where on the chart the time was spent. For one mission, and summed
over all the missions of a commander or of the player, with the records. Everything is recomputed from the replay
trace (chapter F5), so even an old mission has its report.

## 2. The model

The code is in `nucleo/statistiche.hpp`; the screens in `app/statistiche.hpp`.

### 2.1 The report of a mission

`report_missione(traccia, catalogo)` reads the sampled truth and the log events from the trace. Between two samples
more than 30 s apart nothing is integrated.

| Group | What |
|---|---|
| times | on the surface (shallower than 2 m), at periscope depth (2-7.1 m), above cavitation speed; duration and distance covered |
| depth and speed | mean and maximum |
| exposures | seconds with the periscope, with the antenna, with the array out; radio transmissions; pings; the sonar sweeps for mines and ice, per sensor (BQS-15, BQS-8, MG-70, MG-24; metadata `conti.spazzate_sonar.<sensore>`). In the report the line “PINGS SENT” becomes “PINGS / SONAR SWEEPS” when there are any; in the cumulative statistics, “BQS-8 SWEEPS” and the others per sensor |
| weapons | launches and hits per weapon class; for each unit hit, the class, the hits, whether it was sunk |
| enemy detection | the first time the enemy found us (sighted, a direction-finding fix after a transmission, a ping received): when, who, at what range; and how many times in all |
| our contacts | how many, how many classified, right and wrong, the mean time from detection to classification. Those of the crew's sonar operator (message 411) counted separately |
| radiated level | the boat's broadband (chapter C4) every minute, from the class signature at the sampled speed and depth; the energy mean and the maximum |
| heatmap | the seconds spent in each 1 km cell |
| periscope (29/10/2026) | right and wrong visual identifications (`visive_giuste`, `visive_errate`); rangefinder readings and the mean error in percent; AOB observations and the mean error in degrees (events `misura_telemetro`, `osservazione_aob`) |
| missiles | launched, on target, neutrals in the box (the `lancio_giocatore` events with the box level) |
| bottom and navigation | fathometer pings; successful fixes, the mean and maximum error of the estimated position (events `ping_ecoscandaglio`, `punto_nave`) |
| intercept receiver | torpedo alarms, and the torpedoes evaded within 10 minutes of an alarm |
| mines | detected, fields crossed with the mine-hunting sonar |
| radio | authentication groups verified, inauthentic ones recognized |
| collisions | collisions, near collisions, gunfire hits taken |
| ice (31/10/2026) | seconds under the ice pack, ice strikes, surfacings in the pack, keel-clearance warnings |
| night | correct identifications from the lights alone and from the silhouette, right and wrong on darkened ships, seconds with own lights on |
| trailing | the longest stretch trailing a submarine, the minimum range from a foreign submarine, the times a submarine classified us |
| mines (31/10/2026) | moored and bottom, per sensor (BQS-15, MG-70, MG-24), steered around |
| airborne ASW | helicopter and aircraft overflights, air-dropped torpedoes evaded |
| rescue | the men saved (the mission's `m688.salvati`) |

Gunfire hits taken are counted per shot since 05/11/2026: a burst counts as one (chapter E4). The totals saved before,
of the player and of each commander, stay as they were and count every round; new games add up with the new rule. An
old trace, reread, still counts every event.

The items of 31/10/2026 that are not log events (the time under the ice pack, the lights, the trailing, the rescue)
arrive in the trace as `conti.<nome>` metadata, written at the end of the mission by the mission's counters
(`Missione::ContiGiocatore`, by the runtime). An older trace does not have them, and those items stay at zero.

Right and wrong classifications follow the outcome rules (chapter F1): the class given by the player counts, or the
category.

### 2.2 The cumulative statistics

`StatisticheCumulate`, in `statistiche.toml` next to the achievements:
- **per commander**: the missions that count for the career (`Carriera::conta`, chapter F2);
- **global**: all the missions not resumed;
- a mission resumed from an instant (chapter F5) counts for nobody;
- a sandbox game (the “slide”, chapter F8) counts for nobody: it is outside the career, and the slide does not record
  the cumulative statistics. It has its own technical statistics per side and per unit (`nucleo/statistiche_sandbox`,
  chapter F8), with the aggregation of the series.

`accumula(cumulate, report)` adds up times, distances, exposures, weapons by class, sunk by class, the enemy
detections by mode (how many and at what mean range), the classifications, and the new items of the table in §2.1:
the mean errors of the rangefinder, of the AOB and of navigation weighted by the number of measurements; for trailing,
the record (the longest stretch trailing, the minimum range from a submarine), not the sum. It keeps the **records**:
maximum depth and speed, the longest mission, the farthest and the closest first enemy detection. The heatmap is kept
per theater, in 2 km cells. `registra_statistiche` reads, adds and saves the file.

## 3. Sources and confidence

The statistics count what happened: they have no parameters to calibrate. The depth thresholds (surface shallower
than 2 m, periscope depth down to 7.1 m) are the game's: depth is on the mission's scale, where periscope and antenna
break the surface down to 6.096 m (20 feet), plus the one meter of tolerance of the other tests; the radiated level is
that of the signature (chapter C4, with its confidence levels).

## 4. Classic and Enhanced

Only where there is a replay trace, that is, with the simulation rule. The Classic has no statistics.

## 5. How it shows in the game

Volume 1, §10.6:
- **of the mission** (S in the debriefing): on the left, depth over time with the surface and periscope-depth bands and
  the thermoclines, the radiated level with the marks of the pings and of the transmissions, the weapons; on the
  right, the heatmap on the theater chart, the first enemy detection and the times;
- **cumulative** (from the Captains' Roster): totals, averages per mission, detections, records, weapons; on the
  right, the heatmap of one theater at a time (Tab, or a click on the chart).

The screens have no percentages: the game font has no percent sign.

## 6. Calibration and tests

Tests:
- `test/prove_statistiche.cpp`: “the report of a mission from the trace”, “the cumulative statistics, the commander
  and the globals, the resumes, the file”, “a real mission, from the trace recorded while playing”, “a burst counts as
  one gunfire hit; a trace from before 05/11/2026, without the shots, counts every event”;
- `test/prove_statistiche_schermo.cpp`: the two screens.

## 7. Known limits and planned work

- The statistics see only what the trace samples: one frame every 5 s (2 s for aircraft and weapons in the water) and
  one at every event. A shorter maneuver leaves no mark in the times.
- The cumulative statistics are not recomputed if the rules change: they add up the reports from when each mission
  ended.

## 8. References

- Code: `nucleo/statistiche.hpp`, `nucleo/src/statistiche.cpp`, `app/statistiche.hpp`, `app/statistiche.cpp`.
- Data: the replay trace (`.m688tr`, chapter F5); `statistiche.toml` next to the service records.
- Design: shared note `statistiche-proposta.md` (approved on 26/10/2026).
