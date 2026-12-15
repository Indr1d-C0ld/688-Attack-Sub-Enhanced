# 8. The enemy

The enemy in the Enhanced does not know where you are: it searches for you. It listens with the same sonar equation
you use, looks through the periscope and with radar, calls in aircraft, shoots, lays mines. This chapter describes its
weapons and its habits. The models are in Volume 2 (Part E).

## 8.1 The AI

AI units follow the mission's orders (the scripts of the originals, the editor's rules), but everything they perceive
goes through the same models as the player's.

**What they know.** An enemy sonar hears you if the sonar equation allows it: your noise, the range, the layer, the
sea. A radar sees you if your periscope head or a mast is out of the water and its antenna is sweeping your way. A lookout sees you if the
feather is visible. One of your transmissions can give you away. A ping of yours reveals you to anyone listening. With
passive listening alone an AI unit has your bearing; it works out your position over time, if it holds you long enough.

**What they see.** AI lookouts and periscopes use the same visual model of your exposed head (periscope and masts), with the sea and the light (ch.
4). At night they recognize ships by their lights and silhouettes, and the Moon extends their range. The AI also
estimates the angle on the bow as you do, with more error at night and near the bow or the stern, and feeds it to its
TMA.

**How they move.** AI ships and submarines know the bottom: they plan their routes around shoals, slow down to turn,
keep their clearance. Submarines use the same dynamics as your boat. With uncertain navigation (ch. 5) the AI also gets
its own position wrong and corrects it with its own fixes. Mines its sonar has seen it steers around, at 300 m. Under
the ice pack a diesel boat looks for open water to recharge (ch. 9).

**Their habits:**
- AI submarines raise the periscope every few minutes, for short looks; the Soviets raise the radar warning receiver
  first. You can see them, if your periscope is up;
- radars follow the emission control policy: silent, navigation, search, engagement. They go to engagement when they
  see something, and step back down after twenty minutes of calm (ch. 4);
- Soviet submarines do the **Crazy Ivan**: every half hour to two hours, and shortly after a turn, they swing 120-180°
  to listen in their baffles. If you are trailing them too closely, they find you dead ahead;
- ships with a variable depth sonar (VDS) or a towed array stream them on their own, take the fish below the layer
  and hunt by sprint and drift;
- a submarine, of either side, can trail another one closely, right astern in its blind cone, a few hundred meters
  back. It follows what it hears, with a lag: a sharp turn by the trailed boat can lead to a collision, as with the
  Tautog and the K-108 in 1970;
- a Soviet nuclear submarine with a torpedo on its tail launches the MG-74 mobile decoy;
- a Victor III holding a distant contact without a good enough solution for its torpedoes can launch a Vodopad, which
  drops a torpedo by parachute near the target;
- in peacetime whoever holds you trails you, a ship at 3.5 km and a submarine at 1-6 km, and every so often the ship
  pings you to let you know it has you; an AI submarine that you ping at close range moves away (Volume 4, T10);
- a ship that has been hit does its damage control, withdraws, calls for help or is abandoned (ch. 7).

**Their weapons**, when the rules of engagement release them (§8.6):
- **ships' ASW torpedoes:** the Perry and the Type 22 have Mk 46s in 324 mm tubes, out to 7 km. Spruance, Kidd,
  Ticonderoga and Knox have ASROC with the Mk 46, out to 9 km. The Soviet ships (Krivak II, Kara, Kirov, Slava,
  Udaloy) have the SET-65 from 533 mm tubes, out to 8 km. One weapon at a time: after each outcome the ship waits a
  minute and a half and regains contact. They do not fire at a boat on the surface: the seeker searches below, and
  that leaves the guns (§8.3);
- **the response to your launch:** a launch can be heard within 20 km. A submerged enemy submarine, one time in two,
  gets your bearing: it evades, launches its decoys and, if it is weapons free, fires a torpedo at you down that
  bearing;
