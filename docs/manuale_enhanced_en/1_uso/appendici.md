# Appendices to Volume 1

## A. All the keys

The complete key reference: first the commands, then screen by screen and station by station. The tables are
generated and rebuilt at every change. The keys come from `data/motore/tasti_predefiniti.toml`, so they follow any
keys you have remapped (§2.9); the per-screen explanations come from `tools/pipeline/tasti_schermate.toml`. A test
(`manuale.py --controlla`) compares these tables with the code of each screen and flags any missing keys.

On an Italian keyboard `[` is AltGr+è and `]` is AltGr++; add Shift for the long step. The + alone is still the
engine order telegraph. This holds throughout the game: periscope, chart, Ekelund ranging, weapons, sonar, radio. The
on-screen labels still say `[` and `]`.

### A.1 The commands

Every command with its key. Many keys change meaning depending on the screen or station: the tables that follow tell
you how.

<!-- generato: tasti -->
| Command | Keys | What it does |
|---|---|---|
| `esci` | `Esc` | quits the game; in a choice, cancels it |
| `conferma` | `Enter`, `Keypad Enter` | confirms the current choice |
| `zona_avanti` | `Tab` | choice: next hotspot; Enhanced weapons: next field |
| `zona_indietro` | `Shift+Tab` | choice: previous hotspot |
| `cambia_ingrandimento` | `Down`, `Up` | periscope: 1.5x or 6x |
| `ingrandisci` | `I` | periscope: 6x; chart: zoom in |
| `riduci` | `O` | chart: zoom out |
| `compressione_piu` | `Page Up` | doubles the time compression |
| `compressione_meno` | `Page Down` | halves the time compression |
| `verita` | `V` | diagnostics: true class, range and AOB |
| `istantanea` | `F12` | saves the screen as BMP |
| `uscita_schermo` | `F10` | screen output: crisp, sharp bilinear, sharp bilinear with CRT (E9 §2.1) |
| `schermo_intero` | `Alt+Enter` | full screen or window, from any screen |
| `stazione_radio` | `F2` | Radio station (message archive; in the Enhanced the radio room) |
| `stazione_stato` | `F3` | Status station (damage control board) |
| `stazione_manovra` | `F4` | Ship Control station |
| `stazione_periscopio` | `F5` | Periscope station (Enhanced: the real periscopes) |
| `stazione_navigazione` | `F6` | Navigation station (chart) |
| `stazione_armi` | `F7` | Weapons station |
| `stazione_sonar` | `F8` | Sonar station |
| `stazione_centrale` | `F9` | Conn: quick status and menu (in the classic, stops time) |
| `pausa` | `P` | pause (Enhanced; in the classic, the Conn also stops time) |
| `tubo_1` | `R` | tube 1 |
| `tubo_5` | `A` | tube 5 (first auxiliary) |
| `tubo_7` | `M` | tube 7 (missiles) |
| `tubo_2` | (none) | tube 2 (Phase 3 weapons panel) |
| `tubo_3` | (none) | tube 3 |
| `tubo_4` | (none) | tube 4 |
| `tubo_6` | (none) | tube 6 |
| `pulsante_1` | `1` | station button 1 |
| `pulsante_2` | `2` | button 2 |
| `pulsante_3` | `3` | button 3 |
| `pulsante_4` | `4` | button 4 |
| `pulsante_5` | `5` | button 5 |
| `pulsante_6` | `6` | button 6 |
| `pulsante_7` | `7` | button 7 |
| `pulsante_8` | `8` | button 8 |
| `pulsante_9` | `9` | button 9 |
| `lancia` | `L` | fires the selected tube |
| `bersaglio` | `G` | TARGET: target selection |
| `siluro` | `S` | next wire-guided torpedo |
| `cerca` | `C` | classic: SEARCH; Enhanced: active seeker |
| `detona` | `D` | classic: DETONATE; Enhanced: shutdown |
| `punto_di_rotta` | `W` | chart: new waypoint |
| `cancella_punto` | `K` | chart: deletes the last waypoint |
| `proiezione` | `J` | chart: N-minute projection |
| `sfondo` | `B` | chart: background without bathymetry (Enhanced: chart style) |
| `mate` | `T` | chart: MATE tool of the TMA |
| `filo_sinistra` | `Z` | wire-guided torpedo: course -10 degrees |
| `filo_dritta` | `X` | wire-guided torpedo: course +10 degrees |
| `taglia_filo` | `Y` | torpedo: cuts the wire |
| `variante_arma` | `Ctrl+V` | Enhanced weapons: next weapon from the rack into the selected tube |
| `enciclopedia` | `F1` | the Museum from the menu; in a mission the encyclopedia entry (Enhanced) |
| `valore_meno` | `[` | chart: minutes -1; Enhanced Weapons: previous value; the 688's Ship Control: maximum angle -5°. On an Italian keyboard AltGr+è |
| `valore_piu` | `]` | chart: minutes +1; Enhanced Weapons: next value; the 688's Ship Control: maximum angle +5°. On an Italian keyboard AltGr++ |
| `telegrafo_avanti` | `+`, `=`, `Keypad +` | engine order telegraph one step ahead |
| `telegrafo_indietro` | `-`, `Keypad -` | engine order telegraph one step astern |
| `timone_sinistra` | `Keypad 4` | rudder one step left |
| `timone_dritta` | `Keypad 6` | rudder one step right |
| `timone_centro` | `Keypad 5` | rudder amidships |
| `barra_su` | `Keypad 8` | dive planes up (Enhanced: depth -15 m) |
| `barra_giu` | `Keypad 2` | dive planes down (Enhanced: depth +15 m) |
| `barra_zero` | `Keypad 0` | planes to zero: holds depth |
| `pilota_automatico` | `.`, `Keypad .` | autopilot |
| `periscopio` | `U` | periscope up or down |
| `antenna` | `N` | antenna up or down |
| `stadimetro` | `H` | periscope: target range from the mast height |
| `quota_periscopica` | `Ctrl+P` | periscope depth |
| `quota_150_piedi` | `Ctrl+1` | 150 feet |
| `emersione_emergenza` | `Ctrl+E` | emergency surface |
| `posati` | `Ctrl+F` | Enhanced: bottom the boat |
| `immersione_emergenza` | `Ctrl+D` | Enhanced: emergency dive, ahead full to safe depth |
| `boksit_rotta` | `Ctrl+B` | Alfa: Boksit, course mode (manual, automatic, program) |
| `boksit_quota` | `Ctrl+U` | Alfa: Boksit, depth mode (manual, automatic, program) |
| `boksit_tappa` | `Ctrl+T` | Alfa: Boksit, the program from the chart waypoints |
| `tan` | `Ctrl+N` | Alfa: Tan, automatic trim on or off |
| `sfoga` | `Ctrl+G` | Enhanced: opens the main ballast tank vents (on the Alfa, ПОКС) |
| `compensa_piu` | `Ctrl+K` | Enhanced: floods half a cubic meter into the trim tanks (on the Alfa, ПОКС) |
| `compensa_meno` | `Ctrl+J` | Enhanced: pumps half a cubic meter out of the trim tanks (on the Alfa, ПОКС) |
| `akkord_designa` | `Ctrl+A` | Alfa: Akkord, designates the current target in a free slot |
| `akkord_1` | `Ctrl+5` | Alfa: Akkord, selects target 1 |
| `akkord_2` | `Ctrl+6` | Alfa: Akkord, selects target 2 |
| `akkord_3` | `Ctrl+7` | Alfa: Akkord, selects target 3 |
| `bqs15` | `Ctrl+M` | 688: BQS-15, the mine-avoidance sonar on or off |
| `radar_giocatore` | `Ctrl+R` | Enhanced: the boat's radar, surfaced or with the mast up at periscope depth |
| `punto_nave` | `Ctrl+O` | chart, realistic navigation: the fix menu (Transit, Omega, stars...) |
| `aiuto_comandi` | `F11` | the commands screen, from any station |
| `muto` | `Ctrl+Q` | classic: sound off or on, like Ctrl-Q in 1989 (Ctrl+N: without samples) |
| `registro_messaggi` | `Ctrl+L` | Enhanced: the shipboard message log, from any station |
| `intercettazione` | `Ctrl+W` | Enhanced: the sonar intercept page (WLR-9), from any station |
| `quadro_fondale` | `Ctrl+H` | Enhanced: the bottom picture page at Navigation (fathometer, bow section, returns), from any station |
| `libretto` | `Ctrl+Z` | Enhanced: the recognition book beside the Periscope view, from any station (Tab pages, Enter identifies the target, [ ] mast height by hand, Z X the AOB) |
| `osserva_aob` | `Space` | Enhanced, recognition book open: the set angle on the bow goes to the TMA, with the periscope raised |
| `guida_punto` | `Ctrl+I` | chart: DIRECT, the selected wire-guided torpedo toward a point |
| `silenzio_a_bordo` | `Ctrl+S` | Enhanced: rig for ultra-quiet (slower, silent reloads) |
| `carta_evento` | `E` | Enhanced chart: timed event at the boat's position |
| `carta_aggancia` | `F` | Enhanced chart: snaps the ruler end to the boat or to the nearest contact |
| `carta_ekelund` | `Q` | Enhanced chart: Ekelund ranging |
| `carta_pulisci` | `Ctrl+X` | Enhanced chart: clears the overlay (strokes, lines, events, datum) |
<!-- fine: tasti -->

