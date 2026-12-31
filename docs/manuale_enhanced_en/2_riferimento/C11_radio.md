# C11. Radio

*Author: kit session, for the runtime session. Review of 27/10/2026. Status: reviewed (runtime session, 27/10/2026), editor: kit.*

## 1. What it is for

It decides what the captain knows of his orders, and what it costs him to know it. Command talks to the boat over a
broadcast that waits for no one: a message goes on the air at a set time, is repeated a few times and then is gone.
To receive it you need the right antenna at that moment. Deep, only VLF gets through, on the floating wire and at low
speed; everything else requires periscope depth and a raised mast, that is, exposure to radar and to visual
detection. Messages change the rules of engagement, carry intelligence contacts and zones, and are sometimes false.
Transmitting is worse than receiving: every emission can be located by enemy direction finding. It is the choice
between staying hidden with old orders and coming up to read the new ones.

## 2. The model

The code is in `nucleo/radio.hpp` and `nucleo/src/radio.cpp` (the `SalaRadio` class, a pure module). The mission
creates and feeds it in `missioni/src/missione.cpp` (`Missione::radio_enhanced`, `passo_radio`, `radio_trasmetti`,
`radio_slot`). The station is `app/stazione_radio.cpp`. The parameters are in `ParametriRadio`; each mission's content
is in `data/missioni/radio/<ID>.lua` (format in `docs/09_schema_missioni.md` §5.1).

The radio room exists only with the Enhanced simulation rule (`DanniMissione::avanza`, `partita.cpp`).

### 2.1 The bands

| Band | Direction | What receives it in the game | Use |
|---|---|---|---|
| ELF | from command only | wire or mast, down to 300 m and 15 knots, with the receiver | the bell for FLASH traffic |
| VLF | from command only | mast, or floating wire down to 120 m | the broadcast |
| HF | both ways | mast only | the broadcast in parallel; transmissions without satellite |
| UHF | both ways | mast, US side only, up to 72° latitude | the satellite (SSIXS) |

`Banda` and `SalaRadio::ricezione(Banda)`. Reception has three values (`Ricezione`): yes, 50 percent, no.

### 2.2 The antennas

**Under the ice pack** (`sotto_banchisa()`, chapter E11 §2.5) no antenna reaches the air: masts cannot be raised, the
floating wire and the buoy stay under the ice, and only ELF is received. No VLF or HF, so no reports or
acknowledgments until open water is found.

The state of the player's antennas (`StatoAntenne`, from `Missione::antenne_giocatore`): depth, speed, rate of turn,
mast raised, latitude. “Mast raised” covers the antenna or the periscope (flag `+54`, bit 2 or 4).

**Mast or periscope.** Receives all bands if the depth is at most `quota_albero_m` = 18 m. Up to
`velocita_albero_kn` = 10 knots reception is full; above that, 50 percent.