- **the embarked helicopter:** beyond the range of its tubes the ship launches its ASW helicopter, within 60 km;
- **anti-ship missiles:** ships, the Oscar and the Charlie II, and Western SSNs with Harpoon fire at a surface target
  they have classified. Never at a neutral or at what they believe is a merchant, and never if there is a neutral or
  unknown contact in the seeker's area.

**Enemy difficulty** (K in mission selection): easy, normal, realistic, perceived threat. It changes the aircrews, the
readiness of the guns and how much the enemy sees.

## 8.2 Air ASW

Helicopters and patrol aircraft are a submarine's most dangerous enemy: fast, out of reach of its weapons, with
sensors it does not hear coming.

| Platform | Navy | Sensors | Weapons |
|---|---|---|---|
| SH-60B Seahawk | US | sonobuoys, MAD | Mk 46 torpedoes |
| SH-3H Sea King, SH-60F | US | dipping sonar, sonobuoys | Mk 46 |
| P-3C Orion, S-3 Viking | US | sonobuoys, MAD, radar | Mk 46 |
| Ka-25, Ka-27 | USSR | dipping sonar or MAD, buoys | torpedoes or depth charges |
| Il-38, Tu-142, Be-12 | USSR | buoys, MAD, radar | torpedoes, ASW bombs |
| SH-2F Seasprite | US | sonobuoys, MAD | Mk 46 |
| Lynx HAS.3 | UK | MAD, radar (the ship gives it the contact) | Sting Ray |
| Hkp 4 | Sweden | dipping sonar | Tp 42 |

**How they hunt.** An aircraft arrives over an area (a SOSUS datum, a ship that has been hit, a contact handed over by
a ship), lays a sonobuoy pattern (barrier, circle, wedge, trap…), listens, closes in with active buoys, confirms with
MAD by passing over you, and attacks. A helicopter with a dipping sonar comes to a hover, lowers the transducer,
listens, transmits, reels it back in and jumps to the next point.

![A Ka-27 hovering with its sonar lowered](../figure/elicottero_sonar_calato.png)

*A Ka-27 hovering at 1.4 km, seen through the Type 2 at 6 power: above the sea the rotor disk and the cabin, below it
the dipping sonar cable entering the water (test scene PROVA_T4_ELICOTTERO).*

**What you see and hear from the boat:**
- through the periscope: the hovering helicopter with the ring of spray beneath it, the cable entering the water, the
  MAD bird hanging below, buoys coming down under parachutes and the dye patch, lights at night (off when hunting),
  smoke or flare markers;
- on sonar: the splashes of the buoys, the pings of the dipping sonar and of active buoys, the noise of the rotors when
  they pass right overhead, torpedoes entering the water;
- on ESM: the aircraft's radars;
- crew messages: aircraft overflight, buoy nearby, dipping sonar ping, marker sighted.

**Their ping gives them away before it finds you.** In deep water the dipping sonar's ping can be intercepted seven to
ten times farther away than its echo can detect you.

**Weather.** Some Soviet buoys are useless in rough seas: RGB-NM and NM-1 above sea state 3, RGB-75 and RGB-25 above
sea state 2 (the RGB-1, 2, 15 and 55A have no limit); the dipping sonar is not lowered above sea state 5 or with
lightning nearby; MAD loses range in heavy seas; air-dropped torpedoes fail more often on entering rough water (ch. 9).

**MAD** sees the boat's steel within a few hundred meters, at any depth and even sitting on the bottom.

**Aircraft and helicopters cannot be shot down:** no weapon, yours or the friendly ships', hits them (Volume 2, E5
§7). Against them the only thing that counts is not getting found.

In peacetime and in a crisis aircraft do not drop weapons: a SUS (an explosive signal) or a report. A neutral aircraft
(the side of the coastal country, like the Norwegian Orion or the Swedish Hkp 4 in their own waters) hunts and
watches, but never fires.

## 8.3 Gunfire

Ships with guns fire at the boat, if they see it and if the situation allows.

