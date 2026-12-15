# T8. Defense and evasion

*Author: runtime; editing: kit. Review of 04/11/2026. Status: edited draft. The numbers are measured with the game's torpedo
(`tools/re/prove/suite_acustica/sonda_tattiche/runtime_t8.cpp`, output in `runtime_t8.txt`, 300 seeds per case;
`kit_t8_misto.cpp` for AI fire, 30 seeds): the Faroe Islands in February, boat at 150 m and 5 knots. **The probe's boat
is a simple one (§3), and the numbers are for comparing maneuvers, not for predicting how yours will end.** The in-game
series against the Krivak (§3, “The in-game test”) doesn't confirm everything: the differences are written down there and
in rules 3, 4 and 8, and the tables are still the probe's.*

The 1989 manual splits defense into three zones: at long range you run, at medium range you turn 90°, at short range
150°. Against AI fire the idea still holds, but in the Enhanced the zones aren't a drawing: they come from the torpedo's
endurance, its speed, where the seeker enables and how wide its cone is. Above all, what counts is the range at which you
hear it.

## 1. Rules of thumb

1. **Listen before you have to.** The intercept receiver (Ctrl+W) hears seekers that ping: “torpedo in the water,” then
   “torpedo acquiring” (Volume 1, §3). A passive seeker doesn't ping: only the sonar and the headphones hear it, and later.
2. **Zone A, 8 km or more: run.** Stern to the torpedo and flank speed. A SET-65 or a USET-80 launched from 8 km ends its
   run before it catches the 688. Nothing else is needed.
3. **Zone B, around 4 km: 90°.** From 4 km, running no longer saves you. Against AI fire, with the mixed seeker enabled at
   60% of the range, a course 90° off the torpedo's holds both the SET-65 and the USET-80 to zero, from all three bearings.
   The Alfa manages it against the Mk 48 from 8 km; from 4 km it gets hit only from ahead. From 8 km, on the other hand,
   it isn't needed: against a passive USET-80 seeker that enables late, 90° gets you hit where running didn't.
   **Probe data only:** in real play, at 150 m, the ship never fired between 1.25 and 4.45 km (§3). And the zero holds
   only if you turn at launch. Turning at the warning, which sounds late, between 4.45 and 7.23 km the 90° turn took 2 hits
   in 9 and running 1 in 9.
4. **Zone C, 2 km: decoy and 150°, if that can still be enough.** At 150° you meet it side-on, and it runs past you before
   the seeker enables. On its own it works if the seeker enables late: at 70% of the range it beats 90° against the SET-65
   and the Mk 48, at the AI's 60% it doesn't (the USET-80 from 4 km always hits). You don't know the RTE, which is why 90°
   is the better bet at 4 km. At 2 km you need both: against the SET-65 the stationary decoy plus 150° averages 8 hits per
   100, 67 without the decoy; against the USET-80, 41, but from astern it always hits. The Mk 48 doesn't forgive. At 1 km
   it nearly always hits: a passive seeker is seduced by the decoy 9 times in 10, but then circles it and reacquires you,
   and a mixed one only once in three.
   **Probe data only:** in real play, at 150 m, the ship never fired in this band (§3). From farther out, between 4.45 and
   7.23 km, reacting to the warning, 150° took 4 hits in 9 and 150° with the decoy 3 in 9. Under 1 km, at 150 m, real play
   produced no hits in 7, not even with no maneuver, and it isn't explained: don't count on it.
5. **Don't stop behind the decoy.** “Decoy and creep away” is the worst maneuver in the table, almost as bad as doing
   nothing: at 4 knots you stay close to the point where the torpedo circles, and it finds you again. That holds at 8 km
   too. The decoy buys time only if you spend that time at flank speed.
6. **The mobile decoy is for active-only seekers.** An MG-74 (on the Alfa; the MOSS on the 688 only in modern mode) cuts an
   active seeker's hits from 100 to about 20 per 100 if you run and leave it on your course, unless you're too close: under
   2 km against the USET-80, under 4 against the Mk 48.
   Against a passive seeker, with its signature weaker than the stationary decoy's, it changes nothing. Against the AI's
   mixed seeker, almost nothing: while searching the seeker listens, and at flank speed you sound louder than the mobile
   decoy at 10 knots.