<!-- generato: tasti_schermate -->
### A.2 Classic or Enhanced (first launch only)

| Keys | What it does |
|---|---|
| `Left`, `Right` | the left panel (Classic) or the right one (Enhanced) |
| `1`-`2` | 1 Classic, 2 Enhanced |
| `Enter`, `Keypad Enter` | confirmation |
| `Esc` | exits the game |
| click | selects the panel, a second click confirms; the footer buttons |

### A.3 Mission selection

The game options and the switching keys work on all three tabs (ch. 1, §1.5).

**On all tabs**

| Keys | What it does |
|---|---|
| `O` | game mode: Enhanced or Classic (also by clicking the first button at the top); the choice is kept in the preferences |
| `R` | the next tab: original missions, quick mission, editor |
| `P` | type a code: game, quick mission or sandbox (§11.4, §12.7) |
| `V` | the sandbox, the AI on a slide, on the selected mission: the settings, then the game with no player (§12); on the editor tab it works like G |
| `Tab` | 1989 or modern stations (§1.4) |
| D | period chart or true bathymetry (also `[` and `]`, where the keyboard has them); every options row can also be clicked |
| `K` | enemies (air ASW and guns): easy, normal, realistic, perceived threat |
| `S` | the crew's sonar operator: none, recruit, average, expert |
| `N` | navigation: perfect, realistic, or realistic with GPS 1990+ (ch. 5) |
| `M` | menu music: the Enhanced theme in FM or with the MT-32 (WAVs rendered from the user's ROMs, where present), the 1989 titles in AdLib, Tandy or Covox, or off (§1.6) |
| `A` | the intro video: always, the first time, never (§1.5) |
| `L` | the game language, Italian or English (Lingua / Language): it is kept in the preferences |
| `F1` | the Museum |
| `C` | the Captains' Roster |

**Original missions**

| Keys | What it does |
|---|---|
| `Up`, `Down` | the mission above or below |
| `1`-`9` | the mission on that row |
| `Left`, `Right` | the boat: 688 on the left, Alfa on the right (if the mission has both) |
| `W` | weather for the theater and season, or sea state 3 and clear |
| `Enter`, `Keypad Enter` | the selected mission: opens the briefing |
| `Esc` | exits the game |
| click | selects the mission in the boat's column; on the tab labels, the tab; in the footer, confirms or exits |

### A.4 Mission selection: quick mission

The keys for all tabs (above) also work here.

| Keys | What it does |
|---|---|
| `Up`, `Down` | the parameter above or below |
| `Left`, `Right` | the parameter value; on the seed row, a new seed |
| `W` | weather for the theater and season, or fixed |
| `E` | opens the generated mission in the editor |
| `Enter`, `Keypad Enter` | plays the mission; on the code row, type a code |
| `Esc` | exits the game |
| click | selects the parameter; in the footer, plays or exits |

### A.5 Mission selection: editor

The keys for all tabs (above) also work here.

| Keys | What it does |
|---|---|
| `Up`, `Down` | the row: new mission, from an original, the ready-made AI slides (in green, §12.8), the saved missions |
| `Left`, `Right` | on the “from an original” row: which mission to convert |
| `Enter`, `Keypad Enter` | opens the editor on the selected row; on a ready-made slide, its settings |
| `G` | plays the saved mission at once, without opening the editor; on a ready-made slide, its settings |
| `I` | imports a package |
| `Esc` | exits the game |
| click | selects the row, a second click opens it; in the footer, opens or exits |

### A.6 Mission selection: code

After P, on any tab (§11.4).

| Keys | What it does |
|---|---|
| the keyboard (typing) | the code's letters, digits and hyphens |
| `Backspace` | deletes the last character |
| `Enter`, `Keypad Enter` | reads the code: a quick mission goes to its tab, a game starts at once, a sandbox code reopens the settings already filled in |
| `Esc` | cancels |

### A.7 Sandbox: settings

After V in mission selection (§12.3).

| Keys | What it does |
|---|---|
| `Up`, `Down` | the row |
| `Left`, `Right` | row value |
| `Enter`, `Keypad Enter` | starts the game with no player |
| `S` | a series of 10 seeds with no window, then its screen (§12.8) |
| `Tab`, `Shift+Tab` | the second page, the God's-eye slide's scheduled interventions (also by clicking the tab at top right); Tab or Esc go back to the settings |
| `Esc` | back to mission selection |
| click | selects the row, a second click changes the value; in the footer, starts (right), runs the series (center) or goes back (left) |

### A.8 Captains' Roster

| Keys | What it does |
|---|---|
| `Left`, `Right` | the previous or next name card |
| `Up`, `Down` | the row above or below |
| `Enter`, `Keypad Enter` | puts the selected captain in command; on the empty card, a new career. In the form: the next field; on the last one, opens the service record |

**The new career form**

| Keys | What it does |
|---|---|
| `Tab` | the next or previous field (also Up and Down; Left and Right change the choice; every box can be clicked) |

| Keys | What it does |
|---|---|
| `F` | the captain's service record |
| `B` | the achievement board (with no captain selected, the global one) |
| `O` | the honor roll |
| `S` | cumulative statistics (with no captain selected, the global ones) |
| E or Backspace | deletes the selected captain's career: the first time it asks for confirmation, the second is final (also with the footer buttons); Esc cancels it |
| `Esc` | cancels the deletion, or returns to the menu |
| click | selects a card, a second click works like Enter; in the footer: menu, honor roll (service record with a captain), statistics, Enter |

**New career**

| Keys | What it does |
|---|---|
| the keyboard (typing) | the name |
| `Backspace` | deletes the last letter of the name |
| `Up`, `Down` | the field: name, navy, short or full career, leniency |
| `Left`, `Right` | field value |
| `Enter`, `Keypad Enter` | creates the career |
| `Esc` | cancels |

### A.9 Service record

| Keys | What it does |
|---|---|
| `Left`, `Right` | the page: cover, service history, fitness reports, decorations, disciplinary actions |
| `Enter`, `Keypad Enter` | the next page |
| `Up`, `Down` | scrolls the text; in the fitness reports, the mission above or below |
| `P` | in the fitness reports: the replay of the selected mission, if any |
| click | the footer buttons: back, replay, previous and next page |
| `Esc` | back to the roster |

### A.10 Achievement board

| Keys | What it does |
|---|---|
| `1`-`7` | the tab: tactical, stealth, technical, historical, career, editor, hidden |
| `Tab`, `Shift+Tab` | the next or previous tab |
| `Left`, `Right`, `Up`, `Down` | the medallion |
| `G` | the captain's achievements or the global ones |
| click | selects the tab or the medallion; the footer buttons: back, captain or global, next tab |
| `Esc` | goes back |

### A.11 Honor roll

| Keys | What it does |
|---|---|
| `1`-`3` | the tab: best missions, best careers, historical captains |
| `Tab`, `Shift+Tab` | the next or previous tab |
| `Up`, `Down` | scrolls the roll |
| click | selects the tab from its label |
| `Esc` | goes back |

### A.12 Cumulative statistics

Two pages: the statistics (habits, weapons, the theater map) and the feats (ice, night, trailing, rescue, recognition, mines, air ASW, weapons and navigation).

| Keys | What it does |
|---|---|
| `1`-`2` | the page: 1 statistics, 2 feats |
| `Tab`, `Shift+Tab` | the next or previous theater; from the feats, back to the statistics |
| click | on the map: the next theater; in the footer: another theater (from the feats: the statistics) or back |
| `Enter`, `Keypad Enter`, `Esc` | goes back |

### A.13 Museum

| Keys | What it does |
|---|---|
| `Left`, `Right` | the adjacent section, one per keypress; after the last one, back to the first |
| `Up`, `Down` | the entry (held, it scrolls); in the index, the section |
| `Enter`, `Keypad Enter` | opens the section index; from the index, opens the selected section |
| `Tab`, `Shift+Tab` | the entry's next or previous image |
| `Page Up`, `Page Down` | turns the text page (“(CONTINUED) 1/3”) |
| `L` | Italian or English |
| `1`-`9` | opens the entry of the reference with that number |
| `Esc` | closes the index; otherwise back to the previous entry; from the first one, leaves the Museum |
| click | `<` and `>`: the adjacent section; the section name: the index; a row: the entry, or in the index the section; the footer buttons: back, the image, the text page |

### A.14 Briefing

| Keys | What it does |
|---|---|
| `1`-`8` | turns a chart information layer on or off |
| `9` | all layers, or none |
| `Tab` | opens or closes the teletype orders |
| `Shift` held | the teletype prints six times faster |
| `Up`, `Down` | with the orders open, the previous or next page (“(CONTINUED) n/m”, “(END)”) |
| the arrow keys | pan the chart (with the orders closed) |
| `I`, `O` | zooms the chart in or out |
| mouse wheel | over the chart, zooms it in or out around the point under the cursor; dragging pans the chart |
| `F7` | the torpedo room: the loadout (ch. 6) |
| `Enter`, `Keypad Enter` | puts to sea |
| `Esc` | declines the mission and returns to mission selection |
| click | turns a layer on or off from the layers panel; in the footer, the three buttons |

### A.15 Torpedo room

| Keys | What it does |
|---|---|
| `Up`, `Down` | the weapon in the depot |
| `Left`, `Right` | Right adds it (to the racks, the VLS tubes or the decoys), Left removes it |
| `1`-`6` | loads it into that tube, or removes it if it is already there |
| `C` | opens the list of loadouts by mission (also by clicking the loadout button): the arrow keys and Enter or a click on the row apply it, Esc or a click outside close it without changes |
| `Tab`, `Shift+Tab` | the next loadout |
| `S` | applies the selected loadout |
| `X` | empties everything |
| `D` | the original's default load |
| `Enter`, `Keypad Enter` | puts to sea; with warnings, asks for confirmation (Enter sails, Esc stays) |
| `Esc` | back to the briefing |
| click | selects the weapon in the depot; in the footer, the buttons; in the list, the row |

### A.16 At sea

The keys that work from any station, one per command, are in table A.1; here are the ones that change with
the station. The digits are the station buttons. Chapters 2-7 explain each command.

**From any station**

| Keys | What it does |
|---|---|
| `F2`-`F9` | the station (ch. 2); also closes target selection |
| `P` | pause |
| `Page Up`, `Page Down` | doubles or halves time compression |
| `Esc` | cancels the current selection; closes the log, the fix menu, the sonar library; unpauses; otherwise leaves the mission |
| `F11` | this command screen, on the station's tab: F11 or Esc closes it |
| the ship control keys | rudder, telegraph, depth, autopilot, periscope, antenna, emergencies (table A.1) |
| `R`, `A`, `M` | selects tube 1, 5 or 7 (missiles) |
| `L` | fires from the selected tube |
| `S` | next wire-guided torpedo |
| `G` | TARGET: stops time to pick the target from the marks in the view (at the periscope) or on the chart |
| `Ctrl+S` | rig for ultra-quiet, with realistic reloading (ch. 6) |
| `F1` | Enhanced: the encyclopedia card for what you are looking at |
| `V` | contact diagnostics: true class, range and AOB |
| `F12` | saves a screenshot |
| `Alt+Enter` | full screen or window, from any screen |
| `F10` | screen output: crisp, soft, soft with the CRT scan lines |
| `Ctrl+L` | Enhanced: the ship's message log |
| `Ctrl+R` | Enhanced: own-ship radar, surfaced or with the mast up |
| `Ctrl+G` | Enhanced: opens the main ballast tank vents, to go back under after an emergency blow (§2.5) |
| `Ctrl+K`, `Ctrl+J` | Enhanced: floods or pumps out half a cubic meter in the trim tanks (§2.5) |
| `Ctrl+M` | Enhanced, 688: the BQS-15 mine-detection sonar |
| `Ctrl+W` | Enhanced: intercept and torpedo warning page, at the Sonar station |
| `Ctrl+H` | Enhanced: bottom display page, at the Navigation station (§5.5); again, or Esc, closes it |
| `Ctrl+Q` | Classic: sound off or on, like Ctrl-Q in 1989 |
| `Ctrl+N` | Classic: sound without samples, like Ctrl-N in 1989; Enhanced, Alfa: the Tan |

**Target selection (after TARGET)**

| Keys | What it does |
|---|---|
| the letters | the mark with that letter |
| `Tab`, `Shift+Tab` | next or previous mark, including those without a letter |
| click | the mark nearest the click, and selection closes |
| `Enter`, `Keypad Enter` | confirms; Esc with no target |

**Alfa (Enhanced), from any station**

| Keys | What it does |
|---|---|
| `Ctrl+B`, `Ctrl+U` | Boksit: course or depth mode (manual, automatic, program) |
| `Ctrl+T` | Boksit: program from the chart waypoints |
| `Ctrl+A` | Akkord: designates the target in a free slot |
| `Ctrl+5`, `Ctrl+6`, `Ctrl+7` | Akkord: selects target 1, 2 or 3 |

**Status (F3)**

| Keys | What it does |
|---|---|
| `Tab`, `Shift+Tab` | the enlarged compartment, one after another, then automatic selection |
| `1`-`5` | Enhanced: 1 seals the compartment shown, then shuts it at once; with doors shut, reopens; 2 and 3 select a system, 4 moves it to the top of the repairs; 5 the screen's next sheet (§7.3) |
| click | Enhanced, 688: on a compartment, puts it in the lens, again goes back to the hardest hit; a door light seals, shuts at once or reopens; on a system, selects it, again moves it to the top of the repairs; FLOODING and FIRE show the worst compartment; SURFACE takes two clicks; the wheel scrolls |
| click | Enhanced, Alfa: on a compartment or a channel it takes the on-board television there; a door key shuts at once or reopens; on a plant lamp or a register row it selects the system, again it moves it to the top of the repairs; SURFACE takes two clicks; the wheel scrolls |

**Ship Control (F4)**

| Keys | What it does |
|---|---|
| `+`, `=`, `Keypad +`, `-`, `Keypad -` | engine order telegraph, one step ahead or back: this sets speed |
| `Keypad 4`, `Keypad 6`, `Keypad 5` | rudder: left, right, amidships |
| `Keypad 8`, `Keypad 2`, `Keypad 0` | depth: shallower, deeper, hold this one (Enhanced: in 15 m steps) |
| `Ctrl+P` | periscope depth |
| `Ctrl+1` | 150 feet |
| `.`, `Keypad .` | autopilot along the chart waypoints |
| `Ctrl+E` | emergency surface |
| `Ctrl+D` | Enhanced: emergency dive, all ahead flank to safe depth |
| `Ctrl+F` | Enhanced: bottom the boat |
| `1`-`9` | Enhanced: the engine order telegraph bells, from back full (1) to stop (4) to flank (9) |
| `[`, `]` | Enhanced: the maximum diving angle, 5° at a time |
| `Tab`, `Shift+Tab` | Enhanced: the sheet on the screen (profile, orders, tanks, screw, log) |
| click | Enhanced, 688: on a dial it orders that value, on the telegraph that bell, on the rudder indicator that much rudder; drag the right yoke around for the rudder, the left one up and down for the diving angle; pull the red levers down to blow all the tanks; on the trim scale it orders that many tons |
| mouse wheel | Enhanced, 688: turns the knob or the dial under the pointer: course, depth, speed, maximum angle, telegraph, yokes; the order goes out when the hand stops (Shift: longer steps) |
| click, wheel | Enhanced, Alfa: on a dial it orders that value, on the telegraph that bell; the single lever is dragged forward to dive, back to rise, sideways to turn, and a touch is one step; the mode keys choose manual, automatic or program; the cover of BLOW opens at the first click and blows at the second; the wheel turns the knob or the dial under the pointer |

**Periscope (F5)**

| Keys | What it does |
|---|---|
| `U` | raises or lowers the periscope, from any station |
| `Left`, `Right` | trains the periscope (Shift faster; slower at high magnification) |
| `Up`, `Down` | Enhanced: raise and lower the line of sight, to search for aircraft; it stops at the spring detents |
| `Down`, `Up` | Classic: 1.5× or 6×; Enhanced, from other stations: next magnification |
| `I` | magnification (Enhanced: the next one, like button 3) |
| `1`-`7` | Enhanced: the other periscope, raise or lower, magnification, view mode, photo, filter (§4.1); on the Alfa, the vertical camera (§4.4) |
| click | Enhanced: dragging the view moves it by hand; on the tape and the circle it brings the line of sight there, on a contact's letter it designates the target (tape) or centers it (circle); keys, handles, knobs, quadrant, handwheel, lamps and the screen's rows give their command |
| mouse wheel | Enhanced: on the view it magnifies; on the tape and the circle it trains, on the quadrant and the left handle it raises the line of sight, on the stadimeter it moves the ghost image or the height, on the knobs it changes filter or sight mode |
| `Tab`, `Shift+Tab` | Enhanced: the screen's page (masts, contacts, ESM, looks) |
| `H` | stadimeter; with split-image rangefinders, opens the ghost image, then reads the range (§4.3) |
| `[`, `]` | split-image stadimeter: moves the ghost image 2% (Shift 10%); 688, with the stadimeter closed: the height on the dial by 1 m (Shift 5 m) |
| `Shift` held | faster training and stadimeter; longer steps in the chart tools |

**Periscope: the recognition book (Enhanced, §4.3)**

| Keys | What it does |
|---|---|
| `Ctrl+Z` | opens or closes the book beside the view; from another station, goes to Periscope |
| `Tab`, `Shift+Tab` | next or previous plate |
| `Enter`, `Keypad Enter` | IDENTIFY: the plate's class to the designated target, its mast height to the dial |
| `[`, `]` | with the stadimeter closed: dial height by hand, 1 m (Shift 5 m) |
| `Z`, `X` | angle on the bow, 10° port or starboard |
| `Space` | with the periscope up: angle on the bow goes to TMA |
| `F` | opens or closes the filter card (side, type, "what I see"); when closed, Tab pages only through matching plates |
| `Esc` | closes the filter card, then the book |

**Periscope: the recognition book filter card (Enhanced, §4.3)**

| Keys | What it does |
|---|---|
| `Up`, `Down` | row: side, type, labels (the list scrolls) |
| `Left`, `Right` | previous or next side or type, by way of ALL |
| `Enter`, `Keypad Enter`, `Space` | next value, or checks and unchecks the box |
| `Backspace` | resets the row to ALL |
| `F`, `Esc` | close the card; the arrows go back to the periscope |

**Navigation: the chart (F6; on the Alfa, the Sozh)**

| Keys | What it does |
|---|---|
| `I`, `O` | zooms in or out |
| `W` | new waypoint: arrows or click move the cursor, Enter places it, Esc cancels; up to nine |
| `K` | deletes the last waypoint (from other stations too) |
| `J` | own-ship and target projection N minutes ahead |
| `[`, `]` | projection minutes |
| `B` | Classic: plain background; Enhanced: chart style |
| `1`-`3` | all trails, the target's trail, the drawn projection |
| `4`-`9` | Enhanced: ruler, bearing lines, rings, marks, CPA, time-bearing panel (§5.3) |
| `E` | Enhanced: a time-stamped event at own-ship position |
| `Q` | Enhanced: Ekelund ranging |
| `T` | TMA MATE: arrows course and range, Shift with Up and Down speed |
| `Ctrl+X` | Enhanced: clears the overlay (legs, lines, events, datum) |
| `Ctrl+O` | realistic navigation: fix menu; the digit selects the fix |
| `Ctrl+I` | DIRECT: the selected wire-guided torpedo to a point (arrows or click, Enter) |
| click | Enhanced: on a contact it designates the target, elsewhere, dragging, it moves the sheet; keys, tools in the tray, lamps, tabs and rows on the screen give their command |
| mouse wheel | Enhanced: on the sheet it zooms in or out around the point under the pointer; on the knobs it changes the scale or the minutes |
| `Tab`, `Shift+Tab` | Enhanced: the page of the plotting screen (contacts, route, ship, weather, the open tool) |

**Navigation: the bottom display (Ctrl+H)**

| Keys | What it does |
|---|---|
| `1`-`4` | Enhanced: one fathometer ping, next interval, full or low power, soundings on the chart (§5.5) |
| `Esc` | closes the page, not the game |

**Chart: ruler (4)**

| Keys | What it does |
|---|---|
| the arrow keys | move the active end (Shift faster); click works too |
| `Tab`, `Shift+Tab` | switches ends |
| `F` | snaps the end to own ship or the nearest contact |
| `Enter`, `Keypad Enter` | fixes the leg on the overlay; K removes the last one |

**Chart: marks (7)**

| Keys | What it does |
|---|---|
| the arrow keys | move the cursor (click works too); Shift with Up and Down, the area radius |
| `Tab`, `Shift+Tab` | affiliation |
| `[`, `]` | type: subsurface, surface, air, note, cross, area |
| `Enter`, `Keypad Enter` | places the mark and opens its label; K removes the last one |
| the keyboard (typing) | mark label (Enter or Esc closes it) |
| `Backspace` | deletes the last letter of the label |

**Chart: Ekelund ranging (Q)**

| Keys | What it does |
|---|---|
| the arrow keys | course and range (Shift faster) |
| `[`, `]` | speed, half a knot at a time |
| `Enter`, `Keypad Enter` | passes the solution to the MATE |

**Weapons (F7)**

| Keys | What it does |
|---|---|
| `1`-`7` | selects the tube |
| `8`, `9` | Enhanced: depth of the selected torpedo over the wire, 15 m shallower or deeper |
| `Tab`, `Shift+Tab` | Enhanced: tube settings field |
| `[`, `]` | Enhanced: field value |
| `Ctrl+V` | Enhanced: next weapon from the racks into the selected tube |
| `Z`, `X` | wire-guided torpedo 10° left or right (from other stations too) |
| `C` | Classic: SEARCH; Enhanced: active seeker |
| `D` | Classic: DETONATE; Enhanced: shutdown |
| `Y` | Enhanced: cuts the wire |

**Weapons (F7): the missile firing page (Enhanced)**

| Keys | What it does |
|---|---|
| `Up`, `Down` | console row (source, mode, box, mission...) |
| `Left`, `Right` | row value |
| `Shift+L` | raises or lowers the FIRE cover |
| `L` | launch, only with the cover up and the tube ready (RDY); otherwise the reason it is refused |
| `I`, `O` | firing chart scale |
| `C` | recenters the firing chart |
| `Tab`, `Shift+Tab` | back to the torpedo page |
| click | on a row, selects it; on the selected row, changes the value; on FIRE, launches |

**Sonar (F8)**

| Keys | What it does |
|---|---|
| `1`-`4` | filter, active ping, stream or retrieve the towed array, ANALYZE |
| `5`-`9` | Enhanced: sensor, LOFAR beam, integration, AUTO, cursor mode: readout, delta, harmonic, DEMON, LINES, HISTORY (§3.3-3.4) |
| the arrow keys | Enhanced: cursor, up and down in time, left and right in frequency (Shift faster); in DEMON mode shaft and blades, in LINES mode the line, in HISTORY mode the time |
| `Z`, `X` | Enhanced: manually trained beam, 5° left or right |
| `Tab`, `Shift+Tab`, `[`, `]` | Enhanced: field and value (floor, ceiling, palette, time scale, library Doppler, own-ship line mask; in 1989 mode, phosphor persistence) |
| `I`, `O` | Enhanced: zooms the LOFAR in or out in frequency |
| `T` | Enhanced: a new tracker on the selected beam |
| `K` | Enhanced: removes the tracker being followed |
| `F` | Enhanced: locks or releases the vernier on the cursor line; in DEMON mode the series found, in LINES mode the vernier on the selected line, in HISTORY mode “when it appeared” |
| `Q` | Enhanced: headphone mode |
| `E` | Enhanced: records the beam audio to a WAV file |
| `W`, `J` | Enhanced: an annotation on the waterfall at the cursor; removes the last one |
| `S`, `Y`, `C` | Enhanced: saves the spectrum to a slot; next slot; comparison (§3.9) |
| `B` | Enhanced: opens or closes the reference library |
| `Enter`, `Keypad Enter` | Enhanced: removes the library spectrum overlaid on the LOFAR |
| click | Enhanced, 688: on the bearing waterfall points the beam, on the LOFAR moves the cursor, on the DEMON the shaft line, on the contact list picks the tracker to follow; keys, sensor lamps and fields can be pressed; knobs turn left or right |
| mouse wheel | Enhanced, 688: zooms the LOFAR, moves the beam on the bearings, turns the knob under the pointer, scrolls the library |
| the trackball, dragged | Enhanced, 688: moves the cursor; a single tap changes its mode |
| click | Enhanced, Alfa: on the round tube it steers the beam, on a tracker's tag it follows it; on the LOFAR it places the cursor, on the DEMON the shaft, on the contact list it selects the tracker to follow; keys, lights and display values are pressed, the knobs turn left or right |
| mouse wheel | Enhanced, Alfa: zooms the LOFAR, moves the cursor on the handwheel, turns the knob under the pointer, scrolls the library |
| the handwheel, dragged | Enhanced, Alfa: moves the cursor; a single tap changes its mode |

**Sonar: reference library (B)**

| Keys | What it does |
|---|---|
| `Tab`, `Shift+Tab` | tab |
| `Up`, `Down` | entry |
| `Enter`, `Keypad Enter` | overlays the entry on the LOFAR |

**Radio (F2)**

| Keys | What it does |
|---|---|
| `1`-`4` | Classic: periscope, antenna, previous and next message |
| `1`-`9` | Enhanced: antenna, floating wire, previous and next message, orders only, transmission type, transmit, satellite download (688), SLOT buoy (§4.7) |
| `[`, `]` | Enhanced: SLOT buoy delay |
| `Enter`, `Keypad Enter` | Enhanced: checks the authentication of the selected message |
| `Tab`, `Shift+Tab` | Enhanced: the terminal's sheet (traffic, on the air, antennas, intel, sent) |
| click | Enhanced: on an ESM peak, bearing or line chooses that radar, on the bands filters the register; on the paper or the terminal chooses the message, on the rules of engagement the one that gave them; the selector says what to transmit; the red guard opens at the first click and transmits at the second; POINT turns the periscope to the chosen radar |
| mouse wheel | Enhanced: scrolls the teletype paper (Shift faster), the radars, the messages, the seconds of the ESM trace; turns the selector and the delay knob |

### A.17 At sea, in the sandbox

The God's-eye view (§12.5): the spectator watches and does not command. It is the replay chart while the game runs on, with the AI log and the selected unit's card on the right. The game ends by itself at the chosen duration or at the outcome; then comes the debriefing with all the events and the truth, outside the career.

| Keys | What it does |
|---|---|
| `P` | pause |
| `Page Up`, `Page Down`, `+`, `=`, `Keypad +`, `-`, `Keypad -` | doubles or halves time compression, up to 256× |
| `V` | the view: the truth, the NATO picture, the Pact picture, the selected unit's picture; the log filter follows the side |
| `C` | in one side's picture, the truth of the others grayed underneath, for comparison |
| `Tab`, `Shift+Tab` | the next or previous unit (not weapons) |
| `S` | the chart follows the selected unit |
| `Left`, `Right` | the previous or next event in the filtered log (held, it repeats); after the last one, back to live |
| `Enter`, `Keypad Enter` | back to live after looking back |
| `I`, `O` | zooms the chart in or out |
| mouse wheel | over the chart, zooms it in or out around the point under the cursor |
| `G` | the God's-eye slide interventions panel (§12.5): the group, the intervention, the unit or the point (a click on the chart), the parameters, when; Tab cycles, the arrow keys change the value, Enter selects, Esc goes back (from the first step it closes the panel) |
| `Backspace` | undoes the last intervention given from the panel: the game is replayed from the start without it |
| `Esc` | leaves the game (with the panel open, goes back within the panel) |
| click | on the timeline, looks back to that moment (NOW returns to live); on the top row of the log, the filter by side (left) and by type (right); NOW at the right of the time strip and the three footer buttons (END, COMPARE, NOW); on a log row, the chart goes to the event and selects the unit; on the card title, follows the unit; dragging pans the chart |
| `Shift` held | held while clicking a log row: time also jumps to that event |

### A.18 Debriefing

| Keys | What it does |
|---|---|
| `Left`, `Right` | the previous or next event |
| `Enter`, `Keypad Enter` | the next event; from the outcome, the ACINT report (if any) or closes |
| `E` | goes to the outcome |
| `Tab` | all events, or highlights only |
| `V` | the truth (units as they really were, events not known at the time) or the shipboard picture |
| `I`, `O` | zooms the chart in or out |
| mouse wheel | over the chart, zooms it in or out around the point under the cursor |
| `R` | resumes the mission from the selected event (Enter confirms, Esc cancels) |
| `P` | the full replay |
| `S` | the mission statistics |
| `Esc` | closes the debriefing |
| click | the four footer buttons (Esc, R, P, E); a list row goes to that event; dragging pans the chart |

### A.19 Outcome

| Keys | What it does |
|---|---|
| `Enter`, `Keypad Enter` | the next page (report, decorations, promotions); from the last one, closes |
| `Esc` | the previous page; from the first one, back to the debriefing |
| click | the two footer buttons: back (or the debriefing) and forward (or end) |

### A.20 Mission statistics

Two pages: the mission report and its feats (ice, night, trailing, rescue, recognition, mines, air ASW, weapons and navigation).

| Keys | What it does |
|---|---|
| `Tab`, `Shift+Tab` | the report or the feats |
| click | in the feats footer: the report or back |
| `Enter`, `Keypad Enter`, `Esc` | back to the debriefing |

### A.21 Sandbox statistics

S from the spectator's debriefing (§12.6).

| Keys | What it does |
|---|---|
| `Tab` | the next or previous tab |
| `Up`, `Down` | scrolls the table |
| `Enter`, `Keypad Enter`, `Esc` | back to the debriefing |
| click | on the tab labels, the tab; on a row with a time, the replay from that moment |

### A.22 Sandbox series

After S in the settings, or with --serie (§12.8).

| Keys | What it does |
|---|---|
| `Tab` | the page: outcomes, by side, histograms |
| `Up`, `Down` | by side: scrolls the table; histograms: the quantity to show |
| `Enter`, `Keypad Enter`, `Esc` | back to the settings |
| click | on the tab labels, the page; in the footer, the next page or back; in the histograms, on a game's bar, its replay |

### A.23 Replay

| Keys | What it does |
|---|---|
| `P` | pauses or resumes |
| `Page Up`, `Page Down`, `+`, `=`, `Keypad +`, `-`, `Keypad -` | doubles or halves the speed |
| `Left`, `Right` | jumps 30 s back or forward (held, it repeats) |
| `Tab`, `Shift+Tab` | the next or previous event |
| `G` | the next God's-eye slide intervention (the magenta triangles above the timeline) |
| `Shift` held | held with G: the previous intervention |
| `V` | the view: the truth or the captain's picture |
| `I`, `O` | zooms the chart in or out |
| mouse wheel | over the chart, zooms it in or out around the point under the cursor |
| `Enter`, `Keypad Enter` | resumes the mission from that moment |
| `Esc` | closes the replay |
| click | on the timeline, that moment; FOLLOW goes back to following the boat; dragging pans the chart |

### A.24 Mission editor

| Keys | What it does |
|---|---|
| `1`-`8` | the tab: mission, units, routes, zones, objectives, rules, briefing, test (ch. 11) |
| `S` | saves |
| `E` | exports the package for sharing |
| `G` | saves and tests at sea (errors must be fixed first) |
| `X` | on the units tab, removes the selected unit; on the routes tab, the last point |
| `I`, `O` | zooms the chart in or out |
| the arrow keys | pan the chart (Shift faster); with the pointer over the tabs, Up and Down scroll |
| `Shift` held | the chart pans faster |
| click | on the chart, selects (dragging moves the unit, the zone or the chart); in the tabs, cycles the field forward; in the warnings, shows the unit; in the footer: back, save, export, test at sea |
| right click | on the chart, adds (unit, waypoint, zone, objective center); in the tabs, cycles the field backward |
| `Esc` | back to the menu; with unsaved changes, warns the first time |

**While typing text**

| Keys | What it does |
|---|---|
| the keyboard (typing) | the text |
| `Backspace` | deletes the last letter |
| `Enter`, `Keypad Enter` | confirmation |
| `Esc` | cancels |

### A.25 Original game files (base package, at first launch or with --schermata importazione)

Ch. 13. The screen uses the project's font: the original's font comes from the import itself.

| Keys | What it does |
|---|---|
| `Up`, `Down` | the game copy in the list of those found |
| `1`-`9` | imports from the copy with that number |
| C | the system dialog to choose the game folder |
| P | types the folder or zip path by hand |
| letters, Backspace | the path: letters type it, Backspace deletes |
| R | searches for copies again |
| `Enter`, `Keypad Enter` | imports from the selected copy (or the typed path); at the end, plays |
| `Esc` | exits; while typing the path, back to the list; after the report, retries |
<!-- fine: tasti_schermate -->

## B. Glossary and acronyms

The Italian terms follow the translation glossary (`docs/traduzione/glossario.md`). The acronyms used most in this
manual:

| Acronym | Meaning |
|---|---|
| ADCAP | Advanced Capability: the version of the Mk 48 that entered service in 1988 |
| AOB | angle on the bow, the target's aspect |
| ASW | antisubmarine warfare |
| Boksit, Tan | Alfa: automatic ship control and automatic trim |
| BTR | broadband bearing waterfall (bearing-time record) |
| Bukhta, Bulava | Alfa: the ESM receiver and the radar intercept |
| CPA, TCPA | closest point of approach and time of closest approach |
| CZ | convergence zone |
| DEMON | analysis of the cavitation noise envelope (demodulated noise) |
| DICASS, DIFAR | sonobuoys: commanded active, directional passive |
| DTG, GDO | date-time group (GDO is the Italian form) |
| ELF, VLF, HF, UHF | radio bands: extremely low, very low, high, ultra high frequency |
| EMCON | emission control, discipline on emissions |
| ESM | electronic support measures: listening to radars |
| GAMMA, TEMBR, TAKT-T | Alfa: Ritm's mimic panels, that is reactor, sensors and plant |
| KSF | keel shock factor |
| LOFAR | low-frequency spectral analysis (low frequency analysis and recording) |
| MAD | magnetic anomaly detector |
| MATE | manual TMA tool (manual adaptive target estimator) |
| Molnija | Alfa: the radio system |
| NONSUB, POSSUB, PROBSUB, CERTSUB | classification steps: non-submarine, possible, probable, certain |
| NTDS | US Navy tactical symbology: friendly, hostile, unknown, neutral |
| NWP | US Navy doctrine publications (naval warfare publication) |
| Okean, Enisej | Alfa: the sonar and its round screen |
| otsek, OTSEKI | compartment, in Russian; the Alfa has six, I to VI |
| POKS, ПОКС | Alfa: the ballast and trim tank panel |
| Ritm | Alfa: the damage control panel and the watch over the spaces |
| ROE | rules of engagement |
| RTE | torpedo run distance before the seeker head activates |
| SCRAM | emergency reactor shutdown |
| Signal, TV-1 | Alfa: the periscope and its television |
| SOSUS | network of fixed hydrophones on the seabed |
| Sozh | Alfa: the navigator with the chart plotter |
| SSIXS | satellite broadcasts to submarines |
| SVP | sound velocity profile |
| TMA | target motion analysis |
| VMF | Soviet Navy (Voenno-morskoj flot) |

## C. From the 1989 manual to the Enhanced: what is different

The original manual remains valid for the Classic. In the Enhanced these things change (in the order of the original
manual's chapters).

| 1989 manual | Enhanced | Chapter |
|---|---|---|
| The CONN stops time | the Conn does not stop time; there is a pause (P) | 2 |
| 7-position engine order telegraph, rate-based rudder | 9 positions, rudder angle in degrees up to 35° with real dynamics | 2 |
| Instant emergency surface | ballast blow with air from the flasks, noisy, and not very effective at depth | 2, 7 |
| The sonar gives a list of contacts | waterfalls, LOFAR, DEMON, tracker, headphones, classification with confidence | 3 |
| The towed array streams in 60 s and is lost above a certain speed | in addition: deaf above 17 kn, blind in a turn, ambiguous between port and starboard | 3 |
| One periscope, two magnifications | two periscopes on the 688 (Type 2 and Type 18), viewing modes, exposure and feather, waves on the window | 4 |
| ESM: one signal level | intercepts with bearing, identification, trend and risk | 4 |
| Radio: the message archive | broadcasts, antennas, satellite, ROE, zones, authentication, detectable transmissions | 4 |
| Chart with the bottom as background | period NATO and Soviet charts, plotting tools, TMA with the MATE | 5 |
| Tube reload in 20 s | reload in minutes, noisy, plus 20 s to arm | 6 |
| Torpedo: SELECT, DIRECT, SEARCH, DETONATE | real settings, wire guidance, shutdown; there is no DETONATE | 6 |
| Damage: percentages by system | compartments, hull breaches, fires, damage control parties, thirteen graded systems | 7 |
| The helicopter circles over one spot | airborne ASW with sonobuoys, dipping sonar, MAD, torpedoes | 8 |
| Always clear skies | weather by theater and season, real day and night | 9 |
| An outcome report | debriefing, replay, career, decorations, achievements, statistics | 10 |
| Ten missions | plus quick missions, editor and library | 11 |
| The sound card (AdLib, Tandy, Covox) is chosen at installation | music is chosen in the menu (M): FM, MT-32, the 1989 tunes for AdLib, Tandy or Covox, or off | 1 |
| Ctrl+R: the Alfa's Russian script on or off | Ctrl+R: the boat's radar; the Alfa's labels are in Latin characters | 2, 4 |
| Forrest Sherman in the first mission | Spruance (the Forrest Sherman had already been stricken by 1989) | 1 |

## D. Sources

The sources of every piece of data are in the research dossiers (`docs/ricerca/01`-`24`), cited by paragraph in the
Museum cards and in the chapters of Volume 2. Volume 3 collects the complete bibliography.

**The photos.** The period photos in the manual (Volume 3, `figure/foto/`) are all public domain or CC0, except one:
the photo of the Be-12 “Chayka” (card “Be-12 Mail”, chapter 13 of Volume 3), by Alan Wilson, is licensed under
[CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/). The share-alike condition applies to that photo and
its reduced versions, not to the rest of the manual. Original:
[Beriev Be-12 Chayka 25 yellow](https://commons.wikimedia.org/wiki/File:Beriev_Be-12_Chayka_25_yellow_(10071687574).jpg).

**The names on the charts.** The place names come partly from Natural Earth (https://www.naturalearthdata.com),
public-domain data, and partly from the project's research dossiers.

**The sounds.** The recordings that the headphones and the boat use as textures (whales, wind, rain, ships, aircraft,
helicopters) are public domain, CC0 or CC BY. The complete list, with the license and attribution of each one, is in
Volume 2, chapter C8 (“Audio”, table of samples): it also serves as the credit for the CC BY items.
