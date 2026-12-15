# T6. Attacking with the 688

*Author: kit (the part on the AI runtime still to be re-read against the runtime). Review of 03/11/2026. Status: draft.
Lethality is measured with the engine (`strumenti/letalita`, 8 seeds, targets at 150 m and 5 knots; output in
`tools/re/prove/suite_acustica/sonda_tattiche/kit_t6_*.txt`). The runs, the seekers and the missiles come from
`data/motore/siluri.toml` and `missili.toml` and from Volume 2 (D1, D3).*

A successful attack is the end of the cycle in chapter T1: you reach the shot with a good solution, you shoot so the
seeker finds the target before the target finds the torpedo, and you pull away without losing the wire.

## 1. The rules of thumb

1. **Solution first.** The Mk 48 seeker hears passively at 4 km and actively at 1.5 km (the ADCAP at 5 and 2 km),
   in a ±45° cone (±50°). If the TMA solution is off by more than that, the torpedo searches in the wrong place. With
   an uncertain solution, the snake search pattern is the better choice: it covers more water.
2. **The RTE.** The seeker enables at the RTE: set it 3-4 km short of where the target will be. Too early, and
   the seeker hears you or the decoys; too late, and the target has already gone by.
3. **Ceiling and floor.** Against a submarine, the ceiling above it and below friendly and neutral surface ships; the
   floor below it. That way the seeker is not distracted by the surface or the bottom.
4. **Slow or fast.** At 40 knots the Mk 48 runs 50 km and is quieter: for long shots. At 55 knots it runs 38 km: for
   fast or close targets. The ADCAP at 60 knots runs 32 km.
5. **The wire.** As long as the wire holds, the seeker's bearings come back aboard and you can correct its course.
   The wire breaks above 12 knots, or when you turn faster than 2° a second for more than 5 seconds. After the shot,
   maneuver gently. If the wire reports a “stationary source”, it is probably a decoy.
6. **One hit is enough.** Every direct or under-keel hit breaks the pressure hull. In the test, a Mk 48 under the keel
   or a Mk 46 on contact sinks a Victor III or an Akula in about two minutes, an Alfa in one. A Mk 48 that goes off 10 m
   abeam sinks them in 4-8 minutes. You do not need a salvo to kill: you need it to hit.
7. **The salvo.** Two torpedoes, with different search depths or angles, cover the errors in the solution and the
   decoy's offset. The second can go after the first has enabled, steered on the bearing the first one sends back.
8. **Missiles.** Harpoon and TASM launch from 20-60 m at no more than 10 knots. The target has to be beyond minimum
   range (5.6 km for the Harpoon, 9.3 for the TASM) and inside maximum range (111 and 460 km). The seeker's area
   (12-23 km for the Harpoon, 15-35 for the TASM) must be clear of neutrals and friendlies: the seeker locks onto the
   first ship it sees. On arrival the ship's defenses can stop it, with the probability for its class: against a
   well-defended ship a single missile is often not enough. A missile that is stopped blows up in the air short of the
   ship, and you can see it through the periscope.
9. **The launch gives you away.** The capsule breaking the surface, the flash and the smoke can be seen; the launch
   noise can be heard for a hundred seconds. A torpedo launch is heard too: within 20 km a submerged enemy submarine
   gets a bearing on you one time in two. It then evades, launches its decoys and, if it is weapons free, answers with a
   torpedo down that bearing (the *snap shot*). After a launch, change depth and get out.
10. **The withdrawal.** After the shot turn away gently, on the wire; once the torpedo has acquired or the wire is
    broken, go deep under the layer and open out at quiet speed (T1). Leave the anti-circular run on: if your torpedo
    circles, it shuts down instead of coming back at you. The target reacts when it hears the torpedo: within 3 km if
    it holds it as a contact, always within 1.5 km, or when its intercept receiver hears the seeker pinging. It goes to
    flank with its stern to the torpedo, dives below the seeker's floor and launches decoys (the Soviet nuclear boats also
    the self-propelled MG-74). This is why the wire matters: your correction comes after its turn. A ship that hears the
    torpedo within 4 km runs at flank for 3-5 minutes.

## 2. The why

- The seekers, the run, the search, the wire and the settings: Volume 2, D1; Volume 1, §6.3.
- The missiles, the fire plan, the seeker and ship defenses: D3. A missile stopped by the defenses blows up in the air
  about 500 m short of the ship (since November 3, 2026: `fine_missile` code 2 in the log, chapter F1), and you can see
  it through the periscope.
- Damage to a submerged target (shock, the pressure hull, flooding): B3.
- Decoys and how the seeker rejects them: D2.
- TMA and the solution: C13 and T5.

## 3. The numbers

**Torpedo lethality against submarines** (strumenti/letalita, 8 seeds, targets at 150 m and 5 knots):

| Hit | Victor III | Akula | Alfa |
|---|---|---|---|
| Mk 48 under the keel (5 m) | 8 of 8 lost, in 114 s | 8 of 8, in 124 s | 8 of 8, in 57 s |
| Mk 48 abeam, 10 m from the hull | 8 of 8, in 402 s | 8 of 8, in 464 s | 8 of 8, in 258 s |
| Mk 46 on contact | 8 of 8, in 114 s | 8 of 8, in 124 s | 8 of 8, in 57 s |

The Mk 46 and the Mk 48 under the keel give the same times: both break the pressure hull (shock factor above 2), and
from there the flooding is the same.

**The 688's torpedoes and missiles:**

| Weapon | Speed | Run or range | Seeker |
|---|---|---|---|
| Mk 48 | 55 knots (40) | 38 km (50) | passive 4 km, active 1.5 km, ±45° |
| Mk 48 ADCAP (from 1988) | 60 knots (40) | 32 km (50) | passive 5 km, active 2 km, ±50° |
| UGM-84 Harpoon | 240 m/s | 111 km, minimum 5.6 | 12, 18, 23 km for small, medium, large target |
| UGM-109B TASM | 245 m/s | 460 km, minimum 9.3 | 15, 25, 35 km |

## 4. A scene to try it

A quick mission with the 688 against a Victor III (chapter 11 of Volume 1): run TMA to a good solution, fire a Mk 48
on the wire with the RTE 3 km short of the target, and watch in the replay when the seeker hears it. Then do it
again with the RTE too short. For missiles, a mission with a surface ship 30-80 km away and a fishing boat close to
it: watch what the seeker locks onto if the area is not clear.
