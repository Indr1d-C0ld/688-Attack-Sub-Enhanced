# E8. Day, Night and Sky

*Author: kit. Review of 29/10/2026 (the mission's light responds to overcast and follows `--lat` and `--lon`). Status:
reviewed (editor: kit).*

## 1. What it is for

It decides how much light there is: for the view's palette (the sky and the sea darkening at sunset), for what the
lookouts and periscopes see (chapter C9), for the control room's red lighting, for the stars of the celestial fix
(chapter C12). The sun is where it should be for that place, that day and that time.

## 2. The model

### 2.1 The Sun

`nucleo/sole.hpp`, `elevazione_sole(data e ora UTC, latitudine, longitudine)`: NOAA's simplified algorithm (equation
of time and declination with the Spencer series), with an error of a few tenths of a degree.

The location:
- Enhanced missions: the mission center (`posa.centro`), that is, the center of the theater's georeferenced
  bathymetry;
- Quick Missions and the editor: the center of the scenario;
- `--lat` and `--lon` from the command line replace the location, for the view and for the mission
  (`Missione::luogo_del_sole`): they move the Sun, not the geography;
- with none of these (the Classic): 61.5° N, 7° W, at the Faeroe Islands.

The date and time:
- the Enhanced's original missions start from the date and time of their orders (`data = { giorno, mese, anno, ora_utc }`
  in the radio room file). TORPEX starts on 14 March 1989 at 10Z;
- quick, editor and library scenarios have their own;
- `--data AAAA-MM-GG` and `--ora HH.hh` take precedence;
- with none of these: 15 October 1989 at 9 UTC.

### 2.2 Ambient light

```
t    = clamp((e + 12) / 22, 0, 1)
luce = t² (3 − 2t)
```

with `e` the Sun's elevation in degrees (`luce_ambiente`). It is zero from nautical twilight (−12°) down, one from
full daylight (+10°) up, with a smooth blend in between. A light of 0.2, the “night” threshold of §2.5, corresponds to
a Sun about 5.7° below the horizon.

Overcast takes light away from the view (`cielo::luce_sotto_le_nubi`, only with the Enhanced weather):

```
luce' = luce · clamp(1 − 0.45 · n^1.5 − 0.3 · T, 0.2, 1)
```

- `n`: cloud cover, from 0 (clear) to 1 (overcast);
- `T`: thunderstorm, from 0 to 1.

Full overcast with a thunderstorm leaves a quarter of the light; overcast alone 55%.

**Illumination rounds and lightning.** Illumination rounds from gunnery (chapter E4) add light on the sea where the
periscope is looking. Lightning brightens the view's palette (`Palette::schiarita`):
- each stroke lasts 30 ms, one every 57 ms; each following stroke is worth 70% of the one before;
- a lightning flash has 1 stroke in 30% of cases, otherwise 2 or more, 3.67 on average (`data/motore/meteo.toml`);
- the flash is full at night and a quarter by day (factor 1 − 0.75 · light), and fades with distance.

### 2.3 The view's palette

Every scene has its own 256-color palette, the original's day palette (DAY.PAL). Light acts only on the view's
indices (sky, sea, sprite grays, `INDICI_VISTA`): they darken and shift toward blue from day to night
(`Palette::illuminata`). The interface indices stay fixed.

The Enhanced interiors have their own compartment lighting (`grafica/tema_stazioni.hpp`, chapter E9):
- white by day;
- red at night on the 688, with the light below that of a Sun at −6° (about 0.18);
- blue in the 688's sonar room.

Lamps and phosphors do not change with the light.

### 2.4 Night for the observer

The periscope model (chapter C9, `fattore_notte` in `nucleo/src/periscopi.cpp`) scales the visual range according to
the light and the sensor. With light below 0.1, this fraction of the daytime range remains at night; between 0.1 and
0.7 it moves linearly to daytime:

| Sensor | Clear night | Overcast night |
|---|---|---|
| eye | 5% | 2% |
| image intensifier | 30% | 10% |
| low-light TV | 25% | 8% |
| thermal imager | 60% | 60% |

Cloud cover counts linearly between clear and 8 oktas; the thermal imager is not affected by clouds.

ASW aircraft switch on their anti-collision and navigation lights, and switch them off while hunting in wartime
(`nucleo/src/asw_aereo.cpp`, chapter E5).

### 2.5 Light in the mission

The mission (`Missione::luce_periscopi`) recomputes the light from the Sun every 60 s at its location, date and time.
Overcast reduces it: `luce · (1 − 0.5 · n)`, with `n` the cloud cover in oktas divided by 8 above the boat
(**ESTIMATE**). Under an overcast sky daylight is halved; at night, at zero light, nothing changes. It is “night”
below 0.2: an overcast twilight reaches night sooner. It is used by:
- the player's and the AI's periscopes (§2.4);
- the periscope of an AI submarine, which sees ships out to 15 km by day and 3 km at night;
- gunnery (chapter E4): ships see the periscope feather within 1 km by day and 300 m at night, and at night they fire
  illumination rounds over the target;
