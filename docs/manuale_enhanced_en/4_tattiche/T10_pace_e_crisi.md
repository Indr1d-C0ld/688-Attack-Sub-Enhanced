# T10. Peace and crisis

*Authors: runtime (AI behavior, §1.A and §4) and kit (sight, lights, territorial waters, the scene;
editor). Review of 03/11/2026. Status: complete draft. The numbers come from the code (`missione_reazioni.cpp`) and
from Volume 2 (C9, E6, F2).*

In peace and in crisis there's no war, but the trade is the same: see without being seen. What changes is the price of a
mistake. A torpedo on the wrong target, an entry into another state's waters, a periscope sighted near the coast all
become an incident, and the debriefing counts it.

## 1. Rules of thumb

### A. Trailing and being trailed, the ROE, who fires when

1. **In peacetime whoever hears you follows you, not shoots you.** A warship or an AI submarine that holds a solid track
   on you, heard within the last minute, trails you:
   - a ship at 3.5 km;
   - a submarine at 6 km with its towed array, at 1.2 km without.
   If it's beyond one and a half times that range, it comes on at your speed plus 5 knots. With a bearing only, it heads
   toward you at 10 knots until TMA or a ping gives it your position. Ballistic missile submarines, carriers,
   auxiliaries, the Iowa, ships without active sonar and neutrals don't trail. To shake it you have to break the track:
   one minute out of its hearing is enough for it to stop following you, until it hears you again.
2. **The “I hold you” ping isn't an attack.** The ship trailing you pings once a minute, with a probability that rises
   with its alert level: 0.05 at A0, 0.7 at A3. It tells you you're being held, and meanwhile it gives you its position.
3. **INCSEA applies between ships, not to you.** Two ships of different sides outside a war don't close within 1,000
   yards (914 m): the AI ship turns away and opens 3 km at 8 knots or more. ASW aircraft don't go below 500 feet within a
   mile of a ship of the other side. For a submerged submarine the agreement doesn't exist: nobody gets out of your way.
4. **Outside a war the AI doesn't fire first.** In peace and in crisis the AI doesn't use its weapons. In a crisis, a
   launch, a hit, or an artillery salvo that hits, by one side on the other, takes that pair to war, and from then on
   weapons are free on both sides. A warning salvo doesn't count. So in a crisis the first shot decides the war: if you
   fire it, every enemy unit becomes free to engage you. The AI never fires on a neutral, unless it's at war with it, or
   at alert A3 against an unclassified contact: there it decides once per pair, with P 0.3.
5. **Warnings come before the shells.** In a crisis, and in peacetime inside the territorial waters of the country
   defending them, ships fire warning shots: three rounds 300-500 m off to the side, then a 2-minute pause. In
   territorial waters, with the boat submerged and localized within 3 km, two warning charges drop every 2 minutes,
   500-1,000 m from the estimate, and 200-400 m after 20 minutes inside. They do no damage, but they mean you've been
   found: for the debriefing it's the incident of rule 12 below.
6. **Detected, the force wakes up.** A POSSUB raises the formation one level, to A2 at most. A PROBSUB raises it as far
   as A3, and the rest of the force goes up on the FLASH, 5-10 minutes later for NATO and 7.5-15 for the Pact. In
   peacetime nobody reacts: there's only the trailing. In a crisis the nearest ASW ship holds you down, going active
   every 30 s, for a quarter of an hour; friendly submarines cover with P 0.5; ASW aircraft within 60 km receive a datum.
   If you attack, the ASW ships go to the datum and the others open out. The alert drops one level every 45 minutes
   without events, never below A1 in a crisis.
7. **An AI submarine you ping moves away.** In peacetime, an AI submarine that hears a hostile ping within 2 nautical
   miles leaves with P 0.7: 10 km in the opposite direction, at 12 knots at most, for 10 minutes. The ping also raises
   its force's alert level. A single ping can be enough to clear a passage, but from that moment the force knows you're
   there.

### B. Seeing, identifying, staying out

8. **Identify before you decide.** The sonar operator gives one class, the recognition book another: the ROE read the
   one you declare with IDENTIFY (Volume 1, §4.3). If you hit a misidentified neutral, the mistake is yours, and the
   debriefing compares the two classes. When in doubt, look: masthead height, silhouette, weapons, distinguishing marks.
9. **Angle on the bow goes into the TMA.** At the periscope the AOB, in 10° steps, becomes a course observation (Z, X,
   then Space), at ±10° at 6× and ±15° at 1.5×. It checks the solution's course for you; range, on a single leg, comes
   only with four looks (T5, rule 9). Near bow-on and stern-on the silhouette deceives: it can be mirrored (C9 §2.16).
10. **At night, read the lights.** Ships show the lights the rules require:
   - green to starboard, red to port, white astern;
   - one or two white masthead lights, the higher one aft, which give the course by their alignment;
   - at anchor, one all-round white;
   - fishing, green or red over white (green for trawling, red for purse seining): watch out for nets;
   - restricted in ability to maneuver, red, white, red.
   In wartime warships and submarines run darkened: a ship without lights on a peacetime night is information. With
   lights, the AI's AOB errs less (×1.5 on sigma instead of ×2), and so does yours.