7. **The layer alone won't save you.** Going below it halves the seeker's range when torpedo and boat are on opposite
   sides, but in the test it rarely changes the outcome: the active SET-65 from 4 km and, against the mixed seeker, one
   bearing in three for the SET-65 out to 2 km and for the USET-80 at 4 km.
   It helps if you're already running, not instead of running.
8. **If you're already shallow and the torpedo comes from far off, stay above the ceiling.** By default the seeker ignores
   anything above 15 m. From 30 m, going up to 10 m and running avoided every hit in every probe case, even against the
   mixed seeker. **In real play it doesn't hold under 3.2 km:** 3 hits in 11 reacting at launch, 7 in 11 at the warning.
   From 5.96 km out, no hits in 10, in both cases. What happens if you stay at 30 m isn't measured. The price is that you're
   one step from the surface: radar, eyes and guns (T9). The AI doesn't lower the ceiling against a submarine; a player
   does. This applies to a torpedo running at 30 m: if it was fired when you were already above 15 m, it runs at 15, and
   the fuze can go off anyway, because the radius is measured from the hull (D1 §2.7). The test doesn't look at this.
9. **In shallow water, sit on the bottom.** Below 2 m/s and within 10 m of the bottom, active range drops to a third, and
   7 times in 10 the seeker rejects you as bottom. The AI does it in water between 50 and 150 m deep. A passive seeker,
   though, doesn't, and the noise you made before doesn't go away: settle before you're heard, and with the engines
   stopped. On mud the hull sticks: in 10 minutes the suction is full, and getting under way from a stop you stay held for
   up to 3 minutes (B2).
10. **You won't win the turning fight.** The 688 turns on a 276 m radius. Torpedoes at high speed stay under 205 m: SET-65
    197, USET-80 189, Mk 48 203. Only the Alfa, at 122 m, turns inside them. You win with the cone and the 4 s check, not
    with the centrifuge: get outside the ±40-50° and the torpedo goes back to searching after 6 s.
11. **Near its launcher the torpedo shuts down, if it has anti-circular-run protection.** Pointed within ±45° of its
    launcher at less than 3 km, it shuts itself down. That applies to yours too: if after enabling it comes back toward
    you, it shuts down (T6). Air-dropped torpedoes don't have it.
12. **After your launch, you are already the target.** Every submarine of the other side within 20 km hears the launch one
    time in two, takes your bearing and, with weapons free, fires right down it. Shoot and turn (T6).
13. **The Crazy Ivan from behind.** A Soviet boat under way, every 30-120 minutes and 5-15 minutes after a turn of more
    than 30°, comes around 120-180°, slows to 4 knots and listens for 2-5 minutes. Trailing him at his own depth is the
    road to a collision: stay at least 60 m above or below him, because he sometimes changes depth by 20-40 m. When the
    bearing starts to move fast, slow to 3 knots and don't turn: in the baffles you were hidden, outside them only how quiet
    you are counts. After each real turn of his, the next one comes in 5 to 15 minutes.

## 2. The why

- The seeker, the cone, the range, the 4 s check and the 6 s before it resumes: D1 §2.5-2.6. Anti-circular run: D1 §2.8.
- The stationary decoy, the mobile decoy and jamming of the active seeker: D2 §2.2-2.4.
- The launch transient and return fire: E6 §2.12. The Crazy Ivan: E3 §2.7 and E6 §2.15.
- Speed, turning and tactical diameter (5 lengths for the 688, 3 for the Alfa): B1. Emergency surfacing: B2 and B3.
- **Endurance makes zone A.** A USET-80 runs 18 km at 45 knots, that is 778 s: in that time the 688, accelerating from 5
  to 32 knots, covers about 12 km. The torpedo hits only if it starts at less than 6 km. With an Alfa running from the
  Mk 48, the limit rises to about 10 km (T7).
- **The seeker makes zones B and C.** At 150° you have time to end up beside or behind it before it enables: outside the
  cone. If it enables earlier, you end up inside it head-on, while at 90° you're on your way out of it. The AI enables it
  at 60% of the range, or after 2,000 m if it has a bearing only (D1 §2.3); the slide's AI captain at 70%. A wire-guided
  torpedo finds you better. At 1 km there's no time for anything.
