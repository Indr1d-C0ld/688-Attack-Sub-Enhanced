# T3. Searching

*Author: disassembler for the numbers, measured with the engine (`tools/re/prove/suite_acustica/sonda_tattiche/t3.cpp`);
the kit for the editing and the diagrams. Review of 03/11/2026. Status: draft (editor: kit). Unless stated otherwise: a
Victor III at 5 knots and 50 m, the 688 at 50 m, the Faroe Islands in February (the layer at 225 m), wind 7 m/s, ray
tracing.*

You find the other boat when you listen better than you are listened to. The 688 has two ears, the bow sphere and the
towed array, and both go deaf with speed. Searching means going slow where you listen, and fast where you lose
nothing.

## 1. The rules of thumb

1. **Under 10 knots the sphere hears as if stopped.** Flow noise starts to take over around 8 knots; up to 10 the range
   stays what it is when stopped (18 km). At 12 knots it drops to 12.5 km, at 15 to 9.5, at 17 to 6.3, at 20 to less
   than 2.
2. **The array hears two and a half times as far, but not above 17 knots.** Streamed, the TB-16 hears the same Victor at
   48.5 km up to 10 knots, 39.5 at 12, 34 at 15, 28 at 17. Above 17 knots it is deaf: half a kilometer.
3. **Sprint and drift.** Alternate a fast leg, in which you are deaf, with a slow one in which you hear everything. With
   the array, 10 minutes at 15 knots (2.5 miles of ground, but deaf beyond 34 km) and 10 minutes at 5 knots listening
   out to 48 km: the average is 10 knots, and the picture is refreshed at every drift. AI ships with VDS do the same: 5
   minutes drifting at 6 knots, then 10 of sprint (chapter C6 §2.10).
4. **The sphere cannot see behind.** The baffles (`baffles_gradi`, 35° on each side) take the sphere off the stern: the
   same Victor, behind you, can be heard at half a kilometer. Astern, the array does the listening; it hears there too,
   with the wide beam of the aft endfire. If you have no array, “clear your baffles”: a 60-90° turn every so often.
5. **The array cannot see ahead, and goes blind in a turn.** The forward endfire, 25° on each side around the bow, is
   blind (−30 dB); in a turn faster than 0.3 °/s the array is blind, and for 2 minutes after the turn it still loses up
   to 10 dB. At 5 knots with 15° of rudder it keeps listening; at 10 knots with the same rudder it goes blind.
6. **You resolve the array's mirror bearing by turning.** The array gives two bearings, the true one and its mirror
   about the array's axis. Turn 30° or more (`VIRATA_LATO_DEG`): the true bearing shifts consistently with the maneuver,
   the mirror does not. The AI, too, believes one side at random until it turns.
7. **Search from the right side of the layer.** In winter the same hunt is worth 18 km above the layer and 5 km across
   it (chapter T2): choose the depth where the target is, or will be.
8. **ESM first, then the periscope.** ESM hears a radar farther away than that radar can see you: intercept range is the
   radar horizon times 1.1-1.3 (C10). Raise the ESM antenna first, for a few seconds: if no one is transmitting nearby,
   raise the periscope. ESM gives you the Krivak's radar at 30 km, before she can see your mast.
9. **Look briefly.** The crew warns you after 30 s with the head up, and a long look goes into the log (C9 §2.6). Radar
   searches for you one antenna sweep at a time: each sweep has its own probability, and the sweeps add up. A P-3C
   searching at 5 miles sees you with 47% on every sweep of its APS-115, and within a minute almost certainly; the
   S-3B's APS-137 makes five sweeps a second. A 10-second look is a gamble; a one-minute look, under an aircraft, is a
   lost bet.
10. **Slow, low, with the sea.** The head is seen mainly by its feather: at 3 knots a raised Type 18 can be seen at
    3.9 km, at 10 knots at 7.9. Keep 1.5 m out, no more: the radar cross section grows with the square of the height.
    In a heavy sea you are nearly invisible (at sea state 5 the Type 2 can be seen at 650 m), and at night far more so
    (135 m with the naked eye). Against a low sun, the lens glints.
11. **The Type 2 to look, the Type 18 to work.** The attack periscope (Type 2) has a small head: 0.45 m² on radar and
    2.2 km by eye at 3 knots. The Type 18, with its optics, is big: 3.4 m² and 3.9 km. For a safety look or a firing
    look, the Type 2.
12. **Raising the periscope changes the hunt.** The enemy reacts to what it sees. In the scene `PROVA_T4_ELICOTTERO`,
    with the same seed: with the boat at periscope depth and the periscope down, the Ka-27 at five and a half minutes is
    in a hover at 1.4 km with its sonar dipped; with the periscope raised for 100 s, at the same moment it heads
    straight for the boat at 100 m altitude, from another direction.
