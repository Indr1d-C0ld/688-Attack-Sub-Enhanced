# T1. Principles

*Author: kit. Review of 03/11/2026. Status: draft. The numbers are measured with the engine
(`tools/re/prove/suite_acustica/sonda_tattiche/kit_t1_t7.cpp`, output in `kit_t1_t7.txt`): the Faroe Islands in
February, boats at 150 m, wind 7 m/s, the sphere facing the source and the streamed array taking it on the beam. In
parentheses, the farthest range at which you can still hear, in the convergence zones.*

A submarine hunt is a race to hear the other boat first. Whoever hears first gets to choose: close in, wait, or leave.
Everything else, from depth to speed, serves to win that race.

## 1. The rules of thumb

1. **The cycle.** Every engagement goes through four stages: detect, classify, localize, attack. Skipping one costs
   dearly. A torpedo fired at an unclassified contact may end up in a fishing boat. A shot without a good TMA solution
   misses and reveals where you are.
2. **Speed is noise.** Up to 10 knots the 688 is nearly silent. From 12 knots up it quickly makes itself heard: a
   Victor III listening at 5 knots hears it at 1.5 km at 5 knots, at 6 km at 12, at 14 km at 15, at 19 at 20. At 25
   knots, the 688's noise carries beyond 60 km.
3. **Speed makes you deaf.** The 688's sphere hears a Victor III at 5 knots out to about 6 km, as long as the 688 stays
   under 10 knots. At 15 knots it hears at 4 km, at 20 at less than 2. The streamed array holds up to 15-17 knots
   (16-17 km), then it is useless (chapter T3).
4. **Sprint and drift.** To cover ground without staying deaf, you alternate: a fast leg, then a slow leg to listen.
   Sprint where nobody is listening, or on the other side of the layer (chapter T2).
5. **The array and the blind cone.** The streamed array hears farther than the sphere, but it is deaf along its own
   axis: dead ahead and dead astern. To hold a contact on the array, put it on the beam. To see what is following you,
   turn: whoever is trailing you in the blind cone astern pops out on your flank.
6. **Exposure.** Periscope, antenna, radar and pings give you away more than noise does. Every minute with the periscope
   raised is a minute in which a radar or a lookout can see you (Volume 2, C9 §2.6-2.8). Raise it briefly, look fast,
   lower it.
7. **Classify before closing.** The LOFAR lines and DEMON tell you the class before the range makes it dangerous
   (chapter T4). If you do not know what it is, do not close it as if it were a target.

## 2. The why

- Every boat's signature grows with speed and jumps with cavitation: Volume 2, chapters C4 and B1 (the 688's
  cavitation threshold at zero depth is 5 knots, and it rises with depth).
- The receiver's self-noise, which grows with speed and plugs both the sphere and the array: the sonar equation,
  chapter C1.
- The streamed array, the blind cone and the mirror bearing: chapter C6.
- Exposure of the periscope, the antenna and the radar: chapters C9 and C10.
- The cycle in the game: detection and classification (C4, C5), TMA (C13), weapons (D1-D5).

## 3. The numbers

**How far away they hear you** (km): the 688 at various speeds, heard by a Victor III and by an Alfa making 5 knots.

| 688 knots | 3 | 5 | 8 | 10 | 12 | 15 | 20 | 25 |
|---|---|---|---|---|---|---|---|---|
| Victor III hears you | 1.2 | 1.5 | 2.2 | 3.8 | 6.0 (11) | 14.2 (16) | 18.8 (39) | 68.2 (100) |
| Alfa hears you | 0.8 | 1.0 | 1.5 | 2.8 | 4.0 | 6.8 (13) | 17.5 (26) | 65.0 (100) |

**How far away you hear** (km) a Victor III at 5 knots, at the 688's various speeds.

| 688 knots | 3 | 5 | 8 | 10 | 12 | 15 | 20 | 25 |
|---|---|---|---|---|---|---|---|---|
| BQQ-5 sphere | 6.5 (12) | 6.5 (12) | 6.2 (12) | 6.2 (12) | 5.5 | 3.8 | 1.8 | 0.8 |
| TB-16 array | 17.2 (26) | 17.2 (26) | 17.2 (26) | 17.2 (26) | 17.0 (24) | 16.5 (24) | 0.2 | 0.2 |

Ranges change a great deal with depth and with the month (chapter T2). At 50 m, inside the layer, the same sphere hears
the Victor at 18 km and the array at 48 (chapter T3); here, at 150 m, at 6.5 and 17.

What the two tables say together:
- **Up to 10 knots you win.** The 688 hears the Victor III at 6 km with the sphere and at 17 with the array; the Victor
  hears the 688 inside 4 km.
- **At 15 knots it is even.** The Victor hears you at 14 km, and your sphere hears it at 4: only the array keeps you
  ahead.
- **At 20 knots you lose.** They hear you at 19 km (out to 39 in the convergence zones), and you are nearly deaf.

## 4. A scene to try it

A quick mission with the 688 against a Victor III, off the Faroe Islands in February (chapter 11 of Volume 1):
1. at 5 knots and 150 m, with the array streamed, note the range at which the Victor shows up;
2. run it again with the same seed at 18 knots, and see who detects whom.

In the sandbox (chapter 12) you can watch the same game live with the truth turned on: the bearing lines tell you who
heard whom, and when.
