# E9. Graphics

*Author: kit. Review of 29/10/2026 (group 4: Museum, overall statistics, roster, editor). Status: reviewed
(editor: kit).*

## 1. What it is for

It explains how the Enhanced picture is made: the 256-color VGA canvas, the palette divided into bands, the ship sprites
generated from 3D models with period photographs, damaged ships drawn in the attitude the physics computes, the sea,
explosions, the consoles and fonts of the stations, the chart, the aesthetic finish of the menus and of the sonar
waterfalls. There is only one rule: the look of 1989, with what you see coming from the simulation.

## 2. The model

### 2.1 The canvas and the palette

- **Canvas**: 640×480 in 256 indexed colors, square pixels (the style of VESA mode 101h). Since 24/12/2026 the Enhanced
  stations are moving one at a time to **960×540** (16:9, still 256 colors): Sonar, Chart, Periscope, Ship Control, Radio and Status, first the 688's and then the Alfa's (§2.1.1). The
  window follows the canvas of each frame (`Finestra::grandezza_tela`), so the two sizes live side by side in the same
  game. On the
  display it is scaled up by integer multiples, nearest-neighbor (`piattaforma/src/finestra.cpp`): this is the default
  output, and the Classic stays that way. Since 31/10/2026 (decision of 22/10/2026) there are also
  (`Finestra::imposta_uscita`):
  - **sharp bilinear**: the canvas is scaled nearest-neighbor to the integer multiple that covers the window (up to
    8), then brought linearly to the full window in 4:3. The pixels stay crisp, with no black bars and without the
    pixels of uneven width of nearest-neighbor resizing;
  - **optional CRT**, with either output: for each row of the canvas three sub-rows, the last one darkened to 66% (the
    scan line), and for each column three sub-columns lightly tinted red, green and blue (the mask, 89%). It is
    multiplied over the image. No curvature.

  It is switched with **F10** (command `uscita_schermo`), in the menu and in the game: crisp → sharp bilinear → sharp
  bilinear with CRT → crisp, with a two-second notice at the top left. The window handles it (`Finestra::eventi`), and
  the choice is saved in `~/.config/melchior688/preferenze.toml`: `[schermo]`, `uscita = "nitida"` or
  `"sharp_bilinear"`, `crt = true`. On the command line `--uscita nitida|sharp`, `--crt` and `--senza-crt` apply to
  that game. In the same section `grafica = "pixellab"` (the default) or `"procedurale"` chooses the Enhanced control
  rooms and portraits (§2.7 bis); `--grafica-procedurale` applies to that game, `--grafica-pixellab` is accepted and
  changes nothing.

  **Alt+Enter** (command `schermo_intero`, since 22/12/2026) switches between window and full screen, from any screen.
  The desktop resolution does not change: the canvas is scaled inside the screen with the output chosen with F10. The
  choice is saved in the same section, `intero = true`; `--schermo-intero` and `--finestra` (window) apply to that game.
  The window handles both keys (`Finestra::comandi_schermo`) and removes them from the commands: no screen receives an
  Enter.
- **Palette per scene**, with the palette effects of the original (daylight and night light, emergency lighting). The
  light of the view acts only on the bands of the view (`INDICI_VISTA` in `grafica/periscopio.hpp`: 16-79, 96-143,
  144-158, 196-198, 199-247); the rest is interface and does not change (chapter E8). The station theme is applied after
  the light, so at night lamps and phosphors stay lit.

| Indices | Use |
|---|---|
| 0-15 | EGA interface colors |
| 16-47 | station theme: enamel, accents, lamps, nameplates, phosphor; in the stand-alone screens also portraits, ceremonies, decorations, postcards |
| 48-79 | land relief of the chart (8 tints × 4 lights) |
| 80-95 | interface of the original |
| 96-143 | sea of the view; redefined by the chart, the cutaway, the long sonar scale (96-223) and the background of the PixelLab Conn (§2.7 bis) when they cover the view |
| 144-158 | sprite grays (also haze, clouds, rain, snow); 159 transparent |
| 160-174 | monochrome eyepiece ramp: thermal, image intensifier, television; in the debriefing, which has no view, 160-191 are the 32 colors of the mini postcard |
| 175-198 | fire, glowing smoke, mud, soot; some also in the weapon silhouettes |
| 199-247 | sky of the view; redefined by the chart (199-231), the sonar and Museum waterfalls (200-231 the short scale, up to 223 the long one), the cutaway |
| 248-253 | free; 254 dark green of the silhouettes; 255 white |

Whoever adds a ramp takes a free one and registers it in `grafica/palette.hpp`.

#### 2.1.1 The 960×540 stations

The 688's Sonar (`app/sonar_largo`) is the first wide station, the Chart (`app/carta_larga`) the second, the Periscope
(`app/periscopio_largo`) the third, Ship Control (`app/manovra_larga`) the fourth, the Radio (`app/radio_larga`) the fifth, the Status station (`app/stato_largo`) the sixth. From 26 to
30/12/2026 the same six of the Alfa followed, at the end of this section. The first points are the Sonar's, then come the others.

- **When**: Enhanced rules, Los Angeles class or Alfa boat, station F8, F6, F5, F4, F3 or F2 open. The Conn, the Weapons, the intercept page, the
  F11 screen and the Museum stay at 640×480, and so does the whole classic mode.
- **The console** is a ready-drawn background (`data/motore/consolle/sonar_688_{moderno,1989}.con`), made by
  `engine/strumenti/consolle_sonar_688.cpp`: a height relief lit by the room's neon and by the glow of the screens, with
  wear, screws and stenciling, reduced to 138 colors. The file also carries the pieces that change: the twelve keys lit,
  amber and pressed, the four lamps, the trackball in eight turns, the three knobs in 29 clicks, the alarm gem. The
  lettering is not in the file: it is engraved on the fly, in the game's language.
- **The colors**: 0-15 interface, 16-79 waterfalls (64 levels), 80-91 phosphor, 92-101 the contacts' amber, 102-109 and
  110-117 the green and red of messages and digits, 118-255 console.
- **The bearing waterfall** has one pixel per degree: 180 interpolated 2° beams and 210 lines, against the 72 beams of the
  small view. It is computed for the drawing only, on the same acoustic field and with a grain of its own: trackers,
  LOFAR, DEMON, analyzer and the game's fingerprint do not change, whether the wide view is there or not (test «sonar
  largo: la cascata fine»). It costs about 3 ms every two seconds of game time.
- **The screen**: at 1920×1080 the canvas fits exactly twice. With the sharp output, where the integer multiple would leave
  the picture small (a 1280×960 window holds 960×540 only 1.33 times), that canvas uses sharp bilinear instead.
- **The mouse**: `SonarLargo::tocco` tells what lies under the pointer, the active areas carry the commands of the keys.
  The test with the real window is `tools/re/prove/sonar_largo/prova_finestra.py`.

**The Chart** (24/12/2026) is a chart table:
- **The sheet** is the usual chart (`disegna_carta`, §2.8), drawn in a 688×392 frame with `VistaCarta::postazione`: same
  layers, same position errors, but without the overlaid text (ruler readings, CPA, weather legend, position error), which
  goes to the plotting screen. Added: the legs between the waypoints, with course and miles.
- **The colors**: the chart uses almost the whole palette (land 48-79, water 96-143, coasts, contours and pencils 199-231),
  so the console has 107 indices scattered in the free spaces (36-47, 80-95, 144-198, 232-255; `carta_larga_posti.hpp`),
  the phosphor 16-27 and the red of the displays 28-35. The console file has its colors in a row: `ConsolleLarga::carica`
  maps them to the scattered indices. On the bottom page its 32 colors take the place of the land.
- **Day and night**: two consoles (`carta_688_{giorno,notte}.con`, from `strumenti/consolle_carta_688.cpp`), chosen by the
  light outside as in the other stations (below nautical twilight, the red lamp). At night the chart's own colors darken too
  and lose their blue.
