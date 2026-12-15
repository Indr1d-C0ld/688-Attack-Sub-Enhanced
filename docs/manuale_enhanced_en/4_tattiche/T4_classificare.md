# T4. Classifying

*Author: disassembler. Review of 31/10/2026. Status: draft (editor: kit). The numbers are measured with the engine
(`tools/re/prove/suite_acustica/sonda_tattiche/t4.cpp`), not estimated.*

Knowing that something is out there is not enough: before you shoot, or hide, you have to know what it is. This chapter
tells you how the sonar operator gets to the class, when he gets it wrong, and how to help him.

## 1. The rules of thumb

1. **Give the sonar operator time.** From detection to the report takes 15, 30 or 60 s (expert, average, recruit); from
   the report to the class, another 30, 45 or 90 s. A POSSUB in the first minute is a hypothesis, not a class.
2. **Look at the electrical lines.** American and British boats have 60 Hz electrical power and its harmonics (120,
   180, 300); Soviet boats have 50 Hz (100, 150, 250). It is the first thing that separates the two navies, even with a
   single line.
3. **You can count blades only if it cavitates.** DEMON sees the propeller only when it cavitates: a deep, slow boat
   gives no blades. At 150 m a Victor III cavitates from 18 knots, an Alfa from 16, a 688 from 20 (table in §3).
4. **A metallic bang is a submarine.** A hatch slamming, a dropped tool, a pump: the sonar operator reports “metallic
   transient” and takes the contact to PROBSUB at once, without waiting for the lines.
5. **Lines that seem to belong to everyone are yours.** The same line on two different contacts, at the same instant,
   is yours or comes from the shared power frequency. The average and expert operators remove it; the recruit sometimes
   leaves it, and a contact gets your own boat's class.
6. **A biologic can look like a submarine.** A whale song taken for a tonal becomes POSSUB: it happens to 25% of
   recruits, 10% of average operators, 3% of experts. Before shooting at a POSSUB with no class, listen to it on the
   headphones.
7. **A signature with holes in it is suspect.** If lines the class should have are missing, or there are no blades at a
   speed at which it should cavitate, it may be a false contact (the God's-eye slide) or a decoy. A ping gives it away
   (the echo is too small), but it gives you away too.
8. **At the periscope, you call the class.** The recognition book gives you the silhouettes, the rangefinder the range,
   the AOB the course. With a sharp silhouette, by day and on the beam, you seldom get it wrong; at night, far off and
   bow-on, much more often. The same holds for the AI, and you can use it (§4).

## 2. The why

- Signatures, lines and blades: Volume 2, chapter C4.
- The sonar operator, his profiles, own-ship lines, transients and the false contact: chapter C5 §2.7-2.11.
- The periscope, the recognition book, the rangefinder, AOB and navigation lights: chapter C9.

## 3. The numbers

**Electrical lines, blades and the speed above which the propeller cavitates** (generated from
`data/motore/acustica.toml` with the engine's formula, `velocita_cavitazione_kn`):

<!-- generato: cavitazione_classi -->
| Class | Blades | Grid (Hz) | Cavitates above, at 30 m | at 150 m | at 300 m |
|---|---|---|---|---|---|
| Los Angeles (SSN-688, Flight I) | 7 | 60, 120, 180, 300 | 9.9 kn | 19.7 kn | 27.4 kn |
| Sturgeon (SSN-637) | 5 | 60, 120, 180, 300 | 8.9 kn | 17.7 kn | 24.7 kn |
| Ohio (SSBN-726) | 7 | 60, 120, 180, 300 | 11.9 kn | 23.6 kn | 32.9 kn |
| Victor III (Project 671RTM) | 4 | 50, 100, 150, 250 | 8.9 kn | 17.7 kn | 24.7 kn |
| Alfa (Project 705) | 7 | 50, 100, 150, 250 | 7.9 kn | 15.8 kn | 21.9 kn |
| Akula I (Project 971) | 7 | 50, 100, 150, 250 | 10.9 kn | 21.7 kn | 30.1 kn |
| Sierra I (Project 945) | 7 | 50, 100, 150, 250 | 9.9 kn | 19.7 kn | 27.4 kn |
| Oscar II (Project 949A) | 7 | 50, 100, 150, 250 | 7.9 kn | 15.8 kn | 21.9 kn |
| Typhoon (Project 941) | 7 | 50, 100, 150, 250 | 7.9 kn | 15.8 kn | 21.9 kn |
| Delta III (Project 667BDR) | 5 | 50, 100, 150, 250 | 6.9 kn | 13.8 kn | 19.2 kn |
| Kilo (Project 877) | 6 | 50, 100, 150, 250 | 6.9 kn | 13.8 kn | 19.2 kn |
| Charlie II (Project 670M) | 5 | 50, 100, 150, 250 | 6.9 kn | 13.8 kn | 19.2 kn |
<!-- fine: cavitazione_classi -->

The Victor III is the only one with 4 blades: with a readable DEMON there is no mistaking it.

**How often the sonar operator gets it wrong**, with all the class's lines at 10 dB, over 200 seeds per level:

| Level | Wrong class |
|---|---|
| recruit | 33% |
| average | 16% |
| expert | 2% |

It is the same for the Charlie II, the Victor III, the Akula, the 688, the Krivak and a merchant ship: the error comes
from the library's second hypothesis, not from the class. With fewer lines above the threshold the error rises, because
the hypotheses move closer together.

## 4. How the AI classifies you

The AI has the same sonar operator, at the level of the mission's adversary: untrained is a recruit, regular is
average, veteran and elite are expert. So:
- **don't cavitate:** below the speed in the table, its DEMON does not count your blades;
- **don't make hull noises:** a slamming hatch gives it PROBSUB at once. Rigged for quiet, it happens one time in four;
- **by sight,** the AI's lookout gets your class wrong with a probability that starts at 3% and grows:
  - with range relative to its sighting range, up to +60% at the limit;
  - at night, +15%;
  - bow-on or stern-on, within 25°, +15%;
  - with only the sail out, +10%;
  - 85% at most.
  At night, bow-on and with only the sail showing, at the limit of visibility, the AI takes you for something else
  almost every time.

## 5. To try it

- **Library I13 “Silhouettes in the Strait”, I14 “Levanter”, I15 “Running Lights”:** visual recognition, by day, in
  fog and at night with navigation lights.
- **Sandbox:** an Alfa and a Victor III at 10 km, first at 8 knots and 150 m, then at 20 knots. Watch when the blades
  show up in DEMON and how long the sonar operator takes to go from POSSUB to the class.