**Floating wire** (the 688's OE-315). VLF only. It is a state machine (`Filo`): retrieved, streaming, streamed,
broken.
- It streams in `filo_filata_s` = 120 s (`cala_filo`); it is retrieved at once (`recupera_filo`).
- It receives down to `quota_filo_m` = 120 m. Full up to `filo_pieno_kn` = 8 knots, 50 percent up to
  `filo_meta_kn` = 12 knots, nothing above.
- It is blind for `filo_cieco_dopo_virata_s` = 120 s after every step with a rate of turn above
  `filo_virata_deg_s` = 0.5 °/s.
- Above `filo_rottura_kn` = 20 knots for more than 60 s it can part: probability `filo_rottura_al_minuto` = 0.3 per
  minute, converted to the step as `1 − (1 − 0.3)^(dt/60)`. Once broken it stays broken until the end of the mission.
- When the wire is streamed but not receiving (too deep, too fast, blind) there is a warning, once per episode.

**ELF.** The receiver exists only on the Soviet side (`elf_`, true with `LatoRadio::urss`: the Northern Fleet's ZEVS).
It needs the wire streamed or the mast raised, depth down to `quota_elf_m` = 300 m, speed up to
`velocita_elf_kn` = 15 knots. ELF carries no text: only the bell (§2.5).

On VLF the better of mast and wire applies.

### 2.3 The broadcast

Command keeps a queue of messages (`SalaRadio::programma`). Each message gets a progressive serial number and, if
missing, the authentication group (two random letters) and the originator (COMSUBLANT for the US, SHTAB SF for the
Soviets).

**The broadcast slot.** One message at a time (`prossimo_spazio`). Among those already due, the highest precedence is
chosen, then the oldest. The duration (`durata`) is:

```
durata = acquisizione_vlf + caratteri / velocità_vlf
caratteri = testo inglese + oggetto + mittente + destinatario + 60     (if the message does not give them)
```

- `acquisizione_vlf_s` = 60 s: sync and crypto, during which nothing prints.
- `caratteri_s_vlf` = 6 characters per second (50 baud). (`caratteri`: characters; `testo inglese`, `oggetto`,
  `mittente`, `destinatario`: English text, subject, originator, addressee.)
- Example: the weather bulletin of the background traffic, 63 characters of text, makes 135 characters and 82.5 s on
  the air.

**Repeats.** A message goes back on the air one cycle after the start of its previous transmission
(`q.dovuto = inizio + ciclo_s`). How many times depends on precedence (`ripetizioni`), unless the message specifies
`ripetizioni`:

| Precedence | Prosign | Transmissions |
|---|---|---|
| FLASH | Z | 3 |
| IMMEDIATE | O | 3 |
| PRIORITY | P | 2 |
| ROUTINE | R | 1 |

**The date-time group** (DTG, “241530Z OCT 89”) is set at the first transmission, from the UTC time and the mission
date (`SalaRadio::dtg`).

**Background traffic.** Unclassified bulletins (weather, intelligence summary, “no change to orders”, notice to
mariners, broadcast test; `FONDO` in `radio.cpp`) on average every `fondo_ogni_s`, with a random interval between 0.5
and 1.5 times that. They bring the room to life and supply serial numbers: without them a gap in the series would not
show. They are scheduled one interval ahead, so the station always sees the next one. With the Enhanced weather, the
real bulletins at the theater's UTC hours also go into the queue, and the gale warning (PRIORITY) when the forecast
sees gale-force wind within 24 hours (`Missione::bollettini_meteo`, the weather chapter).

### 2.4 Receiving and losing

During a slot, VLF reception is checked every step (`avanza`):
- a single step without reception breaks the slot: that transmission is lost;
- a step at 50 percent marks it as half: at the end it is received with probability 0.5;
- otherwise at the end the message is received. The band logged is HF if the mast is up, otherwise VLF.

After the last transmission not received, the message is lost. The player finds out only when he receives a higher
number: then every earlier serial that is finished and never received gives the warning (`persi()`, event `perso`).

**For AI submarines** the mast rule applies: at antenna depth, no ice pack, the message copied in full, at 50 percent
above 10 knots. The floating wire and the ELF bell remain the player's: the AI does not have them, by choice
(chapter E6 §2.8 and §7).

**The teletype.** While receiving, `testo_in_arrivo` returns the part of the text that has already arrived: nothing
during acquisition, then characters at constant speed until the end of the slot. `progresso` gives the fraction
received.

**The mission orders** are serial 0: already received at the start, can be reread, with the header from the briefing
or from the `ordini` key of the radio file, and the starting ROE.

### 2.5 The ELF bell

A FLASH rings the bell only once (event `campanello`, message 320). It rings on the first step with full ELF reception
after it is due: at once, if the boat is already listening; otherwise later, when the wire or the mast become usable,
even if the FLASH has already been on the air. It tells you to come up to communication depth: the text arrives only
with the broadcast.

### 2.6 The satellite (SSIXS)

US side only. The “request” (`TipoTrasmissione::richiesta`, button 8, `Missione::radio_ssixs`) is a short
transmission (§2.8). If the satellite is available (mast, periscope depth, latitude within `latitudine_satellite` =
72°), after `acquisizione_uhf_s` = 180 s it downloads all messages that have already been on the air at least once,
lost ones included. If UHF reception drops during those three minutes (mast down, depth, latitude) the download is
canceled with the warning “Satellite not available.”. Above 72° the satellite is never available.

Messages going on the air for the first time at that moment are not yet in the download.

### 2.7 Windows and sessions

**Communication windows** (`prossima_finestra`). With real schedules: US at 00Z and 12Z with a tolerance of 2 hours;
USSR at 00:00 and 12:00 Moscow time (21Z and 09Z) with 30 minutes. In missions the compressed clock applies
(§2.10): one window every `finestra_ogni_s` from time `finestra_primo_s`, with tolerance `tolleranza_finestra_s`.

**Sessions** (`Sessione`, `passo_sessioni`). Each window becomes a session when the tolerance is entered. It is
copied if at some instant there is VLF reception; with `ricevuta_richiesta` a transmission within the window is also
needed. At the end it is made or missed. With `sessioni_obbligatorie` a missed session gives the warning, and after
`saltate_max` = 2 missed in a row the “leash”: the mission runs the handler `gestore_saltate` (for example, command
sending someone to look for the boat). A session made resets the count.

### 2.8 Transmitting

`SalaRadio::trasmetti`. It needs the mast raised at periscope depth; otherwise the transmission is not made (message
269). The type decides the length:

| Type | Characters | HF (s) | UHF (s) |
|---|---|---|---|
| contact | 300 | 90 | 1.5 |
| attack | 400 | 100 | 1.7 |
| situation | 1000 | 160 | 2.7 |
| acknowledgment | 100 | 70 | 1.2 |
| request | 50 | 65 | 1.1 |
| forecast | 150 | 75 | 1.3 |

```
US with satellite:      UHF,  durata = 1 + caratteri / 600
US without satellite:   HF,   durata = 60 + caratteri / 10
USSR:                   HF,   durata = 0.72 s (the “Akula” burst), any type
```

The characters are `CARATTERI` in `radio.cpp`; 600 and 10 are `caratteri_s_uhf` and `caratteri_s_hf`.

A transmission also counts as an acknowledgment for received messages that asked for one (`ricevuta = true`) and for
the session in progress. The “forecast” asks command for the weather bulletin (`Missione::radio_trasmetti`,
`previsione_chiesta_`): the reply is queued half a cycle later (`bollettini_meteo`). It needs the Enhanced weather.
From the station the order carries all six types (`radio_trasmetti` in `stazioni_missione.cpp`, fixed on October 27,
2026: before, the “forecast” went out as a “request”).

### 2.9 Direction finding

The probability that the enemy locates the transmission:

```
P_fix = P_rete · (1 − e^(−t / τ))
```

- `t`: duration of the emission in seconds.
- `P_rete` (network probability), `τ`, error and delay depend on the band and on who is listening:

| Emission | P_rete | τ (s) | Fix error (1σ) | Threat delay |
|---|---|---|---|---|
| HF, enemy strategic network | 0.9 | 1.5 | 65 km | 1 to 3 hours, random |
| HF, no network | 0.2 | 1.5 | 65 km | 1 to 3 hours |
| UHF, enemy ESM nearby | 0.6 | 3 | bearing only | immediate |
| UHF, no ESM nearby | 0.05 | 3 | 185 km | 3 to 6 hours, random |

- “ESM nearby”: an enemy ship or aircraft within `ORIZZONTE_ESM_M` = 50 km (`Missione::esm_nemico_vicino`).
- The strategic network (`ContestoDF::rete_nemica`) is always present in the mission: the “no network” case is not
  used today.
- A long HF emission is almost always located. The Soviet 0.72 s burst gives P = 0.34. The contact report via
  satellite gives 0.02 with no ESM nearby, 0.24 with.

**The consequences** (`Missione::esito_radiogoniometria`, `contatto_da_radiogoniometria`):
- with ESM nearby, that single unit immediately gets a contact with the bearing of the transmission, without range;
- otherwise, once the delay has passed, all opposing units get a contact with the position of the fix (the true one
  plus the Gaussian error), at the surface.
- The contact is born with quality at least 400 and sensor “direction finding”; the unit reacquires the target and
  its EMCON goes to the “detected” state (chapter C10).

The captain does not know whether he has been located: the station does not show it.

**AI submarines** (Enhanced only) are under the same rule when they report a contact: at most one transmission per
minute, at antenna depth, without coming up on purpose. The Soviet burst has 34%; the others' UHF 2%, or 24% with an
AI enemy ship or aircraft within 50 km. The fix goes to the enemy theater and to the player on that side, as an
intelligence contact with its error (the table above). Table and limits: chapter E6 §2.8 and §7.

### 2.10 The mission radio clock

With real schedules (2-hour cycle, windows every 12) almost nothing would go on the air in a one-hour mission
(dossier 10 §0). The mission therefore uses a compressed clock (`parametri_di_missione`):

| Parameter | Value |
|---|---|
| `ciclo_s` | 900 s (15 minutes) unless the radio file changes it |
| `fondo_ogni_s` | one third of the cycle |
| `finestra_ogni_s` | two cycles |
| `finestra_primo_s` | one cycle |
| `tolleranza_finestra_s` | one third of the cycle |

The 15-minute cycle applies to new missions (quick missions, editor, library) that do not change it. The radio files
of the 22 original missions all give a shorter cycle: 300 s (SCENE0A, 1A-1C, 2A-2C) or 600 s (the others), with
background traffic every 200-400 s. The file's cycle also recomputes windows and tolerance (`parametri_di_missione`),
except for keys given separately. Six missions have mandatory sessions, without acknowledgment: SCENE2B
(every 300 s, ±60 s) and SCENE3B, 5B, 7B, 8B, 9B (every 600 s, ±90 s).

### 2.11 What messages carry

`MessaggioRadio` has, besides the header and the text in Italian and English:
- **handler** (`ordine`): a script function run on receipt, if the message is authentic and has not expired. It is
  how orders change the mission;
- **rules of engagement** (`roe`, §2.12);
- **intelligence contact** (`richiesta`, §2.13);
- **zones** (`zone`, §2.14);
- **expiry** (`scade_s`): the tasking is valid until `dovuto + scade_s`. Received later, it is marked late and does
  not run the handler; if it expires without being received, `gestore_scaduto` runs;
- **acknowledgment** (`ricevuta`): command wants a transmission after receipt; the debriefing lists the missed
  acknowledgments;
- **cancel** (“disregard”): when it goes on the air the first time, it removes from the queue the message with that id
  if it has not yet gone out;
- **authentic**: false for a deception (§2.15).

In the mission a message can go out at a time (`dopo_s`), on a condition (`se`: another message received, units hit
or out, a script variable, a player transmission, a log event), or only from scripts (`su_richiesta`,
`m688.radio(u, "ID")`). `Missione::passo_radio`, `condizione_radio`, `manda_radio`.

### 2.12 The rules of engagement

Five categories (`CategoriaRoe`: submarines, ships, merchants, neutrals, aircraft), three states (`StatoRoe`):
- **free**: you may fire;
- **tight**: fire only at a target identified as hostile;
- **hold**: do not fire.

A unit's category (`Missione::categoria_roe`): neutral if the radio file says so (`stato_iniziale.neutrali`), then
aircraft, submarine, merchant for the civilian classes (merchant, cargo, tanker, fishing boat), otherwise ship.

There are three sets of ROE: the starting ones, those **transmitted** by command up to a given instant (authentic
messages only) and those **received** by the player. Each state remembers the serial that set it.

**The judgment of a launch** (`SalaRadio::giudica_lancio`, called by `Missione::giudica_lancio_giocatore`):
1. the target is **identified** if the contact has duration at least 1400 and belongs to the other side;
2. full violation if it breaches the authentic received ROE;
3. “not copied” violation if it breaches ROE transmitted at least one cycle earlier;
4. only a note if it breaches ROE transmitted less than one cycle earlier;
5. for a submerged target the protected zones are also checked, with the same three rules, and the worst applies.

The judgment also records what the player believed the target was: with duration at least 1400 the category and the
class (a neutral looks like a merchant), above 800 only above or below the surface. So the debriefing tells apart
someone who fired at a merchant mistaken for a frigate. It records whether the launch was permitted only by a false
order that was believed. The two violations give message 333.

### 2.13 Intelligence contacts

A message with `contatto` carries an area where someone was. The mission fills it in with the truth when the message
goes on the air for the first time (`Missione::compila_intelligence`):
- position: the mean of the indicated units at the time of observation (`eta_s` earlier), plus a Gaussian error of
  standard deviation `errore_m`. The position at that time is worked back from the position, course and speed at the
  instant of transmission;
- course: the mean of the courses plus a Gaussian error of `rotta_err`; speed: the mean plus `velocita_err_kn`;
- a false alarm (`falso`, or no unit alive) falls at random between 10 and 30 km from the player, random course, 5 to
  15 knots.

With the AI forces the contact comes instead from the report the friendly force actually has
(`intelligence_della_forza`): what it knew, not the truth. The position is the report's, the error is the force's
`r0_m`, estimated course and speed stay at zero, with an uncertainty of 180° on course and 10 knots on speed.

On the chart the contact is an ellipse (`ContattoIntelligence`) that advances along the estimated course and grows
with time:

```
semi-axis along course    = errore + σ_v · età
semi-axis across course   = errore + v · sin(σ_rotta) · età
```

- `età` (age) = time since the observation; `errore`: position error; `σ_rotta`: course uncertainty; `v`, `σ_v` in
  m/s with the mission's motion scale (`m_s_per_nodo`).
- With the course wholly unknown (uncertainty of 180°, as in the force reports) the ellipse grows like a circle: the
  cross-course semi-axis equals the along-course one (`ContattoIntelligence::semiasse_traverso`).
- Example (SCENE3B, coastal station): error 9 km, σ_v 4 knots. With the true scale of 0.514 m/s per knot, half an hour
  after the observation the long axis is 9 + 3.7 = 12.7 km.
- A new contact on the same units replaces the old one. After `vita_intelligence_cicli` = 3 cycles from receipt the
  contact is removed.

### 2.14 Water space zones

`Zona`: a circle (center and radius) or a polygon, or a **moving protected zone**, a rectangle oriented on the course
of a friendly boat (`avanti_m`, `dietro_m`, `lato_m`; `poligono_zona`). Types: action, ASW free, protected, moving
protected. Each zone has a validity (`dal_s`, `al_s`). A message adds, moves (same id) or removes zones. As with the
ROE there are starting, transmitted and received zones. Whether a point is inside a polygon is decided by counting the
edges crossed (`dentro_zona`). A moving zone disappears with its boat.

Entering a received protected zone gives message 328 and a line in the debriefing.

### 2.15 Authentication and deception

Every message has an authentication group. A message with `autentico = false` is a deception:
- it is received like the others, but does not run the handler;
- its ROE and zones go among the received ones, until the player verifies it;
- verification (`SalaRadio::verifica`, Enter on the message) says whether the group checks out; if it does not,
  message 339, and its ROE and zones remain marked “doubtful”;
- the judgment of launches uses only authentic orders: firing on trust of a false one is a violation, and the
  debriefing says so (“unauthenticated order, believed”).

Four original missions have a deception: SCENE2A, 3B, 5A, 9A.

### 2.16 The contact report and the SLOT buoy

**The reward for the report.** The radio file can give a handler for the contact report
(`rapporti.contatto = { gestore, ritardo_s, una_volta }`). After the transmission and the delay the mission runs it
(support, update, permission): message 331.

**The SLOT buoy** (`Missione::radio_slot`). A buoy that transmits a contact report on its own after a delay, from the
point where it was launched:
- radio file parameters (`slot`): `boe` (default 0), delay between `ritardo_min_s` = 300 s and `ritardo_max_s` =
  1800 s, `portata_vhf_m` = 40 km;
- it needs neither the mast nor periscope depth;
- the transmission follows the rules of §2.8 and §2.9 from the buoy's position: the enemy fix, if any, falls on the
  buoy;
- the report reward triggers only if a friendly aircraft is within VHF range of the buoy;
- with no buoys, or with a delay out of limits, the station refuses (message 377). On transmission, message 332.

## 3. Sources and confidence

| Parameter | Source | Confidence |
|---|---|---|
| Bands and their use; transmitting requires exposing an antenna | dossier 08 §1 | high |
| VLF broadcast: 50 baud, 6 characters per second, 2-hour cycle | dossier 08 §2.2 | high |
| Precedences FLASH, IMMEDIATE, PRIORITY, ROUTINE and prosigns Z, O, P, R | dossier 08 §5.1 | high |
| DTG, header, serial numbers and gaps | dossier 08 §5.2-5.3 | high |
| Repeats 3, 3, 2, 1 | dossier 08 §9.3 | **ESTIMATE** |
| Acquisition 60, 120, 180 s; HF 10 characters per second; UHF 600 | dossier 08 §9.2 | **ESTIMATE** |
| Periscope depth 18 m | dossier 08 §3.4 | medium |
| Mast at 50 percent above 10 knots | game design choice | **ESTIMATE**: dossier 08 §9.1 proposed 6 knots |
| Wire: 120 m, 8 and 12 knots, parting at 20 knots | dossier 08 §3.4, §9.1 | **ESTIMATE**: OE-315 classified (note 1) |
| Wire blind after turns | dossier 08 §9.1 | **ESTIMATE** (note 2) |
| ELF down to 300 m and 15 knots; ZEVS at 82 Hz | dossier 08 §6.1, §9.1 | medium; **ESTIMATE** the limits |
| SSIXS, interrogation of queued messages | dossier 08 §4.2 | high |
| Satellite coverage up to 72° | dossier 08 §4.3 | medium: elevation computed for FLTSATCOM |
| “Akula” burst of 0.72 s | dossier 08 §6.4 | high |
| Direction finding: P_rete, τ, errors, delays | dossier 08 §7, §9.5 | **ESTIMATE** (note 3) |
| ESM horizon of 50 km | dossier 10 §4.4 | **ESTIMATE** |
| US windows ±2 hours, USSR 00:00 and 12:00 Moscow time ±30 min | dossier 08 §6.4, §9.6 | medium; **ESTIMATE** the values |
| Compressed clock: 15-min cycle, windows every two cycles | dossier 10 §0, user's choice | **ESTIMATE** (note 4) |
| Intelligence contacts with an aging ellipse | dossier 10 §4.1 | **ESTIMATE** (model) |
| ROE free, tight, hold and three-level judgment | dossier 10 §4.2 | medium (states), **ESTIMATE** (judgment) |
| Water space zones and moving protected zones | dossier 10 §4.3 | medium |
| Soviet leash, two sessions skipped | dossier 10 §4.6; dossier 08 §9.6 | low for the Alfa |
| Radio deception | dossier 10 §4.8 | **design fiction**: not documented in open sources |
| SLOT buoy: delay 5-30 minutes, VHF range | dossier 10 §4.4 | **ESTIMATE**: the dossier gives 30-50 km, the code 40 |

Notes:
1. The true performance of the OE-315 wire is classified. The 4-8 knots of working speed and the 20 of maximum tow
   come from a modern non-American analog (dossier 08 §3.4).
2. The dossier says “turn of more than 30°”; the code uses a rate of turn above 0.5 °/s.
3. Form and values are the proposal of dossier 08 §9.5. The 65 and 185 km are the dossier's 35 and 100 miles.
4. At the true pace (windows every 12 hours) no window would arrive in a one-hour mission.

## 4. Classic and Enhanced

In the Classic the radio room (F2, the 1989 RADIO ROOM) is a utility room:
- it raises and lowers periscope and antenna, only at periscope depth (20 feet);
- it rereads the shipboard messages already received (PREV and NEXT);
- missions begin and end there, with the orders and command's verdict.

The raised antenna in the Classic matters only for exposure: it extends by 450 quarter-units (2.25 nm) the range at
which ships and aircraft intercept the boat (`docs/originale/sensori_e_navigazione.md` §3). There is no broadcast, no
reception by band, no transmitting (the 1989 manual mentions TRANSMIT for rereading the orders and for the modem
chat). The remake draws the Classic with `StazioneRadio::disegna_classico`.

The whole model of this chapter applies only in the Enhanced with the simulation rule.

## 5. How it shows in the game

- **Radio station** (F2; Volume 1, §4.7). At the top the DTG and the next window with its tolerance; mast, wire and
  ELF receiver; reception by band (YES, 50 PERCENT, NO). Then the broadcast on the air (serial, precedence, times,
  which transmission) with the reception bar, the next five scheduled, the sessions (made and missed), the complete
  series or the missing numbers, the line of received ROE with the serial that set them (DOUBTFUL in yellow). In the
  middle the teletype, below it the archive of received messages with their band. On the 688 it is a 960×540 console, with the
  mouse: the sheets of the terminal, the paper being typed, the antennas, the transmitter under its guard (Volume 1, §4.7; how it is
  drawn: chapter E9, §2.1.1). On the Alfa it is the Molnija, Bulava and Bukhta pult, also at 960×540: key 8 is the communication
  SESSION in place of the satellite, the clock runs on Moscow time (UTC+3) and the ELF gauge shows the ZEVS.
- **Keys** (Volume 1, Appendix A): 1 antenna, 2 stream or retrieve the wire, 3 and 4 archive, 5 orders only, 6
  transmission type, 7 transmit, 8 satellite, 9 SLOT buoy; `[` `]` the buoy delay (5 to 30 minutes, in steps of 5);
  Enter verifies the authentication of the selected message.
- **Shipboard messages**: 315 incoming, 316 FLASH received, 317 IMMEDIATE received, 318 received, 319 a message
  missing in the series, 320 ELF call, 321 wire parted, 322 wire without signal, 323 satellite not available,
  324 transmission complete, 325 satellite traffic received; 326 orders changed, 327 intelligence contact,
  328 protected zone, 329 tasking expired, 330 session missed, 331 support on the way, 332 the SLOT buoy has
  transmitted, 333 launch against the ROE, 339 authentication failed; 269 antenna needed, 377 no buoy.
- **Chart** (Volume 1, ch. 5): the ellipses of the intelligence contacts with sensor and minutes; the received zones
  (action in aqua, ASW free in red, protected in magenta), which feed into the course alarm.
- **Exposure**: raised mast and periscope are visible to enemy radar and ESM (chapters C9 and C10).
- **Sound**: thunderstorms bring static into the radio room (chapter C8).
- **Debriefing and log** (chapter F1): messages transmitted and received, the lost serials, launches judged against
  the ROE and zones, entries into protected zones, missed acknowledgments, transmissions with the enemy fix.

## 6. Calibration and tests

Calibration is on game pace, not on historical cases: in a one-hour mission the player must see a few cycles go by,
lose at least one message if he stays deep without the wire, and be able to recover it (next cycle or satellite). The
note in `docs/11_comandi_e_stazioni.md` (S4) records the case that led to the compressed clock: in SCENE1A, with real
timings, nothing went on the air in 30 minutes.

Tests in `test/prove_radio.cpp`:
- `radio:` “date-time group from the mission time and date”;
- `radio:` “with the mast raised the message is received in full, and FLASH first”;
- `radio:` “deep without antennas it is lost; the repeat on the next cycle can be received”;
- `radio:` “floating wire, VLF down to 120 m and 8 knots, 50% up to 12, blind after turns, parts at 20”;
- `radio:` “the satellite request downloads everything, lost ones included; above 72 degrees no satellite”;
- `radio:` “transmitting exposes you to direction finding, P = P_rete (1 - e^(-t/tau))” (UHF 1.5 s with ESM nearby, HF of
  160 s north of 72°, Soviet burst);
- `radio:` “communication windows and the ELF bell for FLASH traffic, for whoever has ELF”;
- `radio:` “background traffic supplies the serial numbers and the orders remain rereadable”;
- `radio R1:` “mission clock, 15-minute cycle and scaled windows”;
- `radio R1:` “transmitted and received ROE, judgment of launches and debriefing with the lost serials”;
- `radio R1:` “intelligence contact filled in at transmission, with the growing ellipse”;
- `radio nella missione:` “nothing in the Classic; mission orders from the briefing as serial 0”;
- `radio nella missione:` “at the antenna the traffic and the new orders are received, and they run the handler”;
- `radio nella missione:` “deep without the wire nothing is received”;
- `radio nella missione:` “transmitting with an enemy ship nearby gives it the player's bearing”;
- `radio R1 nella missione:` “radio file, intelligence from the truth, received ROE, report reward and SLOT buoy”;
- `radio nella missione vera:` “the broadcast goes on the air and is announced; without antennas nothing is
  received”;
- `radio R2:` “transmitted and received zones, circle and moving zone around the friendly boat”;
- `radio R2:` “deception recognizable by authentication; tasking expired; received late does not count”;
- `radio R2:` “mandatory sessions, missed sessions and the leash after two”;
- `radio R2 nella missione:` “moving protected zone, entry, verification of a false message and recall with the
  outcome”.

Tests in `test/prove_stazione_radio.cpp`:
- `stazione radio:` “archive from the most recent, mission orders kept apart, clipped selection”;
- `stazione radio:` “the transmission type cycles through all six, weather forecast included”;
- `stazione radio:` “line wrapping on words and on carriage returns”;
- `stazione radio:` “transmitting without an antenna is refused with the reason; the wire streams”.

Others: `test/prove_missioni.cpp` (`radio E6 e R3:` “the mission's radio key, orders, messages on condition, on
request and canceled”); `test/prove_scenario_missione.cpp` (`scenario:` “the radio files of the 22 originals load and
go on the air”, `scenario:` “in the originals' radio files the orders have their header and event messages go out”);
`test/prove_libreria_missioni.cpp` (`libreria I02 e S01:` “the mission's radio…”); `test/prove_strumenti_carta.cpp`
(`carta:` “point inside a polygon (water space zones)”).

## 7. Known limits and planned work

- **Half reception.** With reception at 50 percent the message arrives whole or not at all, one time in two. Dossier
  10 §4.8 proposed texts with missing groups; not done.
- **A single broadcast.** VLF and HF carry the same queue; there are no separate channels or airborne relays (TACAMO,
  Tu-142MR).
- **Satellite.** Coverage is a latitude threshold (72°), not the satellite's elevation over the theater. The download
  takes the messages already on the air, not those on the air at that moment.
- **ELF.** Only the Soviets have it; the 688 does not, even in missions after the end of 1989 (dossier 08 §9.6 saw it
  as a scenario option). The floating wire does not distinguish classes: the Alfa has it just like the 688.
- **Mast.** Transmitting does not look at speed: the mast at periscope depth is enough.
- **Direction finding.** The enemy strategic network is always present; the fix only gives a contact to units already
  in the mission, it does not send new aircraft.
- **Forecast with fixed weather.** With a fixed weather set by the mission the “forecast” goes out and you pay the
  exposure, but the reply never arrives: the bulletins do not run.
- **SLOT buoys.** None of the 22 original missions provides them (`slot.boe` absent, hence 0): today only missions
  that declare them use them.
- **Planned**: nothing decided beyond R1-R3, which are done (`docs/11_comandi_e_stazioni.md` §11).

## 8. References

- Code: `nucleo/radio.hpp`, `nucleo/src/radio.cpp` (`SalaRadio`, `ParametriRadio`, `parametri_di_missione`,
  `ricezione`, `avanza`, `trasmetti`, `giudica_lancio`, `ContattoIntelligence`, `dentro_zona`);
  `missioni/src/missione.cpp` (`radio_enhanced`, `passo_radio`, `radio_trasmetti`, `radio_slot`,
  `compila_intelligence`, `giudica_lancio_giocatore`, `contatto_da_radiogoniometria`, `ORIZZONTE_ESM_M`);
  `missioni/src/missione_meteo.cpp` (`bollettini_meteo`); `missioni/src/missione_forze.cpp`
  (`intelligence_della_forza`); `missioni/src/stazioni_missione.cpp` (`radio_*` orders);
  `app/stazione_radio.cpp`, `app/interfaccia.cpp` (Radio buttons).
- Data: `data/missioni/radio/<ID>.lua`; message texts in `tools/pipeline/esporta_motore.py`.
- Research: dossier 08 (§1-§9), dossier 10 (§0, §4, §5).
- Project: `docs/09_schema_missioni.md` §5.1; `docs/11_comandi_e_stazioni.md` §11 (S4, R1-R3);
  `docs/00_ROADMAP.md` item 22.
- Original: 1989 manual, “Radio Room” (`docs/originale/manuale_EN.txt`);
  `docs/originale/sensori_e_navigazione.md` §2-§3.
- Volume 1: `1_uso/04_periscopi_esm_radio.md` §4.7; Appendix A.