- **Tools in use** leave the tray, the stopwatch shows the time since the last event, the fathometer's thermal paper burns
  with the real soundings of the last few minutes.
- **Labels find their own place** (`PostiScritte` in `app/carta.cpp`): first the chart's notes, own ship, the contacts and
  the waypoints, then the labels. A route leg's label slides along the leg, a bearing's along its line, newest first; a
  label that finds no free place is not written. The halo is white under the dark pencils and black under yellow and white.
- **The plotting sheet** is ivory paper, with dark pencils, cursor and highlight as on the nautical chart
  (`applica_palette_carta`): this holds for the 640×480 stations too.
- **Tests**: `test/prove_carta_larga.cpp`; with the real window `tools/re/prove/carta_larga/prova_finestra.py`. Snapshots
  of every page: `tools/anteprime/carta_960.sh`; the manual's figures: `tools/anteprime/figure_carta_manuale.sh`.

**The Periscope** (24/12/2026) is the periscope head with its controls around it (`app/periscopio_largo`, the pages and the mouse
in `app/interfaccia_periscopio_largo.cpp`):
- **The view below, the head above**: the outside scene is drawn on the 960×540 canvas with the eyepiece where the head has it
  (`ParametriOculare::posto`, measures in `periscopio_largo_posti.hpp`), then the head is laid over it, with its transparent
  hole. `rifinisci_vista` turns the picture with the roll and darkens the rim inside the eyepiece: every color goes down its own
  ramp with a Bayer pattern, instead of looking for the nearest color, which leaves blotches in the dark blues.
- **The colors**: the view keeps its own (sea 96-143, grays 144-158, night modes 160-174, fire 175-198, sky 199-247); the head is
  left with 69 indices, 33-95 and 248-253, the phosphor 16-25 and the red of the displays 26-32. Two heads, day and night
  (`periscopio_688_{giorno,notte}.con`, from `strumenti/consolle_periscopio_688.cpp`): at night the head turns red, the view does not.
- **The land** (`app/rilievo_vista`): the bottom has 200 m cells, and at 6× the coast was a staircase. For the view only, the same
  land is interpolated with a cubic B-spline, with ridges shifted by half a cell and folds smaller than the grid, in tiles of 32×32
  nodes computed when needed. Where there is land and where there is sea is always the bottom's word. In `oculare::costa` with `fine`
  every row of the slope has its own color: grass and woods, rock, snow above 450 m, layered cliffs at the foot, with gullies running
  down the slope. The tones follow two ramps of neighboring colors (`RAMPA_PRATO`, `RAMPA_ROCCIA`), not a dither between light and
  dark; the ray stops where not even the highest peak would show any more.

  ![The coast through the periscope](../figure/periscopio_688_costa.png)

  *The Faroes from the Type 2 at 1.5 power.*

- **The bearing tape** has the scale of the view (tangent of the angle times the pixels per radian), so a contact sits above its
  own silhouette. On the relative bearing circle the letters that would overlap take three rings.
- **What is an order**: raising, choosing the periscope, elevation and photo are still orders, in the replay; bearing, magnification,
  filter and pages belong to the view. The game's fingerprint does not change (test «periscopio largo: la simulazione»).
- **Tests**: `test/prove_periscopio_largo.cpp`; with the real window `tools/re/prove/periscopio_larga/prova_finestra.py`. Snapshots:
  `tools/anteprime/periscopio_960.sh`; the manuals' figures: `tools/anteprime/figure_periscopio_manuale.sh`.

**Ship Control** (24/12/2026) is the planesmen's station (`app/manovra_larga`, the sheets and the mouse in
`app/interfaccia_manovra_larga.cpp`):
- **All console**: there is no outside view here, so the relief gets 220 colors (36-255); the phosphor keeps 16-27 and the red of the
  displays 28-35. Two files, day and night (`manovra_688_{giorno,notte}.con`, from `strumenti/consolle_manovra_688.cpp`).
- **The moving parts** are ready-made pieces with their own shadow: the rudder yoke in 29 turns, the planes yoke in 9 pushes, the blow
  levers, the telegraph lever, the knobs, the lights. The needles, the compass card and the water in the tanks are drawn by the game, with
  soft edges, in the console's colors.
- **One place for the measures**: `manovra_larga_posti.hpp` is read by the background generator, the drawing and the mouse. Each scale has
  a single function (`angolo_velocita`, `angolo_quota`) and the click is its inverse: the needle goes where you touched.
- **The depth on screen** is keel depth, not the model's: `quota_da_schermo` inverts the same reading formula by bisection, so what you
  read is what you order.
- **The direct orders** (`campana_diretta`, `giri_diretti`, `barra_diretta`, `quota_diretta`, `angolo` in `nucleo/comando.hpp`) are orders
  like the others and go into the replay. With the knobs and the wheel the order leaves half a second after the last click, only one.
- **The SCREW sheet** uses the turns, not the boat's speed: the dot is where the screw is turning now, the mark below is the real speed.
- **Tests**: `test/prove_manovra_larga.cpp`; with the real window `tools/re/prove/manovra_larga/prova_finestra.py`. Snapshots:
  `tools/anteprime/manovra_960.sh`; the manuals' figures: `tools/anteprime/figure_manovra_manuale.sh`.

**The Radio** (24/12/2026) is the radio room (`app/radio_larga`, the sheets, the paper and the mouse in `app/interfaccia_radio_larga.cpp`):
- **The colors**: 212 for the console (44-255), the teletype paper included; the phosphor 16-27 for the screens, the red 28-35 for the
  displays, the green 36-43 for the radio path and the antenna map. Two files, day and night (`radio_688_{giorno,notte}.con`, from
  `strumenti/consolle_radio_688.cpp`, with the shared parts in `strumenti/pezzi_consolle.hpp`). At night the paper is dimmed to half, as
  under red light.
- **The paper** is a single roll: each message received is set once, wrapped to the width of the paper, and kept. The one coming in types as
  many letters as the boat has received (`testo_in_arrivo`), and the head sits on the last one.
- **The panorama** places each radar at the frequency of its own set inside the band; the time trace has its lobes at the catalog period.
  The scan written below is what the operator measures, with the error, and shows up after a few passes.
- **The ANTENNAS sheet** uses the real limits of the radio room (`ParametriRadio`) and the depth at which the masts come in, as keel depth.
- **What is an order**: mast, wire, transmission, satellite, buoy and verification, as before. Message, radar, band, sheet, guard and time
  scale belong to the view: the game's fingerprint does not change.
- **What is not shown**: whether the enemy has fixed a transmission, because on board nobody knows.
- **Tests**: `test/prove_radio_larga.cpp`; with the real window `tools/re/prove/radio_larga/prova_finestra.py`. Snapshots:
  `tools/anteprime/radio_960.sh`; the manuals' figures: `tools/anteprime/figure_radio_manuale.sh`.

**The Status station** (25/12/2026) is the damage control panel (`app/stato_largo`, the sheets and the mouse in `app/interfaccia_stato_largo.cpp`):
- **The cutaway** is the usual one (`grafica/spaccato`), which draws itself at whatever size it finds: here 928×180 pixels, about 8 per
  meter. It uses the ramps 96-143 and 199-247 and the six flame colors (175-178, 190, 192).
- **The colors** of the console are therefore 115, scattered over the places that are left (`COLORI_CONSOLLE` in
  `app/stato_largo_posti.hpp`), as for the Chart; 16-25 the phosphor, 26-31 the red of the displays, 32-37 the green. Two files, day and
  night (`stato_688_{giorno,notte}.con`, from `strumenti/consolle_stato_688.cpp`). At night the cutaway's ramps are dimmed too.