- **Why the stationary decoy isn't enough.** After the seduction the torpedo loses it from the cone and circles: if
  you're still in range, you are the nearest source left. Against an active seeker the stationary decoy is rejected 7
  times in 10.
- **The AI does the same** (E6 §2.12): stern to the torpedo, flank speed, below its floor if it can, up to 4 stationary
  and 2 mobile decoys on Soviet nuclear boats, and onto the bottom in shallow water. Since November 4, 2026, the slide's
  AI captain also tries an emergency surface: after flooding, after 5 minutes of fire or smoke, or if it's heavy on the
  bottom (E6 §2.17).
- **In the Classic** the torpedo has no seeker and no settings: it chases the launcher's contact, and the run is a script
  timer. The decoy shifts the target of the units hunting you (D1 §4 and D2 §4). The 1989 zones are the manual's: this
  test doesn't measure them in the Classic.

## 3. The numbers

**How the test works.** The torpedo starts aimed at the boat from the column's range, the boat hears it at once and
starts the maneuver: the range is both the launch range and the range at which you hear it. Exact launch course, no lead;
seeker enabled at 70% of the range, no earlier than 500 m (60% in the last series); search depth set to the boat's; no
wire. The boat accelerates at 0.257 knots per second (0.33 for the Alfa, ESTIMATE), turns on its tactical-diameter
radius, and changes depth at 2 m/s (ESTIMATE). The noise is the signature at each moment's speed and depth. Three
bearings: 000, 090 and 180. The model is almost deterministic: decoys aside, a case nearly always falls entirely one way,
so the useful figure is “0” or “100,” not the decimals.

The first three tables test a passive-only and an active-only seeker, enabled at 70%: the AI doesn't fire that way, a
player does. Each cell: **hits per 100, passive / active seeker**, the worst of the three bearings.

**688 vs. SET-65** (40 knots, 16 km, passive seeker 1,500 m, active 800 m):

| Maneuver | 1 km | 2 km | 4 km | 8 km | 12 km |
|---|---|---|---|---|---|
| No maneuver, 5 kn | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 |
| A: stern to the torpedo, flank | 100 / 100 | 100 / 100 | 100 / 100 | 0 / 0 | 0 / 0 |
| B: 90° off its course | 100 / 100 | 100 / 100 | 100 / 0 | 0 / 0 | 0 / 0 |
| C: 150° off its course | 100 / 100 | 100 / 0 | 0 / 0 | 0 / 0 | 0 / 0 |
| A with stationary decoy | 100 / 100 | 100 / 100 | 100 / 100 | 0 / 0 | 0 / 0 |
| C with stationary decoy | 100 / 100 | 100 / 0 | 91 / 0 | 0 / 0 | 0 / 0 |
| Decoy and creep away at 4 kn | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 | 0 / 0 |
| A, decoy, below the layer | 100 / 100 | 100 / 100 | 100 / 0 | 0 / 0 | 0 / 0 |
| A with mobile decoy | 100 / 23 | 100 / 26 | 100 / 19 | 0 / 0 | 0 / 0 |
| C with mobile decoy | 100 / 100 | 92 / 74 | 88 / 0 | 0 / 0 | 0 / 0 |
| A, from 30 m up to 10 m | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 |

**688 vs. USET-80** (45 knots, 18 km, passive seeker 2,500 m, active 1,200 m):

| Maneuver | 1 km | 2 km | 4 km | 8 km | 12 km |
|---|---|---|---|---|---|
| No maneuver, 5 kn | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 |
| A: stern to the torpedo, flank | 100 / 100 | 100 / 100 | 100 / 100 | 0 / 0 | 0 / 0 |
| B: 90° off its course | 100 / 100 | 100 / 100 | 100 / 0 | 100 / 0 | 0 / 0 |
| C: 150° off its course | 100 / 100 | 100 / 100 | 100 / 100 | 0 / 0 | 0 / 0 |
| A with stationary decoy | 100 / 100 | 100 / 100 | 100 / 73 | 0 / 0 | 0 / 0 |
| C with stationary decoy | 100 / 100 | 100 / 100 | 92 / 100 | 0 / 0 | 0 / 0 |
| Decoy and creep away at 4 kn | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 |
| A, decoy, below the layer | 100 / 70 | 100 / 100 | 100 / 71 | 0 / 0 | 0 / 0 |
| A with mobile decoy | 100 / 100 | 100 / 23 | 100 / 22 | 0 / 0 | 0 / 0 |
| C with mobile decoy | 100 / 100 | 100 / 100 | 92 / 100 | 0 / 0 | 0 / 0 |
| A, from 30 m up to 10 m | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 |

