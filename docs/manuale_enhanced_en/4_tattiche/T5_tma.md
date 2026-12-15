# T5. TMA in practice

*Author: disassembler. Review of 03/11/2026. Status: edited draft (editor: kit). The numbers are measured with the
engine's solver, `risolvi_tma` and `ManovreTma` (`tools/re/prove/suite_acustica/sonda_tattiche/t5.cpp` and
`t5_aob.cpp`; results in `t5.txt` and `t5_aob.txt`), not estimated. Unless stated otherwise: the 688 at 6 knots, a target at 10 km
crossing at 8 knots, bearings every 5 s with 1° of error, medians over 20 seeds. A “good solution” means range
observable with a sigma under 15%, the threshold of the AI's NATO doctrine.*

Passive sonar gives you only the bearing. The target's range, course and speed you work out from the series of
bearings, and only if you maneuver the right way. That is TMA: the MATE, Ekelund ranging, the time-bearing
panel. The game does not solve it for you; the AI solves it on its own, with the same math.

## 1. The rules of thumb

1. **On a single leg there is no range.** With course and speed held constant, a close, slow target and a distant,
   fast one produce the same bearings. In an hour on a straight leg the solution never becomes good. The MATE shows you
   green residuals at 5 km just as at 15: that is not an instrument error, it is geometry.
2. **Run two legs, and turn 60-90°.** A first leg of 3-6 minutes, then a turn that puts the target on the opposite
   bow. With 60-90° the solution is good 9-13 minutes from the start. With 30° it takes 20, and with a 3-minute leg and
   a 30° turn, over an hour, it comes good only 6 times in 20.
3. **Long legs are more accurate, short ones are faster.** With 3-minute legs and 90° the solution is good at 9
   minutes with 13% error. With 10-minute legs it gets there at 14 minutes, but with 8%, and never over 20%.
4. **Changing speed works, but not as well.** On the same course, going from 6 to 15 knots gets the solution at 16
   minutes; from 6 to 3 knots, at 27. The 90° turn does the same job in 12. And at 15 knots the sphere hears roughly half as
   well (chapter T3).
5. **Bearing rate gives you range, if you know the speed.** The 1934 rule in handy units:

   ```
   bearing rate [°/min] ≈ 1.8 × speed across the line of sight [knots] / range [km]
   ```

   At 10 km a target
   crossing at 8 knots draws 1.4° a minute; at 3 km, 4.7°. A high bearing rate means close or fast. **Zero bearing
   rate is an alarm**: the target is heading straight at you or straight away, and with a steady bearing and closing
   range it ends up on top of you.
6. **Ekelund gives range from two bearing rates.** Measure the rate on the leg before and after the turn, on the
   time-bearing panel (key 9):

   ```
   range [km] ≈ 1.8 × change in your speed across the line of sight [knots] / change in bearing rate [°/min]
   ```

   Take the rates short, straddling the turn: Ekelund ignores the fact that the bearing accelerates. It
   is a starting point for the MATE, not the solution.
7. **The MATE is good when the residuals are mostly green on both legs, with no trend.** Green means under 1°: with a
   weak contact the sensor error alone is enough to turn a few of them yellow. Start from Ekelund or from the vernier's
   CPA proposal (Enter). A row of residuals that climbs or falls means a wrong solution even if it is green: the range,
   course or speed still need moving. Keep the MATE open: a mission can score your course estimates (C13 §2.3; S20,
   T12).
8. **Sigma is optimistic.** When the solver says “good”, the median true error is 10%, but the worst of the 20 cases
   is at 44%. Before you shoot, a third leg, the vernier's CPA or a ping confirms the range.
9. **The periscope AOB is worth something only if it is precise.** The angle on the target's bow fixes its course.
   Your observation carries an uncertainty of ±10° at 6× and ±15° at 1.5× (Volume 1, ch. 4; Z, X, then Space). On the
   solver, over half an hour on a single leg:
   - at ±10° it takes four looks to get the range, with a sigma of 15-17%;
   - at ±20° it is never enough;
   - at ±5°, which the periscope does not give you, one would do.

   Sigma is optimistic here too: with four looks at ±10° the true error reached 31%. In the MATE the observation does
   not give the range: it appears in the PERISCOPE row with its residual from the solution, and it tells you whether
   the course holds. Combined with the turn it helps: two AOBs at ±20° plus the turn give the solution at 9 minutes with
   8% error, instead of 12 with 10%.