- **The history** takes a sample every 5 seconds of game time (water, strongest fire, air, the water in each compartment) and keeps the
  last half hour; the flow per minute comes from the last half minute. It belongs to the view: on resuming a game it starts over.
- **What is an order**: sealing, shutting, reopening, a system's priority, surfacing, vents, trim, as before. Space, selected row and
  sheets belong to the view: the game's fingerprint does not change.
- **What is not shown**: the depth at which the hull really fails.
- **Tests**: `test/prove_stato_largo.cpp`; with the real window `tools/re/prove/stato_largo/prova_finestra.py`. Snapshots:
  `tools/anteprime/stato_960.sh`; the manuals' figures: `tools/anteprime/figure_stato_manuale.sh`.

**The Alfa's stations** (from 26 to 30/12/2026) have consoles of their own, not the 688's repainted:

| Station | Pult | Drawing (`app/`) | Console (`data/motore/consolle/`) | Tests (`test/`) |
|---|---|---|---|---|
| Sonar | Okean | `sonar_largo_alfa` | `sonar_alfa_moderno`, `sonar_alfa_1989` | `prove_sonar_alfa` |
| Chart | Sozh | `carta_larga_alfa` | `carta_alfa` | `prove_carta_alfa` |
| Periscope | Signal and TV-1 | `periscopio_largo_alfa` | `periscopio_alfa` | `prove_periscopio_alfa` |
| Ship Control | Boksit and ПОКС | `manovra_larga_alfa` | `manovra_alfa` | `prove_manovra_alfa` |
| Radio | Molnija, Bulava, Bukhta | `radio_larga_alfa` | `radio_alfa` | `prove_radio_alfa` |
| Status | Ritm | `stato_largo_alfa` | `stato_alfa` | `prove_stato_alfa` |

- **The same state, another drawing**: each station fills the same structure as the 688's (`StatoCartaLarga`, `StatoRadioLarga` and so
  on), and chooses which console to draw and where a click falls. Commands, orders and the game's fingerprint do not change.
- **Measurements**: `*_alfa_posti.hpp`, read by the generator (`strumenti/consolle_*_alfa.cpp`), the drawing and the mouse. The common
  parts (nameplates, round lamps, white dials, plexiglass keys) are in `strumenti/pezzi_alfa.hpp`.
- **One console only**: the Alfa's central post keeps its white light at night too, so there is no night file. The Sonar has two, for
  its two modes.
- **The orange digits** are gas-discharge lamps: each character has its own bulb and the glow around it.
- **The colors** are the free ones of the corresponding 688 station. Ritm's television takes the first twelve of the console for its
  grays, the Signal's TV-1 has eight: it stays black and white even with the green intensifier.
- **The layout is ours (ESTIMATE)**: of the real pults we know the names, the tasks, the enamel and a few instruments (dossiers 19
  and 20).
- **Snapshots**: `tools/re/prove/{okean,sozh,signal,boksit,molnija,ritm}/scatti.sh`; the manuals' figures:
  `tools/anteprime/figure_alfa_manuale.sh`.

### 2.2 The assets of the original

The 320×200 images of the original (control rooms, interface, title, end screens, portraits) are brought to 640×480
with no new colors: doubling (Scale2x/EPX for drawings, crisp for full-frame photographs, where Scale2x makes
“wormy” artifacts on the grain) and a 5:6 vertical stretch, nearest-neighbor, to get back the 4:3 look of the monitor
(`grafica/riscala`, `porta_a_640x480`). No neural-network upscaler: it invents details out of style and out of palette.

### 2.3 The ship kit

**Close intact ships from the model** (Enhanced with the real periscopes, since 31/10/2026). From 0.5 pixels per meter
upward the sprite of an intact ship does not come from the sprites precomputed every 5°: it is generated from the model
in 1° steps (`Periscopio::sprite_intatto`), at the scale of the view in quarter-octaves, with 2 × 2 samples per pixel
instead of 3 × 3. It costs about a quarter, and to the eye it cannot be told apart. In the windowed game a worker thread
generates it, one at a time for the whole view: until it is ready the previous sprite stays, or the precomputed one. In
snapshots and tests it is generated at once, so they stay repeatable (`usa_filo_di_lavoro`). The times measured in
Release, for a sprite at 3.75 pixels per meter with 3 × 3 samples: Nimitz 243 ms, Kirov 126, Perry 49, coastal tanker
33, coastal trawler 7; at 1 pixel per meter Nimitz 20 and Perry 4.5 (measurement in `test/prove_lamiera.cpp`, to be run
with `--no-skip`).

The engine has 71 classes (`data/motore/classi.toml`: warships, civilian ships, surfaced submarines, aircraft,
helicopters, missiles), each with its own set of sprites (71), and 55 models for the engine (ships and submarines).
Since 30/10/2026 the civilian traffic classes also have their own sprites, model and hull: a model of their own for the
icebreaker, ferry, tug and bulk carrier, and since 31/10/2026 for the research vessel (Johan Hjort type), the BMRT,
the coastal trawler, the purse seiner and the coastal tanker (Pegasus type, from a photograph taken ~38° forward of the
beam: camera and heights estimated together). Before, the civilian ships without photographs were the nearest class
rescaled to the real dimensions (`tools/navi/riscala_classe.py`, choices in `tools/pipeline/civili.py`). Also since
30/10/2026 missions S16-S18 have the real classes in place of the stand-ins, each with its own model:
- the Norwegian frigate Oslo and the gunboat Hauk;
- the carrier Kitty Hawk, a variant of the Nimitz with the island and the mast where its photograph puts them;
- the Swedish corvette Stockholm, the submarine Näcken (calibrated on a profile drawing) and the Hkp 4 helicopter.

