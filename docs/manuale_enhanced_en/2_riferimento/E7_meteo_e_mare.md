# E7. Weather and Sea

*Author: kit, for the runtime. Review of 27/10/2026. Status: reviewed (runtime, 27/10/2026), editor: kit.*

## 1. What it is for

It decides the weather in the mission's theater and how it changes hour by hour: wind, waves, clouds, rain and snow,
fog, thunderstorms, ice. All the consequences come from a single physical state: sea noise on the sonar, the waves
washing over the periscope window, periscope depth that is hard to hold, the sail broaching, the radar that cannot see
a periscope head among the crests, the lookouts in the fog, the helicopters that cannot dip their sonar, the small
ships slowing down. Bad weather hides the boat and at the same time takes periscope depth away from it. Command
transmits weather bulletins and gale warnings, with the forecast errors of 1989.

## 2. The model

The code is in three parts:
- `nucleo/meteo.hpp` and `nucleo/src/meteo.cpp`: the generator (`Meteo`), piece M1 of `docs/15`. A pure, deterministic
  module: one random generator per process, so adding one does not change the others;
- `nucleo/onde.hpp`: the sea surface elevation at a point over time, for the periscope head and for the view;
- `missioni/src/missione_meteo.cpp`: the weather in the mission, the bulletins, the broaching sail, ship speed in a
  seaway (piece M2).

The data are in `data/motore/meteo.toml` (from `tools/pipeline/meteo.py`, the kit's piece M0): the `[generale]`
section with the physical constants, and for each of the seven theaters the ERA5 1981-1990 monthly climatology, the
seasons, the regimes, the rare events and the ERA5 points of the box. Every entry carries its source, its confidence
and the list of its estimates. The complete table is in Appendix G10.

### 2.1 The single scale

There is only one sea state for the whole game (dossier 21 §8 point 2): the Douglas class (WMO 3700) from the
significant wave height `Hs`, not from the wind. The wind has its own scale, Beaufort.

| Sea (Douglas) | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|---|
| Hs from (m) | — | above 0 | 0.1 | 0.5 | 1.25 | 2.5 | 4 | 6 | 9 | 14 |
| Hs at class center (m) | 0 | 0.05 | 0.3 | 0.875 | 1.875 | 3.25 | 5 | 7.5 | 11.5 | 14 |

```
Hs = √(Hs_vento² + Hs_swell²)        stato_mare = classe_douglas(Hs)
```

Beaufort from the limits in m/s 0.3, 1.6, 3.4, 5.5, 8, 10.8, 13.9, 17.2, 20.8, 24.5, 28.5, 32.7 (`beaufort`). The
thresholds are constants in `nucleo/src/meteo.cpp` (`classe_douglas`, `centro_douglas`, `beaufort`). The same ones
are in `meteo.toml [generale]` (`douglas_limiti_m`, `douglas_centri_m`, `beaufort_limiti_m_s`): the file loads them
but the code does not use them.

### 2.2 The generator

`Meteo` generates one state for each hour of the mission and interpolates it to the second (visibility on the
logarithm). The seed mixes theater, mission, date and game seed: the same game code gives the same weather again.
Hours are generated forward on demand, from the forecast too, and 200 of them are kept going back.

Every hour, in this order (dossier 21 §4):

1. **The synoptic regime.** A semi-Markov chain among the theater's regimes: for the North Atlantic anticyclonic,
   prefrontal, warm sector, cold front, postfrontal, blocked; for Gibraltar levante, poniente, vendaval, calm,
   cut-off; for Otranto clear bora and dark bora, scirocco, maestrale, calm, autumn thunderstorm; for Kunashir
   monsoon, explosive cyclone, foggy flow, calm. The duration is a gamma of shape 3 around the regime's duration, at
   least 2 hours (ESTIMATE). The next regime is chosen among its `prossimi`, with a jump to any regime in 10% of cases
   (ESTIMATE). The transition weights are calibrated at startup so that the time spent in each regime matches the
   season's share. The changeover from one regime to another lasts 3 hours (or the regime's onset).
2. **The wind.** A two-stage AR(1) process in Gaussian space, a fast one of 4 hours and a slow one with the measured
   persistence for the season (`tau_vento_h`), plus the regime's anomaly with weight 0.6 (`BETA_REGIME`). The value
   goes through the true distribution of the anomaly and then through the month's Weibull, with the tail calibrated
   on the force 7 and 8 hours in the data (ERA5 underestimates gales: `correzione_burrasche`). A weak diurnal cycle is
   added. The direction is the regime's (or the month's wind rose) plus a 6-hour AR(1) with σ = 25° (ESTIMATE).
