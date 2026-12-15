# T2. The environment as a weapon

*Author: disassembler. Review of 31/10/2026. Status: draft (editor: kit). The numbers are measured with the engine
(`tools/re/prove/suite_acustica/sonda_tattiche/t2*.cpp`): the BQQ-5 sphere of a 688 at 5 knots against a Victor III,
with ray tracing (level B), the sound speed profile of the theater and month, and wind at 7 m/s unless stated
otherwise.*

The sea decides who hears whom before the machinery does. The same Victor III at 5 knots can be heard at 18 km or at
5 km, depending on depth and month. If you know the sea, you choose where to be.

## 1. The rules of thumb

1. **First of all, the layer.** In winter the northern theaters have a mixed layer at the surface (down to 225 m off the
   Faroe Islands in February, 375 in the Barents, 400 in the Celtic Sea). Same side of the layer: you hear each other
   from far off. Different sides: you hear each other only up close. Put yourself on the other side of the layer from
   whoever is looking for you.
2. **In summer there is no layer.** In August the surface is warm and sound bends downward: two boats at 50 m hear
   each other only up close (2.5 km off the Faroes, 1.5 km in the Celtic Sea). Deep down you hear much farther (7.5 and
   21 km at 250 m).
3. **The wind is your cover noise.** A rough sea drowns the signal: at the same depth and in the same month, range drops
   from 49 km with a 2 m/s wind to 18 km at 7 m/s, and under 2 km at 15 m/s. In a gale, near the surface, you are
   almost invisible to passive sonar; so are the others to you.
4. **Speed costs dearly.** Off the Faroes in February, at 250 m, the Victor III can be heard at 6 km at 5 knots, at 25
   at 10, at 57 at 15, at 99 at 20. Every 5 knots more multiplies the radius at which they hear you.
5. **The shadow zone and convergence.** In deep water, beyond the direct-path radius, there is a ring that nothing
   reaches; farther out the sound comes back up from the deep. Off the Faroes in February, at 250 m and 15 knots, the
   Victor can be heard out to 30 km, then nothing until 42, then in patches between 42 and 57 km. You can slip through
   the shadow; in the convergence zone they hear you even from far away.
6. **A shallow bottom changes everything.** In the Barents (300 m) the bottom reflects: ranges are longer than in deep
   water at the same depth (14.5 km at 250 m in winter, against 5.5 off the Faroes). In the Baltic (60 m) in winter you
   hear each other at 6-9 km; in summer, with no layer, at less than 2 km.
7. **Distant shipping matters little to the sphere.** The noise of distant ships lies below the sphere's frequencies:
   from light to heavy shipping, range changes by less than a kilometer. For the streamed array, which listens lower,
   it matters more (chapter C3).

## 2. The why

- Propagation, the layer, the shadow, convergence, the bottom and ray tracing: Volume 2, chapter C2.
- Noise from sea, wind, rain, shipping and ice: chapter C3.
- Weather by theater and month: chapter E7; the player's sea and the wind at the spot: E7 §2.

## 3. The numbers

**Detection range of the Victor III at 5 knots**, source depth → receiver depth, wind 7 m/s:

| Theater | Month | Layer (m) | 50 → 50 | 50 → 250 | 250 → 250 | 250 → 50 |
|---|---|---|---|---|---|---|
| Faroes | February | 225 | 18 km | 5 km | 5.5 km | 5 km |
| Faroes | August | 0 | 2.5 km | 3.5 km | 7.5 km | 4 km |
| Barents | February | 375 | 27 km | 10.5 km | 14.5 km | 5 km |
| Barents | August | 0 | 8.5 km | 5.5 km | 11.5 km | 6.5 km |
| Celtic Sea | February | 400 | 22 km | 5 km | 6 km | 5 km |
| Celtic Sea | August | 0 | 1.5 km | 2.5 km | 21 km | 3.5 km |
| Gibraltar | February | 125 | 13.5 km | 6.5 km | 22 km | 6 km |
| Gibraltar | August | 0 | 8 km | 9 km | 16 km | 6.5 km |
| Otranto | February | 400 | 18 km | 6 km | 11 km | 5.5 km |
| Otranto | August | 0 | 13.5 km | 7 km | 17 km | 8 km |
| Kurils | February | 400 | 25.5 km | 14 km | 12 km | 15 km |
| Kurils | August | 0 | 16.5 km | 2.5 km | 20 km | 3 km |

Bottom depths in the test: Faroes 2,500 m, Barents 300, Celtic Sea 4,000, Gibraltar 900, Otranto 800, Kurils 3,000.

**The Baltic** (bottom 60 m, a Kilo at 4 knots): in February, with the layer at 80 m, 8.75 km between 20 and 20 m, 6.75
between 20 and 40, 6.25 between 40 and 40; in August 0.75-1.5 km.

**The wind** (Faroes, February, 50 → 50, Victor III at 5 knots): 49.5 km at 2 m/s, 18.25 at 7 m/s, 1.75 at 15 m/s.
Shipping, from 0.2 to 0.9, shifts range by less than a kilometer.

**Speed** (Faroes, February, 250 → 250): 5.75 km at 5 knots, 25 at 10, 57 at 15, 99 at 20, over 117 at 25.

## 4. How the AI uses it

The AI's sonar operator hears through the same sea: the layer, the wind and speed apply to him just as they do to you.
An AI ship with VDS or a streamed towed array tows its fish 30 m below the layer (chapters E6 and C6 §2.10): in winter,
against a ship like that, staying below the layer is not enough. Keep an eye on its speed: above towing speed it
recovers the fish, and for that time it is deaf below the layer.

## 5. To try it

- **Sandbox, Faroe Islands in February:** a Victor III at 5 knots and the 688 at 18 km, both at 50 m. Then the 688
  goes down to 250 m: the contact disappears.
- **The same scene in August:** at 50 m you lose the Victor at 2-3 km; at 250 m it comes back at 7 km.
- **Library S09 “Aport”** (the Iceland-Faroes barrier) and **I08 “Long Shadow”:** the layer and speed against a
  barrier.