In the game the name of the Näcken is “Nacken”: the fonts have only the Italian accented letters. In the photographs of
civilian ships real names, numbers and logos are covered (`cancella` in the class file). Every class in the kit has a
**3D model** assembled from parametric parts at exact scale
(`tools/navi/kit.py`: hull, deckhouses, lattice masts, radar antennas, launchers, guns, radomes, funnels, ship's
boats), described in one YAML file per class (`tools/navi/classi/`).
Freely licensed **period photographs**, with the camera calibrated (pinhole model, reference points, refinement on the
silhouette), are projected onto the model. The ship/background mask of a photograph is derived from the tones (sky,
sea), traced by hand (`tools/navi/maschera_manuale.py`) or, when the background is confused (tugs behind, a wet hull as
light as the sea), it is the silhouette of the model calibrated on the points alone, eroded by a few pixels
(`tools/navi/contorno_modello.py --maschera`): in that case the match of the silhouette does not measure the model. The
residuals of the calibration points correct the heights of the model (for example the Ticonderoga's aft deckhouse,
20 m high, and the Ohio's sail, at 10 m) and, if the photograph is strongly foreshortened, also the positions along the
hull (the sail of the Type 206 was fixed that way, with two photographs agreeing). The photographs are downloaded with
`tools/navi/scarica_foto.py`, which accepts only public domain, CC0, CC BY and CC BY-SA, checking the license photograph
by photograph, and writes the credits to `foto/crediti.json`. Those credits end up in the game credits
(`tools/pipeline/crediti.py`). The points are read on the crop with the grid in the coordinates of the original
(`tools/navi/griglia_foto.py`). The result:

- **sprites** in the 16 grays of the original palette, every 5° of angle on the bow and from both sides (with the
  elevations for aircraft), with the anchors (waterline, center);
- **models for the engine** (MDL2 format): triangles, named parts (hull, sail, masts, rudders, propellers…), texture
  baked from the photographs, underwater hull included.

Kit coordinates: x toward the bow with the origin at mid-length, y to port, z up with the waterline at zero.

### 2.4 Damaged ships

An intact ship is drawn with the precomputed sprite. A damaged ship (chapter E2) is drawn on the fly from its model,
with a software rasterizer that follows the same path as the precomputed sprites: camera at 4 km, 3×3 supersampling,
16 grays with Bayer dithering in phase with the sprites (`grafica/modello`, `genera_sprite`). With the ship intact the
generated sprite matches the precomputed one: over the 26 classes checked by the kit the mean difference is 0.05-0.31
gray levels (`docs/06_kit_navi.md`); the test on the Perry requires silhouettes 99.5% identical, a mean difference below
0.35 levels and 96% of the pixels within one level.

The **pose** comes from the physics: heel, trim, sinkage, and the hull broken into sections at a given x; the part below
the sea is not seen. The sprite is regenerated only when the view, pose, scale or marks change
(`Periscopio::sprite_generato`, with the thresholds: half a degree of angle, 5% of scale). On top: black holes, soot on
the blackened compartments, falling masts, the ship lifted and hogged by the bubble.

### 2.5 The periscope view

- **Field**: that of the periscope model (chapter C9), for example 32° at 1.5× and 8° at 6×; the circle is 300 pixels
  wide (`oculare::RAGGIO` = 150), the television screen 400×300.
- Geometric **horizon** with standard refraction (effective Earth radius 7/6, `RAGGIO_TERRA_RIFRAZIONE` in
  `nucleo/geometria.hpp`): with the eye at 1.5 m it is at about 4.7 km.
- **Ships to scale** for range and magnification; the waterline drops below the horizon because of the height of the
  eye and the curvature: at 17 km only the masts are seen.
- **Sea**: no longer flat. Four long waves around the Pierson-Moskowitz peak and four short wind waves, fixed in the
  world and moving at their phase speed; light and dark from the reflections of the sky; the foam of the crests after
  Monahan (`W = 3.84·10⁻⁶ U^3.41`, from force 3); the foam streaks along the wind from force 7 and the spindrift from
  force 8 (**ESTIMATE**, dossier 21 §9); the haze toward the horizon (Koschmieder). The peak period is that of the
  simulation (`nucleo/onde.hpp`, `periodo_picco_s`); the near sea covers with its profile ships and particles behind
  the crests (`oculare::mare`, `ProfiloMare`).
- **The sea on the window**: the simulation's wave (`nucleo/onde.hpp`) at the point of the head rises over the glass,
  leaves the film and the drops (small lenses that turn the scene upside down), the spray from sea state 4-5 (Hs over
  1.25 m), the rain.
- **The head hit** (gunfire, chapter E4): the image dying out into noise, the cracked glass with the water rising, the
  water of nearby columns on the glass (`oculare::guasto`).
- **The vertical camera** of the Alfa: it looks up, toward the rough surface or the ice, with the grain and the lines of
  the television.
- **Reticle** by school: American cross, Soviet grid with an empty center, British posts; dithered vignetting.
- **Stadimeter**: the split ghost image, checkerboarded.
- **Filters and modes**: polaroid, red, green, yellow, smoked; low-light green, Soviet image intensifier in yellowish
  green, black-and-white television with lines, thermal.
- **Weather**: clouds in perspective, curtains of rain, fog, sea smoke, rain and snow, lightning flashes and bolts.
- **Ship motion** (`grafica/moto_navi`): roll and pitch by size and sea, calibrated on the DD-963 (4.56° RMS roll in
  sea state 5), at the encounter period; the bow that digs in and throws up spray from sea state 5.

### 2.6 The effects

`grafica/effetti.hpp`: particles in the 3D world, sorted by range together with the ships. Underwater and air
explosions (chapter E1), flames and smoke, steam, spray, foam, debris; hovering helicopters with the ring of spray, the
sonar cable and the MAD; sonobuoys with parachute and dye; torpedoes with parachutes; markers; missile capsules and
boosters; periscope feathers; violent surfacings; gunfire splash columns and star shells. The seed varies every effect:
two identical explosions never look quite alike.

### 2.7 The stations

From dossier 19 on the real consoles of the 688 and the Alfa (`grafica/sale`, `grafica/consolle`,
`grafica/tema_stazioni`):

- **color themes** per boat in indices 16-47 (enamel, accents, lamps, nameplates, phosphors); the room lighting
  (white, red, blue) tints the surfaces, while lamps and phosphors stay lit;
- **instruments**: panels, nameplates, dials, bar gauges, lamps, alarm annunciator windows, illuminated and guarded
  pushbuttons, knobs, toggle switches, drum counters, seven-segment displays, hooded screens, control yokes;
- **rooms**: the control rooms of the 688 (periscope stand) and of the Alfa (horseshoe), the ship control, weapons,
  radio and ESM panels, Ritm, Okean, Sozh, the sonar room in blue light, the periscope frame;
- **PixelLab Conn**: by default the Enhanced draws the Conn on the illustration generated with
  PixelLab (§2.7 bis); the room from `grafica/sale` remains for `--grafica-procedurale` and when the files are missing;
- **fonts** drawn from scratch (`tools/pipeline/font_stazioni.py`, FNT2 format): “Phosphor 688” (“Fosforo 688”) 5×7
  and 7×9 with the halo, “Engraving 688” (“Incisione 688”) in the Gorton style, “USSR Stencil” (“Stampino URSS”) in
  the GOST widths, seven-segment digits. The font of the original (FNT1) remains for the 1989 lettering.


### 2.7 bis PixelLab graphics: Conn stations and portraits

Since 18/11/2026 the Conn (F9) and the portraits of the Enhanced commanders are illustrations generated with
PixelLab (`grafica/pixellab`, assets in `data/motore/immagini/pixellab`, credits and terms of use in its `CREDITI.md`).
The Classic never uses them. `--grafica-procedurale`, or `[schermo] grafica = "procedurale"` in `preferenze.toml`, goes
back to the graphics drawn by the code; if the files are missing, the game goes back to it by itself with a notice in
the terminal.

- **Assets**: `.img` images (IMG1, local indices) and `pixellab.toml` with the colors, the nameplates, the indicator
  lights, the screens, the clickable areas and, for each portrait, where the ribbon bar, insignia and shoulder boards
  go. They are written by `tools/pixellab_gioco/converti.py` from the PNG originals; the coordinates of the control
  rooms are in `tools/pixellab_gioco/centrali.toml`.
- **Conn**: the 640×360 background reduced to no more than 48 colors in indices 96-143 (the sea of the view,
  which the Conn covers entirely: no other drawing in the same frame uses them). On top, with the station theme,
  the nameplates (on the blank plate of the image, or the game's plate over it), the blinking indicator lights, the
  radar sweeps that turn only on the glass, the screens with scrolling lines. At night, with the red-light threshold of
  the 688, the background is recolored: the 688 in soft red, the Alfa darker and colder; the emissive colors (phosphors
  and green lights, saturated red and amber lights) stay as by day. `componi` passes the light to the module.
- **Portraits**: 4 faces per navy, at two ages (the first USN face also at 32), each with the plain visor and with the
  oak leaves. The face comes from the seed of the `Volto` (scrambled, so nearby seeds give different faces), the age is
  the nearest one, the visor that of the rank (oak leaves from rank 5). The image is resampled into the frame (average
  of the pixels covered) and goes into the shared palette of 46 colors, in the indices of the ramps that only the
  code-drawn portrait uses (skin, hair, eyes, backdrop, khaki, lips, iris, cheeks); gold, silver, enamels, ribbons and
  black stay with the game, which draws on top the ribbon bar, dolphins, Command at Sea, diamond, command badge,
  stripes and stars with the same code as the procedural portrait, moved to the anchors of the image. The khaki uniform
  of the briefing and the crew photograph of the unit awards remain the code's.
### 2.8 The chart, the cutaway, the ceremonies

- **VGA chart** (`grafica/carta_vga`): chapter C12. The seabed in dithered bands with shading, the land in hypsometric
  tints (48-79), the isobaths with their numbers. On top, in the VGA and nautical styles, the chart furniture (border
  with the minutes, compass rose, scale, title block, soundings) and the theater place names without overlaps; in the
  Enhanced the weather layers (wind barbs, sea state, storm cells, ice, fog: `grafica/strati_meteo`), off in the
  Classic.
- **Cutaway of the boat** (`grafica/spaccato`): the real profile from the 3D model, the compartments from
  `data/motore/scafi/<classe>.toml`, the interiors and the state of the damage (chapter B3), in 15 ramps on the bands of
  the view. The interiors are drawn by hand for the 688 and the Alfa; the other classes have a generic fit-out.
  A ruptured ballast tank (`CassaBattello::squarciata`) has the rupture in the plating at the top of the tank, on the
  first column that really passes through the tank; while it empties the air leaves it in bubbles. Captions that do not
  fit lose their trailing words; if only the compartment number would be left, the last word is shortened with a period
  (“IV REA.” on the Alfa).
- **Ceremonies and honors** (`grafica/cerimonia`, `ritratto`, `decorazioni`, `giornale`, `cornici`, `medaglioni`): the
  commander in uniform, the medals and ribbons, the crew drawn up, the newspapers, the relief medallions of the awards.
  There are 68 medallions: to the 41 are added the 14 of `docs/26` (29/10/2026) and the 13 of the second round (31/10/2026).
The latter are the sail in the polynya, the ice roof with the keels, the ship with navigation lights and the one with the
light crossed out, the life ring (plain, for the rescue), the boat in the other's baffles, the two boats side by side
with the depth, the eye with the mine, the course around the mine, the helicopter above the boat, the ships with the
arrays, the three silhouettes of the catalog and the open book with the star. Among these the open
  booklet, the split image of the stadimeter, the angle on the bow, the eye, the missile beyond the horizon, the
  box with the neutral, the torpedo alarm, the mines, the storm, the water columns of the shell hits, the boat on the
  bottom, the lines of position of the fix, the crossed-out envelope and the new spectral line. The plate is
  `docs/ricerca/25_bozze/medaglioni/medaglioni_68.png` (`anteprima_cerimonia <dati> medaglioni`).
- **Mini postcards** of the debriefing: the snapshot of the world at the event, or the poses alone if there is none,
  redrawn in a frame with its colors in indices 160-191 (16-47 belong to the console plating); for what is not seen,
  an icon; for a sinking, a scene composed with the class model (chapter F1 §2.5).
- **Weapon silhouettes** (`grafica/sagome_armi`): every weapon in the load to scale, in the Torpedo Room, in the tube of
  the Weapons station, in the cutaway. With `sagoma_da_id` the torpedoes that are not in the load also have them
  (Tigerfish, Spearfish, Mk 46, AT-1M, AT-2M, UMGT-1, APR-2), and so do the classes of the 1989 missions without
  sprites: mk48, type53, type40 (the SET-40), sea_lance and the biological contact, drawn as a 21 m fin whale.
  Dimensions and sources are in the header of the code. The shape and colors of the Soviet and British torpedoes are
  largely an ESTIMATE: open sources do not describe them and there are few free photographs.
- **Symbols of the top-down views** (`grafica/simboli_carta`): a single module for all the Enhanced charts (station,
  briefing, debriefing, replay, God's-eye view, editor). The side is given by the NTDS color and the APP-6 shape:
  - friend: light blue, circle;
  - hostile: pink, diamond;
  - unknown: yellow, octagon;
  - neutral: green, square.

  The domain is given by the frame: the lower half for subsurface, the upper for air, the rotor blades for
  helicopters, the base for land. There are also:
  - the player's boat, the small green square, with the wake and the 95% ellipse in its green;
  - the things in the water: torpedo, missile, decoy, mine, sonobuoy and biological;
  - the X of a destroyed unit, the emissions (ping, radar, radio) and the TMA solution cross;
  - the legend with the real symbols.

  Every symbol and every label has by default a one-pixel black halo, so it stands out on the dark sea, on the light sea
  and on land (the Classic keeps the cross-shaped outline of the original, black, and dark red for the X's). The contact
  letters of the station keep the 1989 colors, which give the state of the classification and not the side (Volume 1,
  §5.6). On the light chart the palette (`applica_palette_carta`) gives the NTDS slots the dark variants of
  MIL-STD-2525C. It is used by the chart (`app/carta.cpp`: letters and X's, overlay marks, drops, boat, intelligence,
  navigation ellipse), hence also by the briefing and debriefing that draw it, and by the replay, the God's-eye view and the
  editor (`app/replay.cpp`, `app/editor_missione.cpp`), the Missiles station and the sonar intercept page (the
  `Pennello` with the halo), with `dominio_da_categoria`, `oggetto_da_classe` and `indice_parte_eta` to go from the
  data to the symbol. Also the station's TMA cross (`interfaccia.cpp`, restyled chart) and the debriefing track chart
  (`debriefing.cpp`): units, faded wakes, weapons oriented along the track, sonobuoys and boat in a single `Pennello`,
  hence with the halo even in the Classic, because the screen is new.
- **Museum images**: sprites, models, silhouettes, eyepieces, signature waterfalls, period charts, cutaways, “1989-style”
  photographs (few gray levels, dithering) from freely licensed originals.

### 2.9 The aesthetic finish (roadmap 33)

The user chose the combination of dossier 25 §8.6 on 28/10/2026:
- **A “Ship's Plating”** (“Lamiera di bordo”) for menus and settings;
- **B** for documents (outcome, ceremonies, service record, showcase);
- **C “The Control Board”** (“Il quadro di comando”) for instruments.

The pass applies to the menus, the screens of the remake and the Enhanced stations: the game screens of the Classic
stay as in the original. The drafts, with before-and-after plates, are in `docs/ricerca/25_bozze/` (group 1, waterfalls
and variant A, approved on 28/10/2026). The pieces are the kit's, the wiring in the app is the main session's. As of
29/10/2026:
- **wired:** mission selection and the sandbox settings in variant A, with the common footer
  (`app/scelta_missione.cpp`, `app/regolazioni_sandbox.cpp`); the waterfall scales and the phosphor in the sonar
  station, in the DEMON, in the long history and in the intercept page (chapter C5 §2.8); the replay in variant C
  (`app/replay.cpp`: the “ANALYSIS ROOM - REPLAY” console, the large chart, the legend and the readout in the panels,
  the time strip, the common footer), but not the God's-eye view of the sandbox, which keeps the previous layout; the
  sandbox statistics in variant C (`app/statistiche.cpp`: the “ANALYSIS ROOM - SANDBOX STATISTICS” console, two screens
  on page 1, one wide on the others, the tabs and the clickable footer); the series in variant C
  (`app/schermata_serie.cpp`: “ANALYSIS ROOM - SANDBOX SERIES”, the tabs, the table of page 2 that scrolls with the
  summary of page 1 fixed at the bottom, NATO in light cyan and the Pact in light red, indices 11 and 12); the briefing
  and the debriefing in variant B (§2.9.4); group 4 (§2.9.5): Museum, overall statistics, roster and editor;
- **ready but not wired:** the God's-eye view of the sandbox; the touch-ups of the sonar draft (§2.9.1);
- **still to do:** the other documents in B (ceremonies, service record, showcase, outcome), with the roster's ceremony
  footer; the Enhanced stations.

#### 2.9.1 The sonar waterfalls

`grafica/scala_cascata`, namespace `cascate`:
- **the tints** of the station: P1 phosphor, gray, viridis, turbo, hot;
- **the long scale** of 128 indices (96-223, `SCALA_LUNGA`) when the station covers the view, instead of the 32 of the
  short scale (200-231, `SCALA_CORTA`), which remain for the Museum and the panels. Index 0 of the scale stays black:
  below the floor the background is black;
- **the dithering**, ordered 4×4 Bayer between two steps, static, which renders the fraction to 1/16;
- **the phosphor** of the 1989 mode (`cascate::Fosforo`): a per-pixel intensity that decays, a trace without steps
  (Xiaolin Wu), glow from the brighter neighbors (35%), static grain, every other line at 85%. Persistence has three
  settings: short 0.80, normal 0.90, long 0.95 per frame (`cascate::coefficiente`). In the station the PERS field
  chooses it, and it applies to the A-scan; the station adds a 7% veil of grain below the floor (`Effetti::fondo`),
  which by default is off in the module.

The dB → fraction map is linear between the floor and the ceiling of the station (`cascate::frazione`). On real
interference fringes (C2 §2.7) the 32 levels make contour lines; the 128 with dithering render them smooth.

The station has its parts in the places of dossier 09 §4.3: BTR on the left; A-scan, LOFAR and DEMON on the right;
trackers and status at the bottom.

**Wired on 29/10/2026, the Sonar station in SDR waterfall style.** The three drafts became (the user's choice): A, the
SDR board, in the modern mode; B, the two-CRT BQQ-5 console, in the 1989 mode; C, the analyzer, as a page on key 4 in
both modes. The details are in C5 §2.8; the drafts and the game snapshots (`gioco_*.png`) in
`docs/ricerca/25_bozze/sonar_sdr/` (§9 of `docs/ricerca/25_bozze/indice.md`; research in
`docs/ricerca/30_sonar_grafica_sdr.md`). The common rules:
- the floor at +2 dB, so the noise falls on black;
- 16 phosphor levels in 1989, viridis at 128 with dithering in the modern mode;
- the trackers as bookmarks above the scale;
- the steered beam and the blind ones drawn without transparency (dotted edges and hatching);
- the band plan of the expected lines colored by type;
- averaging only on the A-scan.

The drafts are drawn by `strumenti/bozze_sonar_sdr`. In the game the chart marks on the trackers (yellow octagon, pink
diamond) are not wired: the bookmarks have the color of the step.

**In draft (29/10/2026), the Alfa's Okean with the same rules** (draft D, §9.1 of the draft index):
- Enisej as a polar waterfall, with time along the radius and the floor at +2 dB;
- the stern blind sector hatched;
- the L/P scale on the edge;
- the bracket beam and the trackers on the edge;
- the rectangular screen under the black hood, with SPEKTR and DEMOD in the stencil font;
- in 1989 the yellowish-green phosphor.

#### 2.9.2 Variant A

`grafica/lamiera`:
- plating with grain, recessed screwed panel, black glass, riveted plate, engraved and secondary text
  (`secondaria`: light gray with a black shadow, legible on medium gray);
- lamp keys in the four states (normal, highlighted, pressed, disabled), plus the default one with the gold rim (the
  theme's amber lamp); the checkbox lights; the keyboard keys;
- the footer, identical everywhere (`piede`): the help line and at most four keys, 50 pixels high (`ALTEZZA_PIEDE`).

It uses only the fixed colors 0-15 and the station theme (16-47), so the screen keeps the chart (96-143, 199-231) and
the relief (48-79). The palette order is: daylight, the chart if needed, the theme last.

#### 2.9.3 Variant C

`grafica/quadro`, for replay, statistics, series and sandbox:
- the console with the nameplate of the post (“ANALYSIS ROOM”);
- the analysis screen without the hood of the station CRTs, with the header;
- the page tabs, the value rows and the headings on the phosphor (indices 40-47 of the theme);
- the panel over a chart (the replay's legend and readout) and the timeline as a thin strip (`fascia_tempo`, the user's
  choice of 28/10/2026 for the large-chart replay), with ticks in colors and at heights (`TaccaTempo`, chapter F5
  §2.1).

The footer is A's.

#### 2.9.4 Variant B: briefing and debriefing

`grafica/lamiera`, the documents of group 3 (drafts in `docs/ricerca/25_bozze/documenti/`, the user's choices of
28/10/2026). They use only indices 0-47:
- the classified header: the classification stamp on the left, the date-time group on the right
  (`testata_classificata`);
- the teletype continuous form, white with gray bands every three lines, with the tractor-feed holes (`modulo_continuo`), and the
  white sheet (`foglio`);
- the ink stamp, 15 pixels high (`timbro`), the dotted-leader entries with the values in pen (`voce_modulo`), the
  checkboxes (`casella`);
- the level lights (`spia_voce`) and the glass fields with the engraved label (`campo_vetro`); word wrap
  (`a_capo`).

**The briefing** (`app/briefing.cpp`): on the left, in the glass, the chart of the theater; above, the orders on the
continuous form, in pages (up and down arrows, “(CONTINUED) n/m” or “(END)” at the bottom), with the classification
stamp of the series 0 message; Tab closes them. On the right the lights of levels 1-8: those the mission does not have
(today coastal bases and radars, SOSUS, special events, and the zones, intelligence or ASW ranges when missing) are off
and written dark. Below, the card with glass fields: boat, theater and radio; rules of engagement; weather and 12-hour
forecast; game code. A field that does not fit is left out. The footer has three keys (“ESC  DECLINE MISSION”, “F7  TORPEDO ROOM”,
“ENTER  PUT TO SEA”), also by click.

**The debriefing** (`app/debriefing.cpp`): the chart in the glass on the left and the white sheet on the right, with the
typewritten event, the pasted-in mini postcard and the list, or the mission report with the outcome stamp (chapter F1
§2.5 and §2.6). The footer has four keys, the other commands are in the help line.

#### 2.9.5 Group 4: Museum, overall statistics, roster and editor

Drafts in `docs/ricerca/25_bozze/` (§5), the user's choices of 29/10/2026. The new pieces:
- `lamiera::elenco_vetro` (A): the list in the glass, the selected entry on the lit amber lamp with black lettering, the
  scroll thumb on the right, as long as the visible part;
- `lamiera::in_colori_vista` (A): remaps the theme pixels (16-47) of a rectangle to the nearest color among EGA 0-15
  and the sprite grays 144-158. Lamps go only to the colored EGA ones, so they stay red, amber and green. The distance
  weights green 4, red 3, blue 2;
- `quadro::stato_vuoto` (C): a dashed box in the center of the screen, with the title lit and the lines that say how it
  gets filled;
- `posto_libero` and `piede_cerimonia` (B, `grafica/cornici`): the dashed, numbered empty slot, and the wooden footer
  with the keys as brass plates. It has the geometry of the common footer (the help line, at most four keys, the default
  with the gold rim); a disabled key is the recess in the wood. They use only the ceremony ramps (ink 40-47, white 48-52,
  gold 53-60, wood 207-214).

The screens:
- **Overall statistics** (`app/statistiche.cpp`, variant C): the “ANALYSIS ROOM - OVERALL STATISTICS” console, two
  screens. On the left the groups in alternately shaded rows; on the right the chart with the heat (232-247), the scale
  and the weapons. With no missions the values are dimmed dashes and the chart has the empty state.
- **Roster** (`app/albo.cpp`, variant B; the PixelLab portraits in §2.7 bis): portraits, desk and paper use indices 16-47 and the ceremony ramps,
  hence no plating and no common footer: the footer is `piede_cerimonia`. The name cards are 182 pixels high (they were
  196), with the “IN COMMAND” stamp on the ID photo; the empty slots are `posto_libero`.
- **Controls screen** (F11; `grafica/schermata_comandi`, data and keys in `app/schermata_comandi`): plating, one tab per
  card, the sheet with the tips in red pen and the keys as keycaps, in pages. The drawing does not look at the game;
  tests in `test/prove_schermata_comandi.cpp`.
- **Museum** (`app/museo.cpp`, A with B's documents): the entry's sprites, models and photographs use the palette of the
  view, which includes 16-79. The console and the frame are drawn, then `in_colori_vista` takes them out of the theme,
  then the image; the palette of the screen does not apply the theme. The bases have a chart of their own
  (`data/motore/basi/<base>.fdl`, `tools/pipeline/carte_basi.py`): 168 by 96 km around the point, from ETOPO 2022 at
  15", or at 60" where those are the only data on disk; no period errors, and the simulation does not read them. The
  card index is `elenco_vetro`; the data sheet is a `foglio` with the `voce_modulo` entries (up to 8, labels truncated);
  the text is a `foglio` in pages.
- **Editor** (`app/editor_missione.cpp`, variant C): the “PLANNING ROOM - MISSION EDITOR” console; the chart in the
  large screen, `{11, 44, 382, 375}`; the cards in the right-hand screen, with the tabs on two rows, the fields in
  groups and the check with the light (`spia_voce`) at the bottom; the common footer.

**The ceremony footer** (the user's choice of 29/10/2026, wired). Service record, showcase and outcome have the wood
and brass footer of the roster, `piede_cerimonia` at y = 428, in place of the help line and the gray buttons. Clicks on
the keys go through `tasto_cerimonia(x, y, y_piede, n)`, new in `grafica/cornici`. What lies above ends at
424.
- **The service record:** the paper `{32, 8, 576, 416}`. The keys: ESC BACK, P REPLAY (disabled without a replay),
  LEFT PREVIOUS, RIGHT NEXT (the default); the page number in the help line.
- **The showcase:** the medallion card moves up 14 px. The keys: ESC BACK, G COMMANDER or PLAYER (disabled but
  visible without a commander), TAB CARD.
- **The outcome:**
  - the keys: ESC DEBRIEFING (ESC BACK from the second page) and ENTER CONTINUE or END;
  - the pages end at 424: the report, the newspaper, the awards at a 62 px pitch, the citation;
  - the page and its name are in the help line.

The plates are in `docs/ricerca/25_bozze/cerimonia/` (§7 of `indice.md`).

**The large, clean F6 chart** (the user's choice of 29/10/2026, option B, wired in `app/carta.cpp`):
- **the hatching** of the unsurveyed zones at 12 px (`OpzioniCarta::passo_tratteggio`; it was 6);
- **the weather layer:** a gray barb (RETICOLO) every 192 px, without the sea-state digit. The wind and sea that the
  boat measures appear only once, in the legend at top right, in the colors of the title block; the place names avoid
  it;
- **the top strip is gone** (`riserva_alto` 0): the chart takes those rows too.
  - The zoom and the projection are in the panel below.
  - The edition and the hatching note are in the title block (`MobiliaCarta::zone_non_rilevate`: “HATCHED: UNSURVEYED”,
    “SHTRIKH.: NE OBSLEDOVANO”).
  - The position error and the fix in progress, with realistic navigation, are on the white margin at the bottom,
    on the right.

The plates are in `docs/ricerca/25_bozze/carta/` (§8 of `indice.md`); they are drawn by `strumenti/bozze_carta`.

#### 2.9.5b Group 5: radio, ship control, weapons and the chart panel

Drafts in `docs/ricerca/25_bozze/stazioni/` (§6 of `indice.md`), approved by the user on 29/10/2026; the 688 is wired
first, the Alfa afterward with its own plates. The stations have two halves: above, the view (640×360), below, the
console panel (360-480). Each draft redraws one of them:
- **Radio** (F2, above, A with B's documents): the status strip with the antennas and the ROE as lights (red if
  withheld, green if released), the next window in a glass with the time bar, the session; the selected message on the
  teletype (`modulo_continuo`) with the classification stamp and “(CONTINUED) 1/3”; on the right, on the air and
  scheduled in the glasses, the received messages in `elenco_vetro`.
- **Ship Control** (F4, above, with the periscope down, C): the maneuvering repeater in place of the underwater view. On
  the left the depth profile, on the right ordered against actual and the water under the keel.
- **Weapons** (F7, above, with the periscope down, C): on the left the weapons in the water (run, wire, mode, status,
  target) and the selected weapon; on the right the tubes, the load and the reload.
- **Chart** (F6, the panel below, A): pilot, projection and wakes as lights; waypoints and scale in the glasses; the
  target in its glass; the commands as drawn keyboard keys (`tasto_tastiera`), in two rows.

The plates of the Alfa (approved) have the same layouts with the Alfa's theme. The lettering on the plating is dark and
flat, like the nameplates of its consoles: `lamiera::Scritte` (`chiare` or `scure`, `scritte_per(battello)`) is the
last optional argument of `principale`, `secondaria`, `piede`, `testata_classificata` and `campo_vetro`. With the
default value the 688 stays as it was.

With the periscope up the view returns. The new piece is `quadro::profilo_quota` (C, `ProfiloQuota`). The samples of
the depth and of the measured bottom go from the oldest to the most recent at a regular interval; the bottom is 0 where
it is not measured. It draws:
- the depth scale on the left, in multiples of 50 m above the deepest point;
- the minutes below;
- the bottom, hatched, only where it is measured;
- the layer, dashed in cyan;
- periscope depth, dashed in green;
- the boat's trace.

The dimensions for the wiring are in `bozze_strumenti.cpp` (`radio`, `manovra`, `armi`, `carta_pannello`).

#### 2.9.6 The recognition book

`grafica/libretto` (docs/25, the user's choices of 29/10/2026), a variant B document over the view of the
Periscope (chapter C9 §2.16):
- **`sagoma`:** the class from the 3D model with `genera_sprite`, then the ink: solid black, the Bayer dither where the
  light falls (the lightest gray of the sprite), the outline always black. With `solo_vela` it keeps what lies above
  one third of the height (at least 3 m), cropped, with the anchor on the cut: the submarines' sail sits on the line;
- **`pagina`:** 210×340. The header with the section and “n/37”; the name (`originale.fnt`) and the subtitle; the
  profile and the three small views on dashed waterlines; displacement and length; the mast in the black box with
  “IDENTIFY SENDS IT TO THE RANGEFINDER”; markings, weapons, sensors, the radars in blue; the cross-reference to the
  Museum and the classification in red. The text is in `fosforo688_5x7.fnt`, which has hyphen, comma and semicolon
  (`incisione688_5` does not). It returns false if the text does not fit. With a filter active the header becomes the
  filter strip;
- **`striscia`:** the black filter strip, with the paper above: “FILTER: PACT / FRIGATE / LAUNCHERS” and on the right a
  given text (“12 PLATES”, “1/2”). “FILTER:” is left out if not everything fits; the rest is truncated with an
  ellipsis;
- **`scheda_filtro`:** the open filter card, on the same paper and in the same rectangle as the page. The header with
  the title in `originale.fnt` and how many plates pass (red if none); the side and the type between the arrows, gray
  on ALL; “WHAT I SEE” with a checkbox per tag, filled in pen (blue 1) if checked, and on the right how many plates
  would remain if it were checked, in gray if none. The cursor row is in reverse video. If the tags do not fit the list
  scrolls with the cursor: “5 MORE ABOVE” in place of the explanation, “5 MORE BELOW” at the bottom. The footer with
  the keys, in three lines at most;
- **the colors:** only EGA 0-15, so the page does not touch the palette of the view.

The “lights” plate (`pagina_luci`, C9 §2.17) has eight black frames with the COLREG patterns from the configurations
in `luci.toml`: the hull and masts in gray, the navigation lights as 3-pixel dots (white 15, red 12, green 10, amber
14, with a white core), the deck lights as single gray dots.

The large ONI-style plates, one per class, are made by `strumenti/libretto_tavole`, in `docs/ricerca/25_bozze/libretto/`.
The same tool makes the filter drafts: `pagina_filtro.png` (the Pact frigates with launchers),
`pagina_filtro_scorre.png` (the scrolling list) and `pagina_filtrata.png` (the page with the strip).


#### 2.9.7 The characters the fonts lack

The 1989 fonts and those of the stations (`originale`, `fosforo688`, `incisione688`, `stampino_urss`) have ASCII,
the Italian accented letters, the degree sign, the “times” sign and the section sign. The other letters are written
with their fallback (`Font::caratteri`, in `grafica/src/font.cpp`), which applies to every font:
- European letters in Latin transliteration: Æ AE, Ø O, ß ss, Š S, Ł L…;
- the typography of decorations and citations (29/10/2026):
  - low and high quotation marks become straight quotes, single quotes become apostrophes;
  - the ordinals ª and º become A and O, for example “DI 1A CLASSE” (Italian for “1st class”);
  - dashes become hyphens, the ellipsis three periods;
- the signs of the cards: ≥ and ≤ become “>=” and “<=”, ± “+-”, superscripts the digit, € “EUR”, the middle dot a
  period.

A letter with no glyph and no fallback comes out as “?”.

The title of the ceremony headers (`intestazione`, `grafica/cornici`) is at scale 2. If it does not fit between the
two emblems, like the long names of the Soviet medals, it goes to scale 1, and only as a last resort is it truncated.

## 3. Sources and confidence

| Element | Source | Confidence |
|---|---|---|
| Ship dimensions and shapes | dossier 01, period photographs, public drawings | medium-high per class (in each class report) |
| Consoles, colors, fonts | dossier 19 (photographs of the real stations) | medium |
| Horizon and refraction | standard atmospheric optics | high |
| Waves and foam | Pierson-Moskowitz, Monahan | high (the formulas) |
| Ship motion in a seaway | dossier 21 §7.2, calibrated on the DD-963 | medium |
| Foam streaks and spindrift by wind force | dossier 21 §9 | **ESTIMATE** |
| Phosphor persistence, glow and grain | dossier 25 §9, group 1 drafts | **ESTIMATE**, chosen by eye with the user |

## 4. Classic and Enhanced

The Classic has the graphics of the original brought to 640×480; the Enhanced has consoles, eyepieces, rough sea,
weather, damaged ships, effects. The same intact ships have the same kit sprites in both. The aesthetic finish (§2.9)
touches the menus and the screens of the remake, which are shared, and the Enhanced stations; the game screens of the
Classic do not change.

## 5. How it shows in the game

Everywhere: Volume 1, all chapters. The windowless previews are among the tools in `engine/strumenti`
(`anteprima_stazioni`, `anteprima_periscopio`, `anteprima_meteo`, `anteprima_spaccato`, `anteprima_cerimonia`,
`anteprima_albo_onore`, `anteprima_sagome`, `anteprima_simboli`, `anteprima_carta`, `anteprima_enciclopedia`,
`anteprima_serie`), with the plates in `extracted/` and in `tools/anteprime/`.
The drafts of the aesthetic finish are made by `bozze_estetica`, `bozze_sonar` (also with the real lines of
`tools/re/prove/cascate_esempio`) and `bozze_strumenti`, with `tools/estetica/bozze.py`, `bozze_strumenti.py` and
`prima_dopo.py`.
`anteprima_simboli <dati> <uscita.bmp> vga confronto` puts side by side the chart without and with the halo.

## 6. Calibration and tests

The tests are in `engine/test/`:
- `prove_grafica.cpp`: `modello:` “generated sprite against precomputed sprite” (§2.4), “periscope geometry”;
- `prove_stazioni_grafica.cpp`: `font:` “the original (FNT1) is drawn as its bits, with a-acute and section sign”,
  `temi delle stazioni:` “only indices 16-47, room lighting on the surfaces”, `pannelli di governo e armi:` “within the
  rectangle, areas with the commands of the key map”;
- `prove_vista_periscopio.cpp`: `palette:` “phosphors per mode and filters only on the indices of the view”,
  `mare mosso:` “Monahan foam, only below the horizon and inside the circle, more motion in heavy seas”;
- `prove_effetti.cpp`, `prove_effetti_asw.cpp`, `prove_artiglieria_grafica.cpp` (also `oculare:` “the head hit
  (dead, cracked) and nothing if intact”), `prove_meteo_grafica.cpp`;
- `prove_carta_vga.cpp` (also `carta VGA:` “theater place names, to scale, without overlaps or outside the area”),
  `prove_carta_enhanced.cpp`, `prove_simboli_carta.cpp`, `prove_sagome_armi.cpp`, `prove_cerimonia.cpp`,
  `prove_museo_grafica.cpp`; navigation of the Museum is separate, in `prove_museo_navigazione.cpp` (target
  `prove_museo`): real keyboard and mouse events go through `Finestra::eventi` up to the change of card. The same for
  the arrows of the surrounding screens in `prove_frecce_schermate.cpp` (target `prove_frecce`): one press is one step,
  short or long as it may be;
- the aesthetic finish: `prove_scala_cascata.cpp` (`scala delle cascate:` “Bayer dithering renders the mean of the
  fraction”, `scala delle cascate:` “the phosphor decays, traces without gaps and stays in its rectangle”),
  `prove_lamiera.cpp` (also “the list in the glass scrolls, and in the colors of the view nothing of the theme
  remains”, “the ceremony footer and the empty slot use only the ceremony ramps”), `prove_quadro.cpp` (also “the empty
  state stays in its rectangle, with the title lit”, “the depth profile stays in its area; the trace, the layer and
  periscope depth at their depths”), `prove_lamiera.cpp` (also “the dark lettering on the Alfa's beige does not use the
  light shade of the enamel; the light lettering stays as before”).

## 7. Known limits and planned work

- Distant intact ships (below 0.5 pixels per meter) and those of the Classic use the sprites precomputed every 5°:
  between one angle and the next the aspect jumps, but from afar little of it shows. The close ones in the Enhanced go
  in 1° steps (§2.3).
- The underwater appendages of surfaced submarines are seen only in violent surfacings and in sinkings.
- The cutaway has hand-drawn interiors only for the 688 and the Alfa; the other classes have a generic
  fit-out.
- The phosphor and the long scale apply only in the sonar stations: the Museum and the panels keep the short scale.
- **The variants by screen** (verified with the snapshots of 03/11/2026):
  - variant A, the plating: mission selection, sandbox settings, Museum; briefing and debriefing with B's documents
    (group 3);
  - variant B, wood and paper: roster, service record, showcase, Honor Roll and outcome, with the ceremony footer
    (group 4);
  - variant C, the “ANALYSIS ROOM” console: replay, statistics, series and comparison of the sandbox, and since
    03/11/2026 the God's-eye view (group 6: `quadro::consolle_vivo` and `quadro::riga_registro`).
- **Planned**: the touch-ups of the sonar draft (§2.9) and the Enhanced stations, one draft at a time.

## 8. References

- Code: `grafica/` (palette, tela, riscala, font, sprite, modello, periscopio, oculare, cielo, moto_navi, effetti,
  carta_vga, strati_meteo, sale, consolle, tema_stazioni, spaccato, cerimonia, ritratto, decorazioni, giornale, cornici,
  medaglioni, sagome_armi, simboli_carta, cartolina, cascata_firma, scala_cascata, lamiera, quadro, grafici_serie);
  `nucleo/onde.hpp`, `nucleo/geometria.hpp`; in the app `carta.cpp`, `interfaccia.cpp`, `sonar_enhanced.cpp`,
  `scelta_missione.cpp`, `regolazioni_sandbox.cpp`.
- Tools: `tools/navi/` (kit and models), `tools/pipeline/` (fonts, palette, export).
- Project: `docs/06_kit_navi.md`, `docs/10_danni_affondamento_esplosioni.md` §5, `docs/00_ROADMAP.md` (technical
  decisions on the graphics).
- Research: dossiers 19 (consoles), 20 (periscopes), 21 (weather and sea), 25 (simulator aesthetics) with the drafts in
  `docs/ricerca/25_bozze/indice.md`.