**Alfa vs. Mk 48** (55 knots, 38 km, passive seeker 4,000 m, active 1,500 m; the Alfa at 41 knots):

| Maneuver | 1 km | 2 km | 4 km | 8 km | 12 km |
|---|---|---|---|---|---|
| No maneuver, 5 kn | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 |
| A: stern to the torpedo, flank | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 100 | 0 / 0 |
| B: 90° off its course | 100 / 100 | 100 / 100 | 100 / 100 | 100 / 0 | 100 / 0 |
| C: 150° off its course | 100 / 100 | 100 / 100 | 0 / 0 | 0 / 0 | 0 / 0 |
| A with stationary decoy | 100 / 100 | 100 / 100 | 100 / 68 | 100 / 100 | 0 / 0 |
| C with stationary decoy | 100 / 100 | 100 / 100 | 92 / 0 | 0 / 0 | 0 / 0 |
| Decoy and creep away at 4 kn | 100 / 100 | 85 / 100 | 100 / 100 | 100 / 100 | 100 / 100 |
| A, decoy, below the layer | 100 / 93 | 100 / 100 | 100 / 74 | 100 / 100 | 0 / 0 |
| A with mobile decoy | 100 / 100 | 100 / 100 | 100 / 20 | 100 / 23 | 0 / 0 |
| C with mobile decoy | 100 / 100 | 100 / 100 | 93 / 0 | 90 / 0 | 91 / 0 |
| A, from 30 m up to 10 m | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 |

**AI fire** (mixed seeker, RTE at 60%; `kit_t8_misto.cpp`, 30 seeds, output in `kit_t8_misto.txt`). This is the seeker
the AI actually sets (D1 §2.3): it searches passive, verifies and homes active. Each cell: hits per 100 on the worst of the
three bearings, and in parentheses the average of the three when it differs.

*688 vs. SET-65:*

| Maneuver | 1 km | 2 km | 4 km | 8 km | 12 km |
|---|---|---|---|---|---|
| No maneuver, 5 kn | 100 | 100 | 100 | 100 | 100 (67) |
| A: stern to the torpedo, flank | 100 | 100 | 100 (67) | 0 | 0 |
| B: 90° off its course | 100 | 100 | 0 | 0 | 0 |
| C: 150° off its course | 100 | 100 (67) | 0 | 0 | 0 |
| A with stationary decoy | 100 (71) | 100 (74) | 100 (67) | 0 | 0 |
| B with stationary decoy | 100 (76) | 100 (33) | 0 | 0 | 0 |
| C with stationary decoy | 100 (48) | 23 (8) | 0 | 0 | 0 |
| Decoy and creep away at 4 kn | 100 | 100 (94) | 100 | 100 | 0 |
| A, below the layer | 100 (67) | 100 (67) | 100 (67) | 0 | 0 |
| A, decoy, below the layer | 100 (77) | 83 (56) | 100 (67) | 0 | 0 |
| A with mobile decoy | 100 | 100 | 100 (67) | 0 | 0 |
| C with mobile decoy | 100 | 100 (68) | 0 | 0 | 0 |
| A, from 30 m up to 10 m | 0 | 0 | 0 | 0 | 0 |

*688 vs. USET-80:*

| Maneuver | 1 km | 2 km | 4 km | 8 km | 12 km |
|---|---|---|---|---|---|
| No maneuver, 5 kn | 100 | 100 | 100 | 100 | 100 (67) |
| A: stern to the torpedo, flank | 100 | 100 | 100 | 0 | 0 |
| B: 90° off its course | 100 | 100 | 0 | 0 | 0 |
| C: 150° off its course | 100 | 100 | 100 | 0 | 0 |
| A with stationary decoy | 100 (99) | 100 (77) | 100 | 0 | 0 |
| B with stationary decoy | 100 | 100 (41) | 0 | 0 | 0 |
| C with stationary decoy | 100 | 100 (41) | 100 | 0 | 0 |
| Decoy and creep away at 4 kn | 100 | 100 (92) | 100 (72) | 100 | 100 |
| A, below the layer | 100 | 100 | 100 (67) | 0 | 0 |
| A, decoy, below the layer | 100 (77) | 100 (68) | 100 (67) | 0 | 0 |
| A with mobile decoy | 100 | 100 | 100 (80) | 0 | 0 |
| C with mobile decoy | 100 | 100 | 100 | 0 | 0 |
| A, from 30 m up to 10 m | 0 | 0 | 0 | 0 | 0 |

