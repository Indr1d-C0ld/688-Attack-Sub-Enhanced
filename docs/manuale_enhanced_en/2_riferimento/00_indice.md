# Volume 2 — Technical Reference

*Index approved (26/10/2026).* Each chapter explains one model of the simulation in depth, following
the outline of `SCHEMA_AUTORI.md`: what it is for, the model with formulas and parameters, sources and confidence,
Classic and Enhanced, how it shows in the game, calibration and tests, known limits.

The “author” column says which session writes the chapter; the main session assigns the chapters as work proceeds.

## Part A — Foundations

| # | Chapter | Contents | Author |
|---|---|---|---|
| A1 | The engine | fixed step of 1/30 s, determinism and seed, order history, game fingerprint; what the Classic uses and what the Enhanced uses; the 110-game regression | main |
| A2 | Units, coordinates and time | feet, knots, meters; theater coordinates and local projection; mission time and date-time group | main |
| A3 | The original missions | the scenario VM (118 opcodes), the conversion to Lua, the player handlers, the impact rule recovered from the executable | disassembler |

## Part B — The boat

| # | Chapter | Contents | Author |
|---|---|---|---|
| B1 | Submarine dynamics | thrust and drag, rudder (Nomoto), depth and pitch, planes authority, cavitation with depth, heavy boat | runtime |
| B2 | Tanks, trim and automatic control | main ballast and trim tanks, blowing and venting, hull compression, Tan, Boksit, bottoming | runtime |
| B3 | Own-ship damage | compartments, leaks and flow rate with depth, bulkheads, pumps, graded systems, damage control parties and priorities, fires and crew, SCRAM, pressure hull collapse | kit |

## Part C — Acoustics and sensors

| # | Chapter | Contents | Author |
|---|---|---|---|
| C1 | The sonar equation | SL − TL − (NL − DI) ≥ DT, passive and active, signal excess and probability of detection, detection rate | disassembler |
| C2 | Propagation | sound speed profiles (WOA23) by theater and month, layer, shadow and convergence zones, SOFAR channel, bottom, losses | disassembler |
| C3 | Ambient noise | Wenz curves, sea, rain, shipping, biologics, ice, lightning; self-noise and flow noise | disassembler |
| C4 | Acoustic signatures | broadband with speed and depth, tonals, blades and DEMON, cavitation, transients, individual variations | disassembler |
| C5 | Processing and display | waterfalls, LOFAR, DEMON and DEMON waterfall, integration, tracker, automatic lines, long history, classification with confidence, crew sonar operator, 1989 and modern mode, own-ship lines and mask | disassembler |
| C6 | Towed array | streaming and retrieval, catenary and depth, bottom, damage and nets, ambiguity, flow noise, risks, cutting | runtime |
| C7 | Active sonar and BQS-15 | pings, reverberation, counter-detection, mine-hunting sonar, intercept and torpedo warning | runtime |
| C8 | Audio | deterministic mixer, synthesis from signatures, freely licensed samples, headphones, onboard sounds through the hull, Sound Blaster rendering | disassembler |
| C9 | Periscopes | optics and modes of the Type 2, Type 18 and Soviet periscopes, stadimeter ranging, light and night, exposure of the head to radar and to sight, sea on the glass, recognition book, navigation lights | runtime (model), kit (view) |
| C10 | Radar and ESM | emitters and bands, intercept, identification, risk of being seen, AI EMCON | runtime |
| C11 | Radio | VLF and ELF, floating wire, scheduled broadcasts, teletype, transmitting and direction finding, SLOT buoys | runtime |
| C12 | Navigation | period NATO and Soviet charts, position errors, real bathymetry, groundings, chart tools, bottom display (fathometer and BQS-15) | kit, with review by the main session for the tools |
| C13 | TMA | bearings, MATE tool, CPA proposal, Ekelund ranging, the 1934 rule, solution quality | main |

## Part D — Weapons