- the celestial fix, which requires night or twilight and a sky with at most 3 oktas of cloud (chapter C12).

Without the periscope model (the Classic) the mission's light is always 1, full daylight.

The app keeps its own light for the game effects: the Soviet OMAB marker is the flare (OMAB-25-8N) at night, below
0.3, and the fluorescein patch by day.

### 2.6 The Moon

`nucleo/sagoma_notte` (`cielo_notte`, `posizione_luna`) gives the night sky (`CieloNotte`) from the date, the location
and the clouds:
- the illuminance on the sea in lux;
- if the Moon is up, its elevation and azimuth;
- the illuminated fraction and the angle of the bright limb: 0 at the top, toward the zenith, and 90 to the right
  for someone looking at the Moon.

Without a date there is no Moon. It is used by the AI and the lookouts, for the range of silhouettes, and by the
periscope view. The view takes its light from it: the maximum between the equivalent twilight and an eye adaptation
from 0.003 to 0.25 lux, mapped to 0-0.22. It then draws the disc with its crescent or its gibbous shape and the
glitter path on the sea (chapter C9 §2.13): what is seen matches what the AI sees.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Position of the Sun | NOAA simplified algorithm | high (a few tenths of a degree) |
| Light from nautical twilight to day | game estimate | **ESTIMATE** |
| Cloud attenuation | game estimate | **ESTIMATE** |
| Lightning: stroke timings, strokes per flash | `cielo.hpp`, `meteo.toml` (dossier 21) | **ESTIMATE** |
| Visual ranges at night | dossier 20, dossier 21 §6.2 | **ESTIMATE** to be calibrated |
| Night threshold at 0.2, red lighting below −6° | game choices | — |
| Overcast halves the mission's light | game choice | **ESTIMATE** |

## 4. Classic and Enhanced

The day cycle applies to the view in both: the palette darkens according to the Sun. In the Classic the location and
date are the fallback ones (§2.1), unless `--data`, `--ora`, `--lat` and `--lon` are given. Exclusive to the Enhanced
are: the date of the orders and the theater center, overcast and lightning, illumination rounds, the periscopes'
night modes, the mission's light for the AI, gunnery and the celestial fix, the red and blue compartment lighting.

## 5. How it shows in the game

Volume 1, chapters 2 (shipboard lighting), 4 (periscopes at night) and 9 (day and night); chapter 5 §5.2 for the
celestial fix (the stars in the periscope, in the chart's Ctrl+O menu, “NEEDS TWILIGHT OR NIGHT” and
“OVERCAST” when it cannot be done).

## 6. Calibration and tests

- `test/prove_scena.cpp`: “Sun elevation”, “ambient light”, “lit palette: the view darkens, the interface does not”.
- `test/prove_meteo_grafica.cpp`: “light under the clouds: overcast darkens, weather off does not”; “lightning:
  white channel during the strokes, nothing between one stroke and the next, flash stronger at night”; “clouds:
  cover from clear to overcast, only on the sky, darker cumulonimbus”.
- `test/prove_periscopi.cpp` (`periscopi:`): “visual ranges by head, feather, sea, night and observer”; (`periscopi
  missione:`): “night and the light from the mission's sun”.
- `test/prove_navigazione.cpp` (`navigazione:`): “the conditions for fixes” (the celestial fix requires night and a
  clear sky).
- Previews: `melchior688 --ora HH.hh --data AAAA-MM-GG --lat GRADI --lon GRADI`, and `anteprima_meteo` (day, night,
  thunderstorm, fog).

## 7. Known limits and planned work

- Twilight does not tint the sky orange: the palette darkens and shifts toward blue.
- The original's night palette (NIGHT.PAL) is exported but the app does not use it: the Classic too darkens the day
  palette.

## 8. References

- Code: `nucleo/sole.hpp`, `nucleo/src/sole.cpp`, `grafica/cielo.hpp` and `grafica/src/cielo.cpp`
  (`luce_sotto_le_nubi`, `lampo`), `grafica/palette.hpp`, `grafica/tema_stazioni.hpp`, `nucleo/src/periscopi.cpp`
  (`fattore_notte`), `missioni/src/missione_periscopi.cpp` (`luce_periscopi`), `missioni/src/missione_artiglieria.cpp`,
  `missioni/src/missione_navigazione.cpp`, `app/main.cpp` (`componi`, the options), `app/scena_prova.cpp`
  (`tema_consolle`).
- Data: `data/motore/meteo.toml` (lightning), `data/motore/periscopi.toml`, the missions' radio room files
  (`data/missioni/radio/`, the date of the orders).
- Research: dossier 20 (periscopes), dossier 21 (weather).
- Volume 2: chapters C9, C12, E4, E5, E7, E9.