*Alfa vs. Mk 48:*

| Maneuver | 1 km | 2 km | 4 km | 8 km | 12 km |
|---|---|---|---|---|---|
| No maneuver, 5 kn | 100 | 100 | 100 | 100 | 100 |
| A: stern to the torpedo, flank | 100 | 100 | 100 | 100 | 0 |
| B: 90° off its course | 100 | 100 | 100 (33) | 0 | 0 |
| C: 150° off its course | 100 | 100 | 100 | 100 (33) | 0 |
| A with stationary decoy | 100 | 100 | 100 (88) | 100 | 0 |
| B with stationary decoy | 100 | 100 | 100 (33) | 0 | 0 |
| C with stationary decoy | 100 | 100 | 100 | 100 (33) | 0 |
| Decoy and creep away at 4 kn | 100 (98) | 80 (75) | 100 | 100 | 100 |
| A, below the layer | 100 | 100 | 100 | 100 | 0 |
| A, decoy, below the layer | 100 (86) | 100 (99) | 100 (83) | 100 | 0 |
| A with mobile decoy | 100 | 100 | 100 | 100 (86) | 0 |
| C with mobile decoy | 100 | 100 | 100 (67) | 0 | 0 |
| A, from 30 m up to 10 m | 0 | 0 | 0 | 0 | 0 |

**How much the RTE matters.** The same mixed seeker enabled at 70% (`kit_t8_misto_70.txt`) holds the 150° course to 0
against the SET-65 from 2 km and against the Mk 48 from 4 km, and to an average of 33 against the USET-80 from 4 km (it
hits only from astern). At 60% those three cells average 67, 100 and 100. The 90° course, on the other hand, doesn't
change: 0 from 4 km against the SET-65 and the USET-80 in both cases.

**The in-game test** (`kit_t8_partita.cpp`, `kit_t8_serie.sh`, `kit_t8_analisi.py`, November 4, 2026). A Krivak II running
the editor's mission script against the 688 with the real dynamics and orders given from the stations: Faroe Islands in
February, war, 5 and 20 knots, 3 seeds, 2,000 s per game, 432 games. The ship fires when it decides to, after 780 s on the
contact, so the range can't be chosen: what counts is the range measured at launch. In 210 games it didn't fire. The
maneuvers start at launch (“immediately”) or at the boat's real torpedo warning. That leaves 18 launches from 150 m, the
same for every maneuver, and 21 from 30 m. It's the SET-65 only, only the first torpedo counts, and three seeds don't make
a statistic. “No maneuver” here means holding course and speed, even at 20 knots.
Each cell: hits out of launches, immediately / at the warning.

| Maneuver, from 150 m | 0.26-0.84 km | 1.25 km | 4.45-7.23 km | 8.61 km |
|---|---|---|---|---|
| No maneuver | 0 of 7 / 0 of 7 | 1 of 1 / 1 of 1 | 7 of 9 / 7 of 9 | 0 of 1 / 0 of 1 |
| A: stern to the torpedo, flank | 0 of 7 / 0 of 7 | 1 of 1 / 1 of 1 | 0 of 9 / 1 of 9 | 0 of 1 / 0 of 1 |
| B: 90° off its course | 0 of 7 / 0 of 7 | 1 of 1 / 1 of 1 | 0 of 9 / 2 of 9 | 0 of 1 / 0 of 1 |
| C: 150° off its course | 0 of 7 / 0 of 7 | 1 of 1 / 1 of 1 | 0 of 9 / 4 of 9 | 0 of 1 / 0 of 1 |
| C with stationary decoy | 0 of 7 / 0 of 7 | 1 of 1 / 1 of 1 | 0 of 9 / 3 of 9 | 0 of 1 / 0 of 1 |