3. **Rare events.** For each of the theater's events in its months, an hourly draw with the monthly rate divided by
   720 hours (× 1.5 in the peak month, × 0.9 in the others); one event at a time. Polar lows at the Faeroes and in the
   Barents, dense sea smoke in the Barents, force 10 storms at the Faeroes and in the Celtic Sea, medicanes and
   waterspouts in the Strait of Otranto, cut-off lows and waterspouts at Gibraltar, persistent fog, explosive cyclones
   and heavy freezing spray at Kunashir, summer thunderstorms in the Baltic. The event overlays the regime for its
   duration: with its ramp it raises wind and sea, and brings its own effects (snow, rain, clouds, pressure, fog).
4. **The waves.** The wind sea relaxes toward equilibrium (formulas from the Coastal Engineering Manual):

   ```
   Cd = 0.001 · (1.1 + 0.035 U)          u* = U · √Cd
   Hs_PM    = 0.22 · U² / g  · (10 / U)^0.4 above 10 m/s
   Hs_fetch = 0.0413 · u* · √(F / g)
   Hs_eq    = min(Hs_PM, Hs_fetch) · scala
   Hs(t+1h) = Hs_eq + (Hs(t) − Hs_eq) · e^(−1/τ)
   ```

   `U` is the wind in m/s, `F` the fetch in m of the sector it blows from (`fetch_km`, zero = unlimited), `g` = 9.81
   m/s². `τ` is 6 hours when the sea is building and at least 18 hours when it is subsiding (0.6 times the ERA5
   persistence of the sea). The peak period is `Tp = 5 √Hs`. Swell is a 48-hour lognormal AR(1) with σ = 0.3. The
   correction above 10 m/s comes from the median Hs per wind class (ESTIMATE): above that speed the sea does not have
   time to develop.
5. **Clouds and precipitation.** Clouds follow the regime with a 6-hour AR(1). Wet hours are a dry/wet chain with the
   regime's share and a persistence of 0.6 (ESTIMATE); intensity is gamma-distributed. Below 1 °C air temperature
   rain is snow; below 2 oktas of cloud it does not rain. The ceiling is 300 m with overcast and rain, 600 m with dry
   overcast, 1,200 m from 3 oktas, 3,000 m below that.
6. **Temperatures and pressure.** AR(1) of 72 hours for the air, 240 for the sea, 24 for pressure, around the month's
   values; air and pressure also with the regime's anomaly. The barometric tendency is that of the last 3 hours.
7. **Ice and freezing spray.** The month's ice fraction, at least 0.3 in the Baltic in February and March of the hard
   winters (1985, 1986, 1987). Ice damps the sea: Hs × (1 − ice). Freezing spray follows Overland:
   `PPR = U (Tf − Ta) / (1 + 0.3 (Tw − Tf))`, with Tf = −1.7 °C, in the classes 0.7, 2 and 4 cm/h.
   Where there is an ice fraction, the procedural ice-pack field (`nucleo/campo_ghiaccio`) turns it into a real pack:
   floes, polynyas, nilas and keels drifting with the wind (chapter E11).