10. **If the target maneuvers, the residual strip tells you.** A 30° turn on its part pushes the residuals of the new
    bearings to 2° in five minutes, a 60° turn to 4°, a 90° turn to almost 6°. The old solution is then off by 12%
    after 5 minutes and by 21% after 10 (with 60°). Start over: the MATE uses every bearing, and the ones from before
    its maneuver now lead you astray. Switching target (G) and coming back to the first one clears the series.
11. **With the array, resolve the mirror first.** The array gives the true bearing and its mirror image across the
    array axis. On a single leg the mirror is a solution just as consistent as the true one. The same turn of 30° or
    more that TMA needs resolves it: the true bearing shifts consistently with the maneuver, the mirror does not
    (chapter T3, rule 6). The AI, with the mirror unresolved, gives up after 3 legs.
12. **Far away and with poor bearings, it takes longer.** At 3 km the solution is good in 8 minutes with 6% error,
    at 20 km in 13 with 17%, at 40 km in 17. With 0.3° of bearing error 8 minutes is enough; with 4° it takes 20,
    and the error climbs to 18%.

## 2. The why

- The target model, the unobservability of a single leg, the 1934 rule and Ekelund: Volume 2, chapter C13
  §2.2, §2.4 and §2.8.
- The MATE, Ekelund ranging (with the figure in C13 §2.7), the lines and the time-bearing panel: C13 §2.3, §2.5-2.7;
  in Volume 1, §5.4.
- Bearing error, which grows as the signal weakens: C1 and C13 §2.1.
- The proposal from the vernier's CPA: C13 §2.3 and C5.
- The array mirror: C6 §2.6.
- TMA and the AI's legs: C13 §2.9 and E6 §2.5.

## 3. The numbers

**Two legs: how long to a good solution** (from the start of the first leg; 10 km, 1°):

| First leg | 30° turn | 60° turn | 90° turn |
|---|---|---|---|
| 3 min | 34 min, 25% (good 6 times in 20) | 11 min, 11% | 9 min, 13% |
| 6 min | 20 min, 11% | 13 min, 11% | 12 min, 10% |
| 10 min | 23 min, 5% | 17 min, 6% | 14 min, 8% |

Each cell gives the median time and the median range error at the moment the solution becomes good.

**Range, bearing error, the target** (6-minute leg, 90° turn):

| Case | Time | Median error | Worst |
|---|---|---|---|
| 3 km | 8 min | 6% | 22% |
| 5 km | 10 min | 8% | 31% |
| 10 km | 12 min | 10% | 44% |
| 20 km | 13 min | 17% | 37% |
| 40 km | 17 min | 17% | 45% |
| bearings at 0.3° | 8 min | 6% | 23% |
| bearings at 2° | 14 min | 12% | 40% |
| bearings at 4° | 20 min | 18% | 43% |
| target at 3 knots | 10 min | 13% | 26% |
| target at 25 knots | 14 min | 20% | 42% |
| target closing head-on | 13 min | 7% | 20% |

**Course or speed** (10 km; after 6 minutes at 6 knots on 315):

| Maneuver | Time | Median error |
|---|---|---|
| 90° turn | 12 min | 10% |
| 6 to 15 knots, same course | 16 min | 15% |
| 6 to 3 knots, same course | 27 min | 10% |