- **When:** only in war, against the boat on the surface or against a periscope or mast seen within 2-5 km by a ship
  already on alert. In peacetime and in a crisis only warning shots, never on target.
- **Submerged you are safe:** a shell does not reach 3 m below the surface. At periscope depth only the periscope
  heads, the masts and the top of the sail are at risk.
- **The weapons are not all alike:** the American Phalanx of 1989 does not fire at surface targets; the Soviet AK-630
  does, within about 2 km. The Alfa runs the greater risk.
- **What happens:** you see the muzzle flashes and the water columns of the rounds, and star shells at night; you hear
  the bursts aboard and on sonar; the water from the columns wets the periscope window. A hit on the periscope blinds
  it or cracks its window; splinters damage the head; hits on the sail and the masts damage them; on the surface the
  hull is damaged; a hit at the bow or stern, outside the pressure hull, can rip open a ballast tank, which no longer
  holds air and floods (ch. 7). The crosses of the fall of shot appear on the chart.
- **The response:** emergency dive (Ctrl+D). The gun punishes a periscope left up too long near an escort and a boat
  caught on the surface: it is not the normal way to sink a submarine.

**Territorial waters.** If the mission declares them, entering another country's waters in peacetime brings warning
shots if you are seen and, if the boat has been localized, warning charges: two every two minutes, closer and closer.
In the debriefing it counts as a violation, and getting caught inside is a diplomatic incident (ch. 10).

**Ship against ship.** In the missions that provide for it, in war, ships fire at each other. The battle can be heard
on sonar even at 40 km.

## 8.4 Enemy mines

Missions can have minefields already laid, and AI minelayers lay mines during the game. Mines do not tell friend from
foe. The 688's BQS-15 finds them ahead, if it is on (ch. 3), at the price of being heard.

## 8.5 Collisions

During Cold War trailing operations submarines collided often. In the Enhanced the hulls have their true dimensions,
sail included, and they can touch: submarine against submarine, ship against submarine.

- **The impact** depends on the energy: masses, speeds, angle. A glancing blow scrapes, a head-on one crumples and
  tears. Sail, rudders, screws, towed array and sonar dome are damaged first. A ship passing astern can
  snag your towed array.
- **You hear it:** aboard, a crash and the screech of the hull; an impact between other units reaches you through the
  water, fainter the farther away it is; at sea the blow can be heard for kilometers. After an impact each knows about
  the other.
- **You see it:** through the periscope the view tilts with the roll from the impact and comes back level in ten
  seconds or so.
- **Near misses** (within 200 m between submerged units, within 500 m at periscope depth under a ship) go on the
  record.
- **Surfacing under a ship** is the best-known risk: see the emergency dive and the safe depth (ch. 2).

**Warnings before the impact:** sonar reports a contact on a constant bearing that is closing (“Sonar: contact on
constant bearing, closing”), and the crew sounds the collision alarm when it is very close. The details are in Volume
2, chapter E3.

**Planned:** the consequences for the career and the political incident in peacetime, fishing nets on the hull (for
the array they are already there, ch. 3).

## 8.6 Interactions between AI units

The AI follows the same rules as the player among its own units too: a friendly submarine detected, an enemy ASW group
hunting it, an ally attacking on its own, all according to the situation (peace, crisis, war), the doctrines of the
two sides and the 1972 INCSEA agreement. The player can watch them, through the periscope and on sonar, and the
sandbox (ch. 12) shows them as a spectator. Ships also fire at exposed AI submarines, and the AI works out position
from bearings alone with a TMA of its own.

Some rules you notice at sea:
- ships, aircraft and helicopters do not launch ASW weapons inside a friendly submarine's operating area, yours
  included once the radio has declared it, except on a classified contact or in the hurry right after an enemy attack;
- in peacetime and in a crisis an ASW aircraft does not go below 500 feet near a ship of the other side (INCSEA): you
  see it climb;
- a mission FLASH message to your side also puts friendly units on alert.