8. **Fog and visibility.** Fog is advection fog, radiation fog (only between 22:00 and 9:00), precipitation fog, or
   sea smoke when the sea is at least 9 °C warmer than the air (a 5-50 m layer). It comes in the regimes that bring
   it, with wind up to 10 m/s; it persists or changes with probability 0.25 per hour (ESTIMATE). Visibility follows
   Koschmieder:

   ```
   V = 3.912 / σ        σ = σ_foschia + σ_pioggia + σ_neve + σ_spruzzi + σ_nebbia     [1/km]
   ```

   The background haze is the theater's for the season; rain adds 2.24 · C^0.75 with the water content `C = 0.072 ·
   R^0.88` (R in mm/h); spray from force 9; fog 3.912 divided by 100-400 m, thicker at night (× 1.2) and thinner in
   the afternoon (× 0.8). Visibility stays between a few meters and 60 km; in a polar low 1.5 km at most.
9. **Thunderstorm cells.** They form in the regimes with thunderstorms, according to the season's thunderstorm days
   (two cells per day, ESTIMATE), in a ±100 km box. They have a radius of 5-15 km, live 1-3 hours, produce 1-4
   flashes per minute and move with the wind at 0.6 times its speed (ESTIMATE).

At startup a short run of the generator calibrates the scale of the wind sea and the swell, so that the month's mean
Hs is the ERA5 one, and scales fog and wet hours to the shares in the data.

**Example.** Strait of Otranto, wind from the east at 15 m/s (force 7). In the open sea the equilibrium would be
Hs_PM = 0.22 · 225 / 9.81 · (10/15)^0.4 = 4.3 m, sea state 6. But from the east the fetch is 80 km: Cd = 0.0016,
u* = 0.60 m/s, Hs_fetch = 0.0413 · 0.60 · √(80,000 / 9.81) = 2.3 m, sea state 4. The short Adriatic sea wins over
the wind, before the theater scale and the swell.

### 2.3 The weather at a point

`Meteo::in(pos)` starts from the state at the center of the box and corrects it:
- **the ERA5 points** of the theater (4-5 per theater), weighted by `1 / (d² + 25)` (d in km): wind and Hs ratios to
  the center, temperature offset, ice (the higher of the month's value and the points');
- **the straits**: within 30 km of the theater center the wind is channeled by the theater's and the regime's factor
  (ESTIMATE);
- **the cells** above the point: lightning, showers up to 20 mm/h at the center, gusts, overcast with a 500 m
  ceiling, visibility reduced by rain;
- **the ice** at the point damps the sea only by the amount it exceeds the theater's ice, because the theater's state
  has already been damped by the generator. If the ice at the point is greater than the theater's, the Hs of the wind
  sea and of the swell are multiplied by (1 − ice at the point) / (1 − ice of the theater); otherwise they stay those
  of the theater. Example: theater 0.3, point 0.6: the theater's sea drops by 0.4 / 0.7 = 0.57. Overall the point has
  the ice-free sea times (1 − 0.6), applied only once.

In the mission (`Missione::passo_meteo`, every second) the weather is computed at the player's position
(`meteo_qui_`). Anyone listening far from the player uses the weather of a 5 km cell, updated every 10 s
(`meteo_ascolto`, `METEO_CELLA_M`, `METEO_CELLA_S`).

### 2.4 The theaters' climatology

Values at the central point, January and July (`meteo.toml [teatri.*.mesi]`, ERA5 1981-1990):

| Theater | Mean wind Jan / Jul (m/s) | Force 8 hours in January | Mean Hs Jan / Jul (m) | Sea Jan / Jul (°C) | Fog in July (hours with RH ≥ 97%) |
|---|---|---|---|---|---|
| Faeroes | 10.7 / 6.6 | 8.4% | 4.2 / 1.6 | 7.4 / 10.1 | 7.9% |
| Barents | 9.2 / 6.3 | 0.6% | 2.4 / 1.1 | 2.8 / 7.4 | 8.5% |
| Celtic Sea | 10.2 / 6.1 | 5.2% | 4.0 / 1.5 | 11.7 / 16.3 | 2.4% |
| Baltic | 9.2 / 6.4 | 1.0% | 1.5 / 0.7 | 3.1 / 16.2 | 0.4% |
| Gibraltar | 7.2 / 6.1 | 0.2% | 1.0 / 0.7 | 15.9 / 21.1 | 1.9% |
| Otranto | 6.8 / 5.4 | 0.6% | 0.9 / 0.5 | 14.5 / 24.3 | 0.9% |
| Kunashir | 9.5 / 5.2 | 1.4% | 2.3 / 0.8 | 1.1 / 10.5 | 33.4% |

Ice: in the Barents the pack lies outside the box (only bays and fjords); at Kunashir the pack covers the Okhotsk side
from February to mid-April, with tongues between the passages; in the Baltic only in hard winters. The other theaters
have no ice. Ocean swell (1-4 m at the Faeroes and in the Celtic Sea) keeps the sea above calm even in light winds; in
the Baltic and at Otranto swell is almost absent.

### 2.5 The waves at the head's position

`nucleo/onde.hpp` gives the sea surface elevation at a point over time, from `Hs` and the peak period: five components
around the peak (0.8, 0.9, 1, 1.15 and 1.35 times the peak frequency), with variance `(Hs/4)²`. It is the same for
the simulation and for the view. The periscope model uses it to decide whether a wave covers the window (§2.8).

### 2.6 Lightning

`Meteo::lampi(t0, t1)` gives the deterministic lightning flashes of an interval, from the live cells: for each minute
of a cell's life, a Poisson draw with its flashes per minute. A flash has 1 stroke in 30% of cases, otherwise 2 plus a
Poisson: on average 3.67 strokes per flash in all (`lampi_colpi_media`), 57 ms apart in the sonar transients
(`lampi_intervallo_ms`). 25% strike the sea (ESTIMATE). The same minute gives the same flashes however the interval is
requested.

In the mission, cloud-to-sea flashes within 40 km of the player become sonar transients (`transitori_lampo`, dossier
21 §6.2). Their level and shape are in chapter C3 §2.5.

### 2.7 The forecast and the bulletins

`Meteo::previsione(emessa, valida)` gives the bulletin issued at one time for a future time, with the 1989 errors
(dossier 21 §5.1, `[generale] previsione_*`):

| Horizon | 12 h | 24 h | 48 h | 72 h |
|---|---|---|---|---|
| error in frontal passage (σ, hours) | 2 | 4 | 10 | 18 |
| error in wind (σ, m/s) | 1.5 | 2.5 | 3.5 | 4.5 |
| error in Hs (σ, m) | 0.3 | 0.5 | 0.7 | 0.9 |

- The frontal error shifts the whole bulletin in time. From 48 hours up, one time in four the bulletin brings the
  weather forward by 6-12 hours: the gale arrives later than forecast (`previsione_burrasche_in_ritardo`).
- The forecast starts from the state without rare events: polar lows, jets, thunderstorms and waterspouts are never
  forecast. The other events are included if the theater marks them as predictable.
- Individual thunderstorms are not given: “showers possible.” Fog becomes “fog patches possible,” with visibility at
  least 1 km.
- The error is deterministic per bulletin: the same bulletin always says the same thing.

**Bulletins in the radio room** (dossier 21 §5.2-5.3; `Missione::bollettini_meteo`):
- at 00, 06, 12 and 18 UTC the WEAX (for the 688, from NAVEASTOCEANCEN) or the “meteosvodka” (метеосводка) of the
  fleet's hydrometeorological service for the Alfa: wind, force, sea and visibility at 12 and 24 hours, with the
  trend;
- visibility in words: good above 10 km, moderate above 4, poor above 1, fog below that;
- the trend: deteriorating with pressure falling more than 4 hPa or wind rising more than 3 m/s between 12 and 24
  hours, improving in the opposite case, otherwise steady;
- if the forecast at 6, 12, 18 or 24 hours sees wind from 34 knots, the GALE WARNING, from 48 knots the STORM
  WARNING; for the Alfa the “shtormovoe preduprezhdenie” (штормовое предупреждение). They carry PRIORITY precedence
  and are repeated only for a new gale;
- the forecast requested with a report of type “forecast” is queued half a broadcast cycle after the request, and the
  transmission can be intercepted (chapter C11).

Whoever does not listen to the radio misses them. With fixed weather there are no bulletins, and a requested forecast
gets no answer.

### 2.8 Effects on each system

The weather at the player's position (or at the listener's) enters every model that uses it:

| System | What counts | Where | Chapter |
|---|---|---|---|
| Ambient noise | wind (Wenz, Knudsen), rain, ice; with dynamic weather the sea from the true Hs | `Missione::ambiente_acustico` | C3 |
| Sensors near the surface | heavy seas on hull sonars, buoys and arrays | acoustics | C1, C3 |
| Propagation | the afternoon effect from wind and clouds, every 10 minutes | `passo_pomeriggio` | C2 |
| Lightning on sonar | cloud-to-sea transients within 40 km | `passo_meteo` | C3 |
| Periscope | waves over the window, depth-keeping error, shake, reduced view | `nucleo/periscopi` | C9 |
| Broaching sail | per-minute risk in heavy seas | `passo_meteo` | below |
| Radar | range against heads and masts by sea state, rain in X band | `nucleo/elettronica` | C10 |
| AI lookouts and periscopes | sea, visibility, fog, clouds at night | `nucleo/periscopi` | C9, E8 |
| Airborne ASW | buoys above their sea state, dip, MAD, air-launched torpedoes, thunderstorms | `missione_asw` | E5 |
| Ships | sustainable speed into a head sea | `velocita_col_mare` | below |
| Gunnery | accuracy with the sea, feather seen up to sea state 4 | `missione_artiglieria` | E4 |
| Navigation | celestial fix only with little cloud (up to 3 oktas) | `missione_navigazione` | C12 |
| Audio and radio | thunder, sea slaps on the hull, HF static | `nucleo/audio_meteo` | C8, C11 |

**The periscope in a seaway** (dossier 21 §7.3 and §8 points 8 and 11):
- the depth-keeping error is a 20 s AR(1) with σ = 0.4 times the 688's table: 0.3, 0.4, 0.5, 0.6, 1.5, 2.5, 4, 6 m
  from sea state 0 to 7 (`sigma_quota_m`). The 0.4 factor (the captain keeps the head high) comes from calibration
  M6: with the full table the head was covered 14% of the time at sea state 4 and 19% at sea state 5, against the
  dossier's 1-3% and 7-15%;
- the window is covered when the wave at that point exceeds the true height of the head minus the window;
- the sea shakes the head: the shake rises by 0.08 for each step above sea state 2 (ESTIMATE);
- the visual range on a head and on the feather is multiplied by 1.3, 1.3, 1, 0.8, 0.5, 0.3, 0.2, 0.1 from sea
  state 0 to 7 (ESTIMATE based on IAMSAR, `fattore_mare`), and does not exceed the meteorological visibility. In
  radiation fog the thermal imager sees up to 4 times as far as the eye, but not below 300 m.

**The broaching sail** (dossier 21 §7.3). At periscope depth (from the surface to 20 ft plus 1.5 m) the wave trough
can uncover the sail. The risk per
minute is 0.2% at sea state 4, 1% at sea state 5, 5% at sea state 6, 10% above. It applies in full below 4 knots or
in a beam sea (within 30° of the beam relative to the wind), otherwise one third of it (ESTIMATE). Broaching lasts
15 s: the boat is visible on radar as if surfaced, the sail enters the gunnery silhouette (chapter E4), and the crew
warns (message 408).

**Radar against heads and masts** (`r50_m`, dossier 21 §6.1). In a calm sea the range is better (× 1.3 at sea state
0, × 1.15 at sea state 1, relative to sea state 2); between 2 and 4 it follows the radar's data; from sea state 5 it
drops to zero. The code has a branch for radars designed for periscope detection, which would fall to 0.4, 0.2 and
0.1 of the range at sea state 2. It applies to those that keep at least 0.55 of their sea state 2 range at sea state
4: in the data, none, not even the APS-116 and APS-137 (chapter C10 §7). Rain attenuates from 4 GHz up, in X band
about 0.0101 · R^1.276 dB/km, counted twice for the outbound and return paths; its echo hides small heads
(ESTIMATE).

**Ships in a head sea** (dossier 21 §7.2, `velocita_col_mare`). From sea state 4 speed has a ceiling that depends on
length (130 m if the class does not give it), interpolated between:

| Length | 60 m | 130 m | 170 m | 250 m | 330 m |
|---|---|---|---|---|---|
| sea state 4 | 28 | 29 | 32 | 31 | 30 |
| sea state 5 | 18 | 25 | 28 | 30 | 30 |
| sea state 6 | 12 | 18 | 22 | 26 | 28 |
| sea state 7 | 8 | 12 | 15 | 20 | 24 |
| sea state 8 and above | 5 | 8 | 10 | 14 | 18 |

Speeds in knots. In a beam or following sea (more than 60° from the wind direction) the ceiling is 1.25 times higher
(ESTIMATE).

### 2.9 Three modes

- **Simplified** (`ModoMeteo::semplificato`, the Enhanced default): sea state 3, clear sky, 5 m/s wind, visibility
  30 km (`meteo_semplificato`). Fixed for the whole mission, with no bulletins and no lightning. With the simplified
  mode, and with any fixed weather, the acoustics keep the sea from the wind, as before the weather existed.
- **Realistic** (`ModoMeteo::realistico`): the generator for the mission's theater, month and time.
- **Set by the author**: the mission's `meteo = { fisso = { ... } }` key (regime, wind, direction, gust, sea state,
  swell, clouds, ceiling, rain, snow, visibility, fog, lightning, temperatures, pressure, ice). The fields given are
  applied over the starting weather (the theater's, or the simplified one) and stay fixed for the whole mission
  (`meteo_fisso_della_missione`).

If the theater does not exist, the simplified mode applies. Without the data file the generator is not created: the
base state remains (sea state 3, 5 m/s wind, visibility 30 km), with no bulletins.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Climatology per theater and month (wind, Hs, temperatures, clouds, precipitation, fog, ice) | ERA5 1981-1990 via Open-Meteo, dossier 21 §3, note A §2 | high (data); ERA5 underestimates gales |
| Regimes, shares and durations | dossier 21 §3-4, note A §6-7 | medium; gamma shape 3, 10% jump **ESTIMATE** |
| Persistence of wind and sea | ERA5, note A §6.3 | high |
| Wind sea (Pierson-Moskowitz, CEM, fetch) | dossier 21 §2 and §4 | medium; correction above 10 m/s and fetch per sector **ESTIMATE** |
| Douglas and Beaufort | WMO, dossier 21 §8 | high |
| Koschmieder visibility, extinctions | dossier 21 §2, note B §3 | medium |
| Fog and sea smoke | dossier 21 §3, note A | medium; persistence and visibility in fog **ESTIMATE** |
| Freezing spray (Overland) | dossier 21 §7.2 | medium |
| Cells and lightning | dossier 21 §2 and §6.2, note D B-bis | medium (strokes at 57 ms); cells and flashes per minute **ESTIMATE** |
| The 1989 forecast | dossier 21 §5.1, note A §8 | medium; σ per horizon **ESTIMATE** |
| Bulletins, gale warnings, Soviet names | dossier 21 §5.2-5.3, note D §A1-A2 | high |
| Effects by sea state | dossier 21 §6.1 (note B §8.1) | from high (noise) to **ESTIMATE** (view) |
| Periscope depth, broaching | dossier 21 §7.3 and §8 point 8 | medium; broaching and 0.4 factor **ESTIMATE** |
| Ship speeds | dossier 21 §7.2 (note C §12.4) | medium |

## 4. Classic and Enhanced

The Classic has no weather: sea state and weather are not in the original's model, and the classic mission does not
create the generator. The trace of classic games stays identical, and with the weather off the view is identical
pixel for pixel.

In the Enhanced the weather is switched on by the simulation rule (`DanniMissione::avanza` calls
`Missione::meteo_enhanced`), and the app creates it before the briefing in order to show it. The default mode is the
simplified one; the realistic one is chosen in the menu.

## 5. How it shows in the game

- **Volume 1**, ch. 9: §9.1 (W selects the weather in mission selection: fixed, or by theater and season), §9.2 (sea
  state and its effects), §9.3 (what is seen and heard), §9.5 (under the ice), §9.6 (weather by radio and the
  requested forecast, key 6 in the Radio Room, then 7).
- **Briefing**: the weather at the start and the 12-hour forecast (WEAX or PROGNOZ), with the 1989 error.
- **Debriefing**: the outcome page reports wind, force, sea state, visibility, thunderstorm, rain or fog at the end of
  the mission (chapter F1 §2.6).
- **At the periscope**: the sea with its crests and foam (Monahan, by Beaufort force), the clouds with their ceiling (in perspective; beyond 60 km they fade out: overcast stays a uniform veil up to the horizon, scattered clouds vanish into the sky), the
  haze, the fog, the sea smoke, the rain and snow, the lightning, ships rolling and pitching with the encounter
  period, the nearby crests hiding the horizon and the ships (chapter E9).
- **On the chart**: a wind barb every 192 px, 24 px long, wind and sea in the legend, the cells, the ice, the fog
  (`meteo` layer).
- **Shipboard messages**: 408 “the sail is broaching”; 409 the sonar hearing a transient with no contact (the
  lightning), at most once a minute; the bulletins and warnings in the radio room.
- **On sonar and aboard**: lightning on the waterfall and the crack in the headphones; aboard, thunder (only on the
  surface) and sea slaps from sea state 4 (chapter C8).
- Day, night and the light under the clouds are in chapter E8.

## 6. Calibration and tests

**A hundred synthetic years** per theater and month against the ERA5 tables: means and quantiles of wind and Hs,
force 7 and 8 hours, fog, wet hours, within ±20% (`test/prove_meteo.cpp`). **Calibration M6**: the periscope
depth-keeping error reduced by the 0.4 factor, which brings the covered head back to the 1-3% at sea state 4 and the
7-15% at sea state 5 of dossier 21 §8.

Automated tests:
- `test/prove_meteo.cpp` (`meteo:`): “single Douglas and Beaufort scale”, “the data of the seven theaters”,
  “deterministic, one generator per process”, “a hundred synthetic years against the ERA5 tables”, “fog, ice and
  enclosed seas per theater”, “rare events in their season, polar lows in the Barents”, “thunderstorm cells and
  deterministic lightning”, “the 1989 forecast errs more the farther ahead it looks, no polar lows”, “at a point,
  straits and fixed weather”; (`meteo missione:`): “the theater generator in the Enhanced with realistic, nothing in
  the Classic, simplified by default”, “in heavy seas ships slow down and the sail broaches”, “WEAX and gale warnings
  on the broadcast, the requested forecast, the Soviet names”;
- `test/prove_periscopi.cpp` (`periscopi:`): “the wave and the depth-keeping error cover the window in heavy seas,
  rarely in a calm sea”, “shake, feather and damage with speed and sea”, “visual ranges by head, feather, sea, night
  and observer”;
- `test/prove_vista_periscopio.cpp` (`onde:`): “variance (Hs/4)^2 and Pierson-Moskowitz peak period”, water on the
  window, the rough sea;
- `test/prove_acustica.cpp` (`acustica:`): “heavy seas on the sensors near the surface, the same for everyone”;
- `test/prove_asw_aereo.cpp` (`asw aereo:`): “the weather's sea on MAD and on the dipping sonar (dossier 21 §8)”;
- `test/prove_audio_meteo.cpp`: lightning as transients, thunder, sea slaps, static in the radio room;
- `test/prove_meteo_grafica.cpp`: “weather off: the view is today's, pixel for pixel”, clouds, haze, lightning, sea
  smoke, rain, ship motion, layers on the chart;
- `test/prove_missioni.cpp` (`E6:`): “the weather set by the author and the mission's own shipboard messages”.

## 7. Known limits and planned work

- **Effects not yet connected.** `docs/15` lists piece M2 as done, but in the code the weather does not yet reach:
  diesel boats' snorkel charging, the boat's torpedoes and missiles near the surface (ceiling, broaching, failures),
  moored mines in heavy seas, damage and surface rescue (flooding, life rafts), slamming and the ships' bow sonar,
  helicopter deck landings (dossier 21 §7.1-7.4).
- **Freezing spray** is computed but no system uses it.
- **The weather is one for the whole box**: the point corrects wind, sea and temperature with the ERA5 points and the
  cells, but the regime and the clouds are the same throughout the theater.
- **The cells** form and move with the wind, but aircraft do not fly around them (chapter E5).
- **The period used by the view and the simulation** applies the fully developed sea's `Tp = 5 √Hs` to the swell as
  well; the comment in `onde.hpp` cites the form `Hs = 0.0246 U²`, while the generator uses `0.22 U²/g` with the
  correction above 10 m/s.
- **The beam sea** for broaching is measured relative to the wind, not to the swell.
- **Forecast with fixed weather.** The “forecast” requested by radio goes out, but the answer never arrives (chapter
  C11).
- **Quick Missions** choose only between simplified and realistic; fixed weather is not one of their parameters
  (chapter F6).

## 8. References

- Code: `nucleo/meteo.hpp`, `nucleo/src/meteo.cpp`, `nucleo/onde.hpp`, `missioni/src/missione_meteo.cpp`,
  `missioni/src/missione.cpp` (`ambiente_acustico`, `meteo_ascolto`, `passo_pomeriggio`), `nucleo/src/periscopi.cpp`
  (`sigma_quota_m`, `fattore_mare`, `portata_meteo`), `nucleo/src/elettronica.cpp` (`r50_m`, rain),
  `nucleo/audio_meteo.hpp`.
- Data: `data/motore/meteo.toml` (from `tools/pipeline/meteo.py`), messages 408 and 409 in
  `data/motore/testi/messaggi_bordo.tsv`.
- Research: dossier 21 (`docs/ricerca/21_meteo_e_mare.md`) §2-§8 and §11, notes in `docs/ricerca/21_note/`.
- Project: `docs/15_meteo_e_mare.md` (pieces M0-M6), `docs/00_ROADMAP.md` item 7, `docs/09_schema_missioni.md`
  (`meteo` key).
- Chapters: C2 (propagation), C3 (ambient noise and lightning), C8 (audio), C9 (periscopes), C10 (radar and ESM), C11
  (radio), C12 (navigation), E4 (gunnery), E5 (airborne ASW), E8 (day, night and sky), E9 (graphics), G10 (weather
  table), Volume 1 ch. 9.