| # | Chapter | Contents | Author |
|---|---|---|---|
| D1 | Torpedoes | models by type, settings (mode, speed, RTE, ceiling and floor, pattern), search and acquisition, wire guidance, seeker versus decoy, hit probability | runtime |
| D2 | Decoys and countermeasures | ADC Mk 2, MOSS, MG-74, Nixie; life, depth, effectiveness against passive, active and wire-guided seekers | runtime |
| D3 | Missiles and defenses | Harpoon and Tomahawk from the submarine, fire plan, flight and seeker, F7 fire page, ship defenses, salvo outcomes | runtime |
| D4 | Mines | Mk 67, Mk 60 CAPTOR, PMR-1; laying, arming, firing, AI minefields, BQS-15 | runtime |
| D5 | Loadout and reloading | stowage, variants, years of service, standard loadouts, slots, reload times and noise, quiet on board | disassembler |

## Part E — The world

| # | Chapter | Contents | Author |
|---|---|---|---|
| E1 | Explosions | bubble and pulsations, hull whipping, water columns and surface effects by charge and depth, explosions in air | kit |
| E2 | Ship damage and sinking | hydrostatics by stations at any trim, flooding and free surfaces, stability, hull girder and broken sections, fires and magazines, damage control, ways of sinking, calibration on historical cases | kit |
| E3 | Collisions | impact energy with added masses, cascading hull capacities, Minorsky, sail, dome, gashes; warnings and consequences | kit (damage), runtime (mission) |
| E4 | Gunnery | ship gunfire, dispersion, warning shots, damage to heads, masts, sail and hull; gunnery between ships | runtime (fire), kit (damage) |
| E5 | Airborne ASW | helicopters and patrol aircraft, sonobuoys, dipping sonar, MAD, weapons, US and USSR doctrines, difficulty | runtime |
| E6 | The AI | levels (doctrine, mission, tactics, maneuver), alert and “paranoia”, bottom-following pilot, symmetry, interactions between units (planned) | runtime |
| E7 | Weather and sea | theater climatology, wind and waves (Pierson-Moskowitz), sea state, visibility, fog, storms and lightning, effects on every system | runtime (model), kit (data and view) |
| E8 | Day, night and sky | position of the Sun and the Moon, ambient light, twilights, illumination rounds | kit |
| E9 | Graphics | the 640×480 256-color canvas, per-scene palettes, 3D kit and sprites, ships damaged by the model, effects, consoles and fonts, the aesthetic polish | kit |
| E10 | Civilian traffic | shipping lanes and fishing grounds of the theaters, the civilian types, presence in the mission | disassembler (lanes and model), runtime (mission) |
| E11 | Under the ice | the procedural field, the ice canopy and the upward-looking sounder, pack-ice acoustics, false echoes from keels, the rules on board, sail impact, AI under the ice pack | disassembler (field, canopy, acoustics), runtime (rules, impact, AI) |

## Part F — Around the mission

| # | Chapter | Contents | Author |
|---|---|---|---|
| F1 | Log and debriefing | events, interest, mini postcards, outcome and objectives | runtime (log), main (screens) |
| F2 | Career | mission score, ranks, selection boards, decorations with the thresholds for peace, crisis and war, relief of command | disassembler |
| F3 | Achievements and Honor Roll | the 41 achievements and the hidden ones, the leaderboards, the historical commanders | disassembler |
| F4 | Statistics | mission report from the trace, cumulative totals, records, heatmap | disassembler |
| F5 | Replay and resume | sampled trace, “truth” and “player's picture”, resuming from a given moment | disassembler (trace), main (resume) |
| F6 | Quick missions | the deterministic generator, the parameters, the 13-character code | trailer-1 |
| F7 | Editor and packages | the scenario, the triggers, the `.m688m` format, the sandboxed Lua environment, the library | trailer-1 |
| F8 | The sandbox | the game without a player, the settings, the sandbox code, the God's-eye view, the technical statistics, the series, the ready-made slides, the plan for the originals | kit (editor), from code by main, runtime, trailer-1 and disassembler |