13. **Your own radar gives you away.** Switched on, the 688's radar sees ships within 20 km but not periscope heads, and
    the ESM of an enemy submarine with its antenna up hears it out to 20 km. In peacetime, for a fix on the coast, it is
    fine; on a hunt, no.

## 2. The why

- Self-noise, flow, the baffles: Volume 2, chapters C1 §2.1 and C6 §2.4.
- The array, endfire, turning, the mirror bearing: C6 §2.5 and §2.6.
- The layer and propagation: C2, and tactic T2.
- The periscope, ESM and radar: C9 (§2.6 exposure, §2.7 the head on radar, §2.8 the head by eye) and C10 (§2.4 radar
  against the head, one sweep at a time; §2.9 the player's radar; §2.10 the two examples).

## 3. The numbers

**Range against own speed** (the Victor III at 5 knots, west of the 688):

| Own speed | Sphere ahead | Sphere on the beam | Sphere astern | Array on the beam | Array astern |
|---|---|---|---|---|---|
| 3 kn | 18.25 km | 18.25 km | 0.5 km | 48.5 km | 48.5 km |
| 5 kn | 18.25 km | 18.25 km | 0.5 km | 48.5 km | 48.5 km |
| 8 kn | 18.25 km | 18.25 km | 0.25 km | 48.5 km | 48.5 km |
| 10 kn | 18 km | 18 km | 0.25 km | 48.5 km | 48.5 km |
| 12 kn | 12.5 km | 12.5 km | 0.25 km | 39.5 km | 39.5 km |
| 15 kn | 9.5 km | 9.5 km | 0.25 km | 34.25 km | 34.25 km |
| 17 kn | 6.25 km | 6.25 km | 0.25 km | 27.75 km | 27.75 km |
| 18 kn | 2.5 km | 2.5 km | 0.25 km | 0.5 km (deaf) | 0.5 km |
| 20 kn | 1.75 km | 1.75 km | 0.25 km | 0.25 km | 0.25 km |

The array ahead is not in the table: the forward endfire is blind at every speed.

**What this means for the search.** The width you sweep is twice the range. At 5 knots with the array you sweep a
97 km wide swath at 9.3 km per hour of ground: 900 km² per hour. At 15 knots, 68.5 km of width at 27.8 km/h: 1,900 km²
per hour. You sweep more, but at 15 knots your own noise rises too: the Victor III of tactic T2 can be heard at 6 km
at 5 knots and at 57 km at 15, and a 688 is not very different. The sprint and drift of §1.3 sweeps about 1,400 km²
per hour; half the time you are silent, and at every drift the picture is refreshed.

**The head by eye** (C9 §2.8): the reference range, at which an alerted lookout has half the maximum rate, with 1.5 m
out, by day, at sea state 2 (in parentheses, unalerted lookouts).

| Speed | Type 2 | Type 18 | Type 2, sea state 5 | Type 18, night, eye | Type 18, night, intensifier |
|---|---|---|---|---|---|
| 3 knots | 2.2 km (1.5) | 3.9 km (2.7) | 650 m | 135 m | 770 m |
| 6 knots | 2.8 km (1.9) | 5.1 km (3.6) | 820 m | 180 m | 1.0 km |
| 10 knots | 4.1 km (2.9) | 7.9 km (5.6) | 1.2 km | 280 m | 1.6 km |

**The head on radar** (C10): R50, the range at which one antenna sweep sees a periscope with probability 0.5.

| Radar | Sweep | R50, sea state 2 | R50, sea state 4 |
|---|---|---|---|
| APS-115 (P-3C) | 6 s | 11.1 km | 3.7 km |
| APS-137 (S-3B) | 0.2 s | 18.5 km | 7.4 km |
| SPS-55 (NATO ships) | 3.75 s | 9.3 km | 3.7 km |

## 4. How the AI searches for you

The AI uses the same rules and the same numbers: the same flow noise, the same baffles, the same array that goes blind
in a turn. An AI submarine on a trail turns to “clear its baffles” (the Crazy Ivan, which it does not repeat right
away; chapter E6); ships with VDS do sprint and drift. If you follow it from behind, you are in its blind cone until it
turns.

## 5. To try it

- **Sandbox, Faroe Islands in February:** the 688 with the array streamed and a Victor III at 5 knots at 40 km. At 5
  knots you hear it; go up to 18 knots and you lose it, come back to 5 and you find it again.
- **Library S10 “The Frigate's Cable”:** half an hour in a ship's blind cone, and the wake.
- **Library S14 “The Waiting Trailer”:** searching for an SSBN coming out of the channel, with the array's mirror
  bearing to resolve.
- **Sandbox with the P-3C:** the 688 at periscope depth and a P-3C searching at 10 km, with the truth turned on. Raise
  the Type 18 for one minute at 6 knots and watch when the aircraft detects you; do it again with the Type 2 for 10
  seconds at 3 knots, ESM first.