| Maneuver, from 30 m | under 1 km | 1-2 km | 2-4 km | 4-8 km | over 8 km |
|---|---|---|---|---|---|
| A, up to 10 m | 3 of 6 / 3 of 6 | 0 of 2 / 2 of 2 | 0 of 3 / 2 of 3 | 0 of 9 / 0 of 9 | 0 of 1 / 0 of 1 |

Where the game doesn't match the probe's tables (none of them has been adjusted):
- **The warning doesn't sound at launch.** The probe assumes you hear the torpedo as soon as it starts, and in real play
  that assumption isn't borne out. From under 1 km the warning comes 26-30 s after launch, with the torpedo at about
  280 m; from 4-8 km, after 85-482 s (median 300 s), with the torpedo at about 3 km. In 68 shots out of 222 it never
  sounded: none of those shots hit.
- **Reacting late costs, and turns cost more.** Between 4.45 and 7.23 km, immediately, every maneuver stays at 0 of 9. At
  the warning, running takes 1, 90° 2, 150° 4, 150° with the decoy 3. The tables give 0 at 90° and at 150° from 4 km out.
- **Under 1 km, from 150 m, no hits**, not even with no maneuver (0 of 7, median closest approach 77 m). The tables, which
  start at 1 km, give 100 there. Nobody has looked into why.
- **The ceiling isn't enough up close** (rule 8). The tables give 0 down to 1 km; in real play, 3 hits in 11 under 3.2 km
  reacting immediately, 7 in 11 at the warning. From 5.96 km out, no hits. The comparison with staying at 30 m is missing.
- **Zones B and C aren't tested from 150 m.** The ship didn't fire between 1.25 and 4.45 km, so 90° around 4 km and the
  decoy at 2 km (rules 3 and 4) remain the probe's. “From 4 km, running no longer saves you” (rule 3) can't be claimed:
  from 4.45 and 4.63 km running avoided both launches, but so did holding course in one of the two.

Rule 2, on the other hand, holds up: from 7 km and beyond, running never took a hit when reacting immediately. Noise holds
up too: at 5 knots the ship fired 7 times in 8 from under 1 km, at 20 knots 8 times in 10 between 4.45 and 7.23 km.

**What it doesn't measure.**
- A real game, in the tables: their boat has constant acceleration, the tactical-diameter radius and 2 m/s in depth
  (ESTIMATES); there are no dynamics, no trim and no bottom. The only comparison is the one above.
- In the tables, a torpedo heard late. There the range at which you hear it is the launch range: one fired from far off
  and heard at 4 km has less run left, but its seeker is already enabled.
- The table takes the worst bearing. From ahead, running at 2 km against the SET-65 works: it depends on where the
  seeker enables, but it isn't a rule to count on. The 1989 manual is right to say you have less time from ahead.
- The stationary decoy goes out at once and the mobile one after 5 s, on the course you're leaving. In the game the mobile decoy
  comes out of the tube if one is loaded, and you set those times. The 1989 688 has no mobile decoy: its rows apply to
  modern mode.
- A wrong solution, which is the rule in a real game, isn't here: the torpedo always starts aimed correctly, and at the
  boat's position at launch, whereas the AI with its TMA aims at the intercept point. Nor is there a wire-guided torpedo
  with an operator who rejects decoys (D2 §2.5, D1 §2.10), and that's harder: an expert rejects a stationary echo more
  than 10° off his estimate.
- Shallow water and the bottom aren't in it: rule 9 comes from the D1 §2.5 and 2.6 model, not from this test.

## 4. A scene to try it

- **Library S12 “The Hunter Group”** (Alfa, war): the launch gives you away, and the window to get out is short.
- **A quick mission against a Krivak II** (chapter 11 of Volume 1): its weapon is the SET-65 out to 8 km. Get it to fire
  from about 4 km, and replay the same seed first with the run and then with the 90° turn; the chart, with the replay's
  truth, shows where the torpedo goes. The range is the ship's choice: in the §3 series, from 150 m, it fired from beyond
  4 km only with the boat at 20 knots, except once.
- **The Crazy Ivan:** library S19 “Holy Stone” (T12), trailing an outbound SSBN: watch when the bearing starts to move
  fast, and compare your depth with his.