## Generated appendices

They are generated by `tools/pipeline/manuale.py` from the files in `data/motore`; none is written by hand.

| App. | Table | Source |
|---|---|---|
| G1 | Classes: dimensions, speeds, draft, sail | `classi.toml`, `scafi/*.toml` |
| G2 | Hulls: test and crush depths, compartments, masses | `scafi/*.toml` |
| G3 | Torpedoes | `siluri.toml` |
| G4 | Loadout: weapons by navy, slots, years of service, effectiveness | `carico.toml` |
| G5 | Acoustic signatures | `acustica.toml` |
| G6 | Radar emitters | `emettitori.toml` |
| G7 | Periscopes | `periscopi.toml` |
| G8 | ASW aircraft and helicopters | `asw_aereo.toml` |
| G9 | Guns | `artiglieria.toml` |
| G10 | Theater weather | `meteo.toml` |
| G11 | Ranks and decorations | `carriera.toml`, `decorazioni_grafica.toml` |
| G12 | Achievements | `achievement.toml` |
| G13 | Keys | `tasti_predefiniti.toml` |
| G14 | Onboard messages | the messages of the engine and of the translation |

## Chapter status

| Chapter | File | Status |
|---|---|---|
| A1 The engine | `A1_motore.md` | reviewed (main; editor: kit), 29/10/2026; with the traffic bit and game code v2, with GPS |
| A2 Units, coordinates and time | `A2_unita_coordinate_tempo.md` | reviewed (main; editor: kit), 26/10/2026 |
| B3 Own-ship damage | `B3_danni_del_battello.md` | reviewed (kit), 28/10/2026 |
| A3 The original missions | `A3_missioni_originali.md` | reviewed (disassembler, editor kit), 26/10/2026 |
| C1 The sonar equation | `C1_equazione_del_sonar.md` | reviewed (disassembler, editor kit), 28/10/2026; with the Soviet array |
| C2 Propagation | `C2_propagazione.md` | reviewed (disassembler, editor kit), 28/10/2026; with shallow water and interference fringes |
| C3 Ambient noise | `C3_rumore_ambiente.md` | reviewed (disassembler, editor kit), 27/10/2026 |
| C4 Acoustic signatures | `C4_firme_acustiche.md` | reviewed (disassembler, editor kit), 28/10/2026; with generated civilian ships and shaft-linked lines |
| C5 Processing and display | `C5_elaborazione_e_presentazione.md` | reviewed (disassembler, editor kit), 28/10/2026; with own-ship lines |
| C8 Audio | `C8_audio.md` | reviewed (disassembler, editor kit), 28/10/2026; with the block 3 recordings |
| D5 Loadout and reloading | `D5_carico_e_ricarica.md` | reviewed (disassembler, editor kit), 26/10/2026 |
| C12 Navigation | `C12_navigazione.md` | reviewed (kit), 29/10/2026; with uncertain navigation, GPS 1990+ and the bottom display; the chart tools to be reviewed with the main session |
| C13 TMA | `C13_tma.md` | reviewed (main; editor: kit), 28/10/2026; with the CPA proposal and the corrected AI TMA |
| E1 Explosions | `E1_esplosioni.md` | reviewed (kit), 28/10/2026 |
| E2 Ship damage and sinking | `E2_danni_e_affondamento_navi.md` | reviewed (kit), 28/10/2026 |
| E3 Collisions | `E3_collisioni.md` | reviewed (kit and runtime; editor: kit), 29/10/2026; with the sound on board, the roll at the periscope and the effects in the mission |
| E8 Day, night and sky | `E8_giorno_notte_cielo.md` | reviewed (kit), 29/10/2026; mission light with cloud cover and `--lat`/`--lon` |
| E9 Graphics | `E9_grafica.md` | reviewed (kit), 29/10/2026; with the aesthetic polish (waterfalls, plating, display, briefing and debriefing documents, group 4, recognition book) |
| E10 Civilian traffic | `E10_traffico_civile.md` | reviewed (disassembler; runtime for the mission; editor: kit), 28/10/2026 |
| E11 Under the ice | `E11_sotto_il_ghiaccio.md` | reviewed by the authors (disassembler; runtime for §2.5-2.7; editor: kit), 31/10/2026 |
| B1 Submarine dynamics | `B1_dinamica_del_sottomarino.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| B2 Tanks, trim and automatic control | `B2_casse_assetto_governo.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| C6 Towed array | `C6_antenna_rimorchiata.md` | reviewed (runtime; editor: kit), 28/10/2026; with depth, bottom and damage |
| C7 Active sonar and BQS-15 | `C7_sonar_attivo_e_bqs15.md` | reviewed (runtime; editor: kit), 28/10/2026; with intercept |
| C9 Periscopes | `C9_periscopi.md` | reviewed (runtime; editor: kit), 29/10/2026; with the recognition book, the dial and the AOB; navigation lights (§2.17) |
| C10 Radar and ESM | `C10_radar_ed_esm.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| C11 Radio | `C11_radio.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| D1 Torpedoes | `D1_siluri.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| D2 Decoys and countermeasures | `D2_esche_e_contromisure.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| D3 Missiles and defenses | `D3_missili_e_difese.md` | reviewed (runtime; editor: kit), 28/10/2026; with the plan, the flight, the fire page, the TLAM and the ship launches at the periscope |
| D4 Mines | `D4_mine.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| E4 Gunnery | `E4_artiglieria.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| E5 Airborne ASW | `E5_asw_aereo.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| E6 The AI | `E6_ia.md` | reviewed (runtime; editor: kit), 28/10/2026; with the local side (M7) |
| E7 Weather and sea | `E7_meteo_e_mare.md` | reviewed (runtime; editor: kit), 27/10/2026 |
| F1 Log and debriefing | `F1_registro_e_debriefing.md` | reviewed (main; editor: kit), 29/10/2026, with the debriefing in variant B and the missed shots; the log section (§2.1): reviewed (runtime; editor: kit), 27/10/2026 |
| F2 Career | `F2_carriera.md` | reviewed (disassembler, editor kit), 26/10/2026 |
| F3 Achievements and Honor Roll | `F3_riconoscimenti_e_albo_onore.md` | reviewed (disassembler, editor kit), 26/10/2026 |
| F4 Statistics | `F4_statistiche.md` | reviewed (disassembler, editor kit), 28/10/2026 |
| F5 Replay and resume | `F5_replay_e_ripresa.md` | reviewed (main; editor: kit), 26/10/2026; trace and replay reviewed (disassembler, editor kit), 27/10/2026, with trace v2 |
| F6 Quick missions | `F6_missioni_rapide.md` | reviewed (trailer-1, review by kit), 26/10/2026 |
| F7 Editor and packages | `F7_editor_e_pacchetti.md` | reviewed (trailer-1, review by kit), 26/10/2026; with the library and the spectator's test scenes |
| F8 The sandbox | `F8_sandbox.md` | reviewed (kit), 29/10/2026; with the series in variant C, the nine ready-made slides, the plan for the originals and the local side |

The generated tables that already exist: `tasti`, `scafi_sottomarini`, `compartimenti_battelli`, `scafi_navi`,
`sistemi_navigazione`, `punti_nave` (`tools/pipeline/manuale.py`); `rapide_tipi_teatri`, `rapide_forze`,
`libreria_missioni`, `scene_prova` (`tools/pipeline/manuale_missioni.py`); `sensori_sonar`, `suite_sonar`,
`profili_suono`, `sorgenti_ambiente`, `firme_acustiche`, `righe_firme`, `transitori_acustici`,
`campioni_audio`, `armi_carico`, `locali_siluri`, `carichi_standard`, `fasi_carriera`, `soglie_decorazioni`,
`carriera_originali`, `giudizi_carriera`, `achievement_elenco`, `achievement_nascosti`
(`tools/pipeline/manuale_acustica.py`).
