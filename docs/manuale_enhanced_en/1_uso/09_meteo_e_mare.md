# 9. Weather and sea

Weather changes the hunt: in heavy seas everyone hears worse, helicopters stay on deck, the periscope drowns in the
waves. In the Enhanced the weather is the real weather of the theater and the season, and it changes during the
mission.

## 9.1 Theater weather

In mission selection, W chooses the weather:
- **fixed**: sea state 3, clear skies, as in the early versions;
- **theater and season**: realistic weather.

Realistic weather is calibrated on ERA5 reanalysis data for each theater and month. An hour-by-hour generator runs the
weather regimes through (highs, fronts, gales), with the wind, a sea that builds with the wind and calms down afterward,
swell, clouds, rain and snow, fog, ice. Rare events (thunderstorms, the “polar lows” of the north) arrive in their
months. The same seed gives the same weather.

The briefing shows the forecast weather. Editor missions and quick missions can fix it.

## 9.2 Sea state and its effects

![The sea at state 2, 5 and 7 through the periscope](../figure/mare_2_5_7.png)

*The same sea through the Type 2 at 1.5 power: at state 2 with a 0.5 m significant wave height, at state 5 with 3 m, at state 7 with 7 m
and visibility down to 6 km (`anteprima_periscopio mare_2`, `mare_5`, `mare_7`).*

Sea state runs from 0 (calm) to 9 on the Douglas scale, from the significant wave height. Wind is measured on the
Beaufort scale.

| Affects | What changes |
|---|---|
| **Sonar** | sea noise rises with the wind; near the surface, from sea state 5, hull sonars and buoys hear up to 10 dB worse, towed arrays up to 6. Rain adds noise |
| **Periscope** | waves wash over the window (almost never at sea state 3, often at sea state 6), spray, periscope depth harder to hold. In heavy seas the sail can broach |
| **Radar and ESM** | in heavy seas radars have a harder time seeing a periscope head among the waves; rain degrades X band |
| **Visual** | fog, haze, rain and snow cut visibility for everyone, enemy lookouts included |
| **Air ASW** | some Soviet buoys are useless in rough seas (RGB-NM and NM-1 above sea state 3, RGB-75 and RGB-25 above sea state 2), no dipping sonar above sea state 5 or with lightning nearby, MAD worse, air-dropped torpedoes that fail on water entry |
| **Ships** | small ships slow down in head seas |
| **Radio** | thunderstorms bring static on HF |

**When the sail broaches.** At periscope depth in heavy seas, a wave trough can uncover the sail: for a few seconds the
boat is visible to radar as if it were on the surface. The crew warns you.

## 9.3 What you see and hear

- **Through the periscope:** rough seas with real waves and foam on the crests; clouds driven by the wind, curtains of
  rain under thunderstorms; haze toward the horizon; low fog; rain and snow; lightning, with the bolt visible up close
  and the flash behind the clouds far off. Ships roll and pitch with the sea, and bury their bows in the spray.
  Hovering helicopters fight the wind.
- **On sonar:** lightning striking the sea is heard as a bang, out to sixty kilometers or so: a false alarm.
- **Aboard:** from sea state 4, seas slamming against the hull, on the surface and at periscope depth; thunder, on the
  surface only.
- **In the radio room:** the crackle of distant thunderstorms and the crash of nearby ones.
- **On the chart:** wind and sea near the boat, the weather bulletin farther out, thunderstorm cells when the head is out of
  the water, the ice, lightning strikes heard on sonar.

## 9.4 Day, night and astronomy

The sun rises and sets as it does at that place on that day, by the astronomical algorithm: the date and time of the
mission decide the light. From nautical twilight to full day, sea and sky brighten and shift color. Overcast takes
light away.

At night:
- the naked eye sees little: periscope heads and feathers are much harder to spot, for the enemy too;
- image intensifiers, low-light television and thermal imagers give back part of your sight (ch. 4);
- ships turn their lights on; aircraft on the hunt turn theirs off;
- ships use star shells to fire (ch. 8);
- the 688's control room switches to red lighting (ch. 2).

## 9.5 Under the ice

![In a polynya in the pack](../figure/ghiaccio_polynya.png)

*The Type 2 at 1.5 power in a polynya in the pack: the floes, the pressure ridges and the leads
(`anteprima_periscopio ghiaccio_polynya`).*

In winter, in the Barents and the Okhotsk, the sea can be covered by the ice pack. Under the ice:
- **no periscope, no masts:** under the pack they do not go up (message 489). Radio comes through on ELF only, with
  short bell-ringer messages; the floating wire does not receive VLF;
- **you surface only where you can:** in open water, meaning polynyas and leads (message 488 when there is one above
  you), or in nilas, thin new ice that the 688 can break through. The polynyas you have seen drift with the pack, up to
  one knot: a polynya from an hour ago is no longer there;
- **the ceiling has keels:** ridges that reach down 4 m on average, rarely more than 10, at most 20 (50 in multiyear
  pack above 80° latitude). With the BQS-15 on, they show up ahead and the crew warns you: low or descending canopy
  (486), keel ahead (487), too fast (484). A keel that catches the sail is a collision, with damage, and the boat stays
  under with little speed;
- **sonar hears differently:** the pack creaks, ridges make noise around 100 Hz, and in the cold the cracks around
  2 kHz; high frequencies do better than in open sea. The active ping takes ridges for stationary targets, and
  torpedo seekers near the canopy get fooled;
- **any fix** that needs an antenna cannot be taken: bathymetric navigation is all that is left, and the position
  error grows.

The bottom page (Ctrl+H) shows the canopy under the ice (chapter 5). The full model is in Volume 2, chapter E11; the
tactics are in Volume 4, T11.

## 9.6 Weather by radio

Command transmits weather bulletins at 00, 06, 12 and 18 UTC, with forecasts at 12 and 24 hours. When the forecast
sees a gale within 24 hours, a gale warning comes in, with PRIORITY precedence. On the Soviet side these are the
“meteosvodka” and the “shtormovoe preduprezhdenie” of the fleet's hydrometeorological service. If you don't listen to
the radio, you miss them (ch. 4).

Forecasts carry the errors of 1989 forecasts: the further ahead they look, the more they miss, and they do not see
thunderstorms.

You can also **request a forecast** by transmitting (at Radio, type “forecast” with key 6, then 7): it arrives in the
next broadcast cycle, but the transmission can be intercepted like any other (ch. 4).