11. **At night you're harder to see.** The scope is seen at 135 m with the naked eye and at 770 m with an image
   intensifier, against 3.9 km by day (Type 18 at 3 knots, C9 §2.8). Night is the time to look long, not to run fast:
   the feather shows even in the dark to thermal sensors.
12. **Territorial waters.** The mission declares them, in peace and in crisis (F2). Each entry takes 30 off orders;
   being detected inside (sighted, a fix, a ping, a ship's warning or fire) is a diplomatic incident: −150 on
   violations, and a reprimand or censure with promotions blocked. In special operations going in is the order, and
   detection costs −75. In wartime they don't count.
13. **Near the coast you're more exposed.** Patrol ships look for you right there, and shallow water forces you close to
   the surface (T11). Keep the scope up only a few seconds and your speed under 6 knots.

## 2. The why

- The recognition book, IDENTIFY, AOB and navigation lights: Volume 2, C9 §2.16-2.17; Volume 1, §4.3.
- The scope by eye, the sea and the night: C9 §2.8.
- Territorial waters, the ROE and the debriefing: F2 §2.1, F1.
- The AI: E6 §2.6 (alert), §2.7 (situation and ROE), §2.10 (reactions), §2.11 (trailing and INCSEA).
- Warning shots and warning charges: E4 §2.6-2.7. Direction finding on transmissions: C11.

## 3. The numbers

| What | How much |
|---|---|
| Entry into territorial waters | −30 on orders, for each entry |
| Detected inside (peace or crisis) | −150 on violations, reprimand or censure, promotions blocked |
| Detected inside (special operation) | −75, no reprimand |
| Neutral hit | −150 on violations; friendly −200; firing without orders −100 |
| Type 18 scope at 3 kn, by day / at night by eye / with the intensifier | 3.9 km / 135 m / 770 m |
| Trailing: ship / submarine with towed array / without | 3.5 km / 6 km / 1.2 km |
| “I hold you” ping, once a minute, from A0 to A3 | P 0.05 / 0.2 / 0.4 / 0.7 |
| INCSEA: ships / aircraft | 914 m (1,000 yards) / 500 feet within a mile |
| Formation reaction | after 30-120 s (aircraft to ship 60-180 s) |
| FLASH to the rest of the force | 300-600 s NATO, 450-900 s Pact; lost with P 0.05 |
| Alert decay | one level every 45 minutes without events |
| Warning shots | 3 rounds 300-500 m off to the side, then a 120 s pause |
| AI submarine pinged within 2 nm, in peacetime | leaves with P 0.7: 10 km at 12 kn, for 10 minutes |

## 4. How the AI sees you

The AI detects you with the same sensors and the same rules you use (E6 §2.2, the symmetry). It doesn't know the truth:
it knows what it hears, sees and is told.
- **Sonar.** It hears you with everyone's acoustic model, and its sonar operator is the same as your crew's: first the
  track, then the category, then the class. A POSSUB or a PROBSUB on you raises its alert level. It hears your hull
  transients too (hatches, tools, launches). Rigged for quiet or at battle stations, you make a quarter of them.
- **The ping.** Yours gives it your position: it intercepts it with a bearing, and its force's alert goes up. Its ping
  gives it your position and depth.
- **The scope and the masts.** The AI's lookouts and periscopes see your scope by the rules of C9 §2.8; an AI periscope
  looks for 10 s every 3-12 minutes. Radar sees masts and scopes: per sweep with P 0.3 if not alerted, 0.7 if it has a
  contact, 0.9 if it has your position. A sighted mast is an alert event; in peacetime it brings at most heightened
  vigilance (A1).
- **Emissions.** Your radar, when it's on, is heard by the ESM of ships, aircraft and exposed submarines. A transmission
  of yours is located by enemy ships' and aircraft's direction finding within 50 km (C11).
- **The force's radio.** Whoever detects you tells the formation within 1-2 minutes and the rest of the force by FLASH.
  A submarine learns it from the broadcast, when it comes up. The reported position carries the sender's error.
- **The limits.** With passive alone the AI has a bearing: position comes from TMA, with legs, or from a ping. With a
  towed array it doesn't know which side you're on until it turns 30°. And it believes the side its sonar operator gives
  it: a submarine taken for a merchant ship doesn't alarm it.

## 5. A scene to try it

- **At night, in peacetime:** a quick mission with the 688 near a traffic lane, with the fishing boats. Recognize the
  ships at the periscope by their lights, identify a warship with the recognition book and send the AOB to the TMA.
  Then check in the debriefing whether your class matched the sonar operator's.
- **Territorial waters:** a peacetime mission with another state's waters on the chart. Go in to follow a target and
  let yourself be seen at the periscope: look in the debriefing at what it costs.