**Periscope AOB on a single leg** (10 km; looks starting after 5 minutes, every two and a half minutes; the solution at
30 minutes; the solver's sigma, not the true error, over 3 seeds):

| AOB | 1 look | 2 | 4 | 8 |
|---|---|---|---|---|
| ±5° | sigma 15-19% | 8-13% | 5-10% | 3-4% |
| ±10° | not observable | not observable | 15-17% | 11-13% |
| ±20° | not observable | not observable | not observable | not observable |

**The maneuvering target** (the earlier good solution, carried forward; 10 km):

| Its turn | Residual of new bearings after 5 min | Error after 5 min | After 10 min |
|---|---|---|---|
| 30° | 2.0° | 7% | 12% |
| 60° | 4.0° | 12% | 21% |
| 90° | 5.8° | 17% | 32% |

## 4. How the AI finds you

The AI does not know where you are until it has run its legs. From passive sonar it has only your bearing, just as
you have only its. It uses the same solver:
- one bearing every 20 s;
- one solution a minute;
- your position on its chart only once the range is observable.

To make it observable it maneuvers according to its navy's doctrine (`[tma.*]` in `interazioni.toml`; E6 §2.5):

| Doctrine | Legs | Bow angle | TMA speed | Done at sigma | After the turn, with the array |
|---|---|---|---|---|---|
| NATO (usa, uk) | 3-6 min | 45° | 6 knots | 15% | 2 min |
| Soviet | 4-8 min | 60° | 8 knots | 20% | 3 min |
| Alfa | as Soviet | | 12 knots | | |
| Kilo and Foxtrot | as Soviet | | 4 knots | | |

In the mission a leg ends as soon as the range is observable: the doctrine's sigma is stricter, and it almost never
gets to decide (E6 §2.5). Inside 4 km it puts the target abaft the beam (100°), so the leg opens the range. It runs
legs only when submerged, in Enhanced and editor missions, on a hostile contact with a solid track, when it is weapons
free or has locked on to you; never in the original missions. It gives up after 8 legs without a solution, after 3
with the mirror unresolved, or after 10 minutes without bearings.

**How long it takes** (its legs on the engine's solver; bearings at 1°):

| Who | At 5 km | At 10 km | At 20 km |
|---|---|---|---|
| a 688 (NATO) | 19 min, 11% | 20 min, 14% | 23 min, 9% |
| a Victor III | 21 min, 14% | 23 min, 16% | 25 min, 21% |
| an Alfa | 13 min, 12% | 15 min, 11% | 24 min, 9% |
| a Kilo | 25 min, 17% | 25 min, 18% | 28 min, 21% |

In all twenty cases it finds the solution, in one or two legs.

**What you take from this:**
- **Recognize its TMA.** A submarine that turns 30-90° every 3-8 minutes, always keeping you on one bow, is working
  out your range. Somewhere between 13 and 28 minutes, if you do nothing, it has you.
- **Spoil its solution.** Its TMA assumes you are going straight. A 60° turn on your part drives its error to 21%
  in ten minutes, and the residuals of its bearings tell it so: it has to start over.
- **Its periscope counts for little.** The AI estimates AOB with a sigma of 10° up close, which doubles at the edge
  of range and reaches 60° at night on the silhouette alone (C9 §2.16; E6 §2.3). At ±20° it never gets the range, at
  ±10° it needs four looks, and an AI periscope looks for 10 s every 3-12 minutes: it helps the legs, it does not
  replace them.
- **The position goes stale.** After three unobservable solutions in a row, that is three minutes, the position its
  TMA had given you is stripped from the contact, and the boat starts its legs over (E6 §2.5). It keeps the bearing.

## 5. Try it

- **An editor mission, Faroe Islands:** the 688 at 6 knots and a freighter at 10 km crossing at 8 knots.
  1. Designate it (G) and open the MATE (T): after 10 minutes on a straight leg you find green residuals at 5 km and
     at 15 km. That is rule 1.
  2. Turn 90° and wait another 6 minutes: only one range stays green.
  3. Try Ekelund (Q, then Enter) and compare.
- **The same mission, with the freighter turning:** in the editor's Routes give the freighter a second point, 60°
  off, half an hour's run away. Once you have the solution, wait for the turn and watch the residual strip go yellow.
- **In the sandbox, at war, a Victor III at 7 km from the 688** (V on the mission): you do not play, you watch; the
  AI commands the 688. In the God's-eye view, watch the Victor's turns once it hears it. Those are its TMA legs: count them.
  After the second, on the God's-eye slide (G) give the 688 a “go to” order 60° off, and see whether the Victor has to
  start over. At 10 km, off the Faroes, the 688 is often in the Victor's shadow zone and the solid track never comes:
  that is chapter T2.
