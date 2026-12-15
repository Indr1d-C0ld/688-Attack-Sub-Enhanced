# T7. Fighting the Alfa

*Author: kit. Review of 03/11/2026. Status: draft. The ranges are measured with the engine
(`tools/re/prove/suite_acustica/sonda_tattiche/kit_t1_t7.cpp`, output in `kit_t1_t7.txt`): the Faroe Islands in
February, boats at 150 m, wind 7 m/s. The torpedo runs come from `data/motore/siluri.toml`; the escape figures are
worked by hand from those numbers.*

The Alfa does not win the listening contest: it is noisy and its sonar is second-generation. It wins with what the
688 does not have: 41 knots, a turning circle of three lengths, automated control. You fight it on speed and depth,
choosing when to be heard.

## 1. The rules of thumb

1. **They hear you before you hear them.** At 5 knots a 688's sphere hears the Alfa at 17 km, its streamed towed array
   at 27. The Alfa hears a 688 at 5 knots only inside one kilometer. Do not try to detect a listening 688 first: let
   it detect you where you want it to.
2. **Slow or very fast, never in between.** At 15 knots the Alfa can already be heard at 60 km, and from 20 knots
   across the whole sea; meanwhile its own sonar hears almost nothing (a 688 at 5 knots only inside 200 m). At 15 knots
   you pay for all the noise without the speed that saves you. You go slow to listen, or flat out to get there or to
   get away.
3. **Speed against lightweight torpedoes.** At 41 knots a Mk 46 or a Sting Ray (45 knots, 11 km run) closes at only
   4 knots: over its whole run it gains less than a kilometer. Fired from more than a kilometer behind you, it runs out
   before it catches you. Against the Mk 48 (55 knots, 38 km) and the ADCAP (60 knots, 32 km) speed is not enough:
   they catch you if they start less than 10 km away.
4. **The tight turn.** A tactical diameter of three lengths against the 688's five: in a close chase the Alfa turns
   inside the other boat's circle. A tight turn at flank breaks the TMA solution of whoever is trailing you, and the
   torpedo on your tail has to search all over again.
5. **Depth.** At 400 m (the Alfa's test depth in the game) you are almost always below the layer, and anyone
   searching for you from above hears you poorly (chapter T2). You are not below NATO torpedoes: the Mk 46 reaches
   450 m, the Mk 48 760, the Sting Ray 800.
6. **No towed array.** The Alfa has no array: its baffles are wide and nothing covers them. Every so often it turns
   90° to listen astern (the “Crazy Ivan”, chapter T8).
7. **Soviet torpedoes.** The 53-65K is a wake homer: against a ship under way it cannot be fooled with decoys. The
   SET-65 and the SAET-60M have passive seekers and no wire: you fire them on a good solution, then let the seeker
   do the work. The SAET-60M does not go below 200 m: against a deep boat you need the SET-65.
8. **The reticle and the Bukhta.** At the periscope you read range with the reticle, graduated from the masthead
   height in the recognition book. The Bukhta ESM (2-18 GHz) hears radars before they see you: raise it as soon as you
   come up to periscope depth.

## 2. The why

- The Alfa's signature, noisy at every speed: Volume 2, C4. Its second-generation sonar: C1 and the suite in
  `data/motore/acustica.toml` (`sovietico_2gen`).
- Tactical diameter and cavitation (3 lengths, 4 knots at zero depth, against the 688's 5 lengths and 5 knots):
  B1.
- Automated control (Boksit, Tan, ПОКС): Volume 1, §2.6.
- Torpedoes, wake homing and seekers: D1; decoys (the Alfa's MG-74): D2.
- The Signal periscope reticle: C9 §2.12 and Volume 1, ch. 4; the Bukhta: C10.

## 3. The numbers

**The Alfa as heard by the 688** (making 5 knots), and **the 688 as heard by the Alfa** (the 688 at 5 knots), in km.
In parentheses, the farthest range in the convergence zones; “over 120” means across the whole test.

| Alfa's speed (kn) | 5 | 10 | 15 | 20 | 25 | 30 | 35 | 40 |
|---|---|---|---|---|---|---|---|---|
| 688 hears it, sphere | 17.0 (24) | 27.5 (55) | 59.8 (100) | over 120 | over 120 | over 120 | over 120 | over 120 |
| 688 hears it, towed array | 27.2 (55) | 61.5 (100) | 100 (111) | over 120 | over 120 | over 120 | over 120 | over 120 |
| Alfa hears the 688 | 1.0 | 0.5 | 0.2 | 0.2 | — | — | — | — |

**Outrunning torpedoes at 41 knots** (from the runs in `siluri.toml`, with the torpedo chasing in a straight line):

| Torpedo | Speed (kn) | Run (km) | Gain on the Alfa over the whole run |
|---|---|---|---|
| Mk 46, Sting Ray | 45 | 11 | 1.0 km |
| Mk 48 | 55 | 38 | 9.7 km |
| Mk 48 ADCAP | 60 | 32 | 10.1 km |

If the torpedo starts farther away than it gains, it runs out before it gets there. In practice the seeker also
has to find you, and turning costs you speed: these numbers are the best you can hope for.

## 4. A scene to try it

A quick mission with the Alfa against a 688 (chapter 11 of Volume 1):
1. at 5 knots, watch when the 688 detects you (with truth on in the sandbox, the bearing line tells you);
2. do it again with the same seed at 18 knots, and see that you are the one who no longer hears anything;
3. from an ASW helicopter dropping a Mk 46, run at 41 knots: if the torpedo enters the water more than a kilometer
   away, it will not catch you.
