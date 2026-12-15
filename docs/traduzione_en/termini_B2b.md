# Termini della sessione B2b (volume 2, parti D, E, F)

Italiano → inglese, una riga per termine. Per i termini del 1989 vale `docs/traduzione/glossario.md`. Convenzioni di
forma (rimandi, segnaposto, decimali, virgolette, marcatori): nota condivisa `B2b-convenzioni-traduzione.md`.

## Marcatori e struttura

| Italiano | Inglese | Note |
|---|---|---|
| STIMA, le STIME | ESTIMATE, the ESTIMATES | in grassetto come nell'originale |
| in arrivo | planned (Planned a inizio frase) | marcatore in grassetto; forma concordata con B2a |
| confidenza alta / media / bassa | confidence high / medium / low | |
| A che serve | What it is for | §1 di ogni capitolo |
| Il modello | The model | §2 |
| Fonti e confidenza | Sources and confidence | §3 |
| Classico ed Enhanced | Classic and Enhanced | §4 |
| Come si vede in gioco | How it shows in the game | §5 |
| Taratura e prove | Calibration and tests | §6 |
| Limiti noti e in arrivo | Known limits and planned work | §7 |
| Riferimenti | References | §8 |
| autore, revisione, stato, bozza, rivisto, curatore | author, review (Review of 30/10/2026), status, draft, reviewed, editor | riga d'autore, regola di B1 |
| capitolo, cap., volume, appendice | chapter, ch., Volume, Appendix | rimandi |
| il classico | the Classic | il gioco del 1989 come modalità |
| disassemblatore, principale (sessioni) | disassembler, main session | nomi delle sessioni autrici |

## Termini ricorrenti

| Italiano | Inglese | Note |
|---|---|---|
| battello | boat | il sottomarino del giocatore |
| quota | depth | |
| rilevamento | bearing | |
| distanza | range | |
| rotta | course | |
| antenna rimorchiata, schiera | towed array, array | |
| esca | decoy | «noisemaker» per l'oggetto del classico |
| rastrelliera | racks (stowage racks) | |
| pozzi verticali | VLS tubes | |
| sonarista | sonar operator | il personaggio dell'IA che riferisce |
| allerta | alert, alert level | |
| verità | truth | ciò che accade davvero, opposto al quadro del giocatore |
| quadro del giocatore | player's picture | |
| traccia (registrazione della partita) | trace | |
| traccia (sonar, TMA) | track | traccia solida → solid track |
| cascata (BTR) | waterfall | |
| quadro radio | radio plot | |
| parte del luogo (M7) | local party | come il titolo della scena S8 «The local party» (sessione D) |
| vetrino; vetrino di Dio; vista dal vivo | slide; God's-eye slide; God's-eye view | sandbox; scelte della principale, 14/12/2026 (anche recognition book, Captains' Roster) |
| spettatore | spectator | |
| cartolina, minicartoline | postcard, mini postcards | debriefing |
| albo d'onore | Honor Roll | |
| commissioni (carriera) | selection boards | |
| libreria (missioni) | library | |
| pacchetto | package | |
| scena di prova | test scene | |
| pagina di tiro | firing page | |
| consolle | console | |
| banchisa; pack | ice pack; pack | |
| volta del ghiaccio | ice canopy | |
| pilota del fondale | bottom-following pilot | |
| libretto di riconoscimento | recognition book | |
| museo | Museum | |
| missioni rapide | quick missions (titolo di F6: Quick Missions) | come A e B1 |
| rilievo delle 110 partite (del classico) | survey of the 110 Classic games (110-game survey) | come B1 |
| regola di simulazione | simulation rule | come volumi 1 e 2 A-C |
| titoli delle missioni della libreria e delle scene di prova | il campo `en` dei file Lua (sessione D) | es. S08 «Valona», S11 «Hold the Line», I17 «The Yekaterina Sill» |

## Interfaccia e messaggi

Voci d'interfaccia e messaggi di bordo dell'Enhanced citati nei capitoli, con la forma inglese usata nel testo.
Allineate il 14/12/2026 al catalogo di A (`data/motore/lingua/en/*.tsv`, `data/motore/testi/messaggi_bordo_en.tsv`):
«(catalogo)» segna le forme prese di lì. Le scritte delle stazioni (`app/interfaccia.cpp`) sono allineate dal
14/12/2026 dopo l'unione di A2; le voci senza riscontro nel catalogo (Lua, toml, registro) restano come sono.

| Italiano | Inglese usato | Capitolo |
|---|---|---|
| stazione Armi (F7) | Weapons station | D1, D2, D4 (classico: WEAPONS CONTROL PANEL) |
| stazione Sonar | Sonar station | D1 |
| «(DAL LANCIO)» | “(AT LAUNCH)” (catalogo) | D1 §5 |
| «A RISCHIO» | “AT RISK” (catalogo) | D1 §5 |
| DIRECT / CERCA / DETONATE | DIRECT / SEARCH / DETONATE | D1 §4 (WCR.CLS del classico) |
| comando via filo «abilita» | “enable” command | D1 §2.4 |
| tubi «ausiliari» | “auxiliary” tubes | D2 §5 (classico: AUXILLARY TUBES, refuso) |
| «esca pronta» | message 15 “Noisemaker ready to launch” (`MSG_ARMATO + esca`, anche per l'esca semovente) | D2 §5 |
| registro: «lancia un'esca», «lancia un'esca semovente» | “launches a decoy”, “launches a mobile decoy” | D2 §5 |
| messaggio 263 (Enhanced) «Testa del siluro attiva» | “Torpedo seeker active, {COMANDANTE}.” (catalogo) | D1 §5 |
| messaggio 264 (Enhanced) «Il siluro ha agganciato un bersaglio» | “Torpedo has acquired a target, {COMANDANTE}.” (catalogo) | D1 §5, D2 §5 |
| messaggio 265 (Enhanced) «Il siluro ha perso il contatto» | “Torpedo has lost contact, {COMANDANTE}.” (catalogo) | D1 §5, D2 §5 |
| messaggio 266 (Enhanced) «Siluro spento via filo» | “Torpedo shut down by wire: sinking without detonating.” (catalogo) | D1 §5 |
| messaggio 311 (Enhanced) «Sonar: siluro in acqua!» | “torpedo in the water” | D1 §5 |
| messaggi 438, 439 (Enhanced) scelta del punto di DIRECT | choosing the DIRECT point | D1 §5 |
| messaggi 233, 234 (Enhanced) nessuna arma / non filoguidata | no weapon / weapon not wire-guided | D1 §5 |
| messaggi classici 2, 39, 23, 24, 19, 38, 41 | torpedo launched; wire at risk (orig. “torpedo about to go off guidance”); guidance cable cut; ran out of fuel; underwater explosion; torpedo lost; search program | D1 |
| messaggio 15 (classico) «Esca acustica pronta al lancio» | “Noisemaker ready to launch” | D2 §5 |
| messaggi classici 43, 44 | noisemaker released / no longer active (citati per numero) | D2 |
| messaggio 224 (Enhanced) «Tubo ausiliario selezionato» | “auxiliary” tubes | D2 §5 |
| messaggio 364 (Enhanced) «Mina: posa non possibile» | “Mine: cannot lay it here, {COMANDANTE}.” (catalogo) | D4 |
| messaggio 366 (Enhanced) «Mina armata» | “Mine armed” | D4 §2.4 |
| messaggio 367 (Enhanced) «Mina posata» | mine laid | D4 |
| messaggio 368 (Enhanced) «Mina posata su un fondale inadatto: resta inerte» | “Mine laid on unsuitable bottom: it stays inert.” (catalogo) | D4 |
| messaggio 369 (Enhanced) «Esplosione di una mina» | mine explosion | D4 |
| messaggio 450 (Enhanced) «BQS-15 in trasmissione…» | BQS-15 transmitting | D4 |
| messaggio 451 (Enhanced) «BQS-15: mina a prua» | mine ahead | D4 |
| messaggio 452 (Enhanced) «BQS-15 spento» | BQS-15 off | D4 |
| missione S07 «Tappo» | “Cork” | D4 §6 (nome della prova) |
| missione S06 «Petroliere» | “Tankers” | D4 §6 |
| missione I04 «La porta di Ercole» | “The Gate of Hercules” | D4 §6 |
| messaggio 12-14 «Missile armato» (classico) | “Missile armed” | D3 §5 |
| messaggio 48 «Rilevato un lancio di missile» (classico) | “Detected a missile launch, captain!” | D3 §2.5 |
| messaggio 49 «Missile lanciato» (classico) | “Missile launched, captain” | D3 §2.3 |
| messaggio 50 «Un missile ha raggiunto il bersaglio» (classico) | “A missile has reached its target” | D3 §2.3 |
| messaggio 223 «Tubo lanciamissili selezionato» | “Missile tube selected” | D3 §5 |
| messaggio 226 arma non armata | weapon not armed | D3 §5 |
| messaggio 227 serve un bersaglio | a target is needed | D3 §5 |
| messaggio 228 solo unità di superficie | surface units only | D3 §5 |
| messaggio 229 serve la distanza | range needed | D3 §5 |
| messaggio 230 bersaglio troppo vicino | target too close | D3 §5 |
| messaggio 231 quota periscopica | periscope depth | D3 §5 |
| messaggio 232 «Non possiamo ancora lanciarne un altro» | “Can't launch another yet, Captain” | D3 §2.2; messaggio del 1989 (GAME.EXE: «can't launch another yet, captain») |
| messaggio 479 «Il missile ha agganciato il bersaglio» | “The missile has acquired the target” | D3 §2.9 |
| messaggi 348-365 (ricarica) | 348 reload started, 349 queued, 350 canceled, 351/352 start/end of quiet ship, 353-359 tube n reloaded, 360 disarmed, 361 weapon change with reload, 362 weapon selected for the tube, 363 must be disarmed first, 365 weapon not in the racks | D5 §5 |
| «esca pronta» | message 15 “Noisemaker ready to launch” | D5 §2.4 |
| riga FONTE / DISTANZA / MODO / RICERCA / PREPARAZIONE | SOURCE / RANGE / MODE / SEARCH / PREPARATION | D3 §2.9 (pagina di tiro) |
| «COPERCHIO CHIUSO» | “COVER CLOSED” | D3 §2.9 |
| marca «STIMA» sulla carta di tiro | “ESTIMATE” | D3 §2.9 |
| righe MISSIONE, STATO, NAVIGAZIONE, LANCIO, ORDINE, CONTROLLI | MISSION, STATUS, NAVIGATION, LAUNCH, ORDER, CHECKS | D3 §2.10 |
| stati VALIDA / RIPIANIFICA / NON VALIDA / FUORI FINESTRA | VALID / REPLAN / INVALID / OUT OF WINDOW (catalogo) | D3 §2.10 |
| «LIBRERIA VUOTA» | “LIBRARY EMPTY” | D3 §2.10 |
| debriefing «TLAM missione 0521: colpito …» / «perso prima di …» | “TLAM mission 0521: hit …” / “lost before …” | D3 §2.10 |
| BDA radio «BDA MISSIONE TLAM n: BERSAGLIO … COLPITO.» / «… NESSUN EFFETTO OSSERVATO SU ….» | “BDA TLAM MISSION n: TARGET … HIT.” / “… NO EFFECT OBSERVED ON ….” | D3 §2.10 |
| tasto Maiusc+L | Shift+L | D3 §2.9, §5 |
| spie PWR, ALN, RDY, DOOR, SLIDE, FIRE; Weapons Launch Console; MK 117 FIRE CONTROL | invariate | D3 §2.9 |
| tabella della sala siluri: limiti «solo IA», «what-if», «solo nel modo moderno» | “AI only”, “what-if”, “modern mode only” | D5 §2.1 |
| motivi dei divieti «in servizio dal …», «ritirata nel …», «negata dalla missione», «nucleare», «non al deposito» | “in service from …”, “retired in …”, “denied by the mission”, “nuclear”, “not in depot” (catalogo) | D5 §2.3 |
| 200 «Rumori di rottura dal bersaglio, {COMANDANTE}.» | “Breaking-up noises from the target, {COMANDANTE}.” (catalogo) | E2 §5 |
| 201 «Esplosione secondaria a bordo del bersaglio!» | secondary explosion (“Secondary explosion aboard the target!”) | E2 §5 |
| 202 «Il bersaglio si è fermato: eliche ferme, {COMANDANTE}.» | the target has stopped (“Target has stopped: screws stopped, {COMANDANTE}.”) | E2 §5 |
| 203 «Il bersaglio sbanda e imbarca acqua.» | listing and taking on water (“Target is listing and taking on water.”) | E2 §5 |
| 204 «Il bersaglio è affondato, {COMANDANTE}.» | sunk (“Target has sunk, {COMANDANTE}.”) | E2 §5 |
| 205 «Intercettata una richiesta di soccorso: abbandonano la nave.» | distress call (“Distress call intercepted: they are abandoning ship.”) | E2 §5 |
| 206 «Unità nemiche dirigono sul punto dell'attacco.» | “Enemy units closing the attack position.” (catalogo) | E2 §5 |
| 207 «Intercettato dalla radio del bersaglio: incendio nel deposito.» | fire in the magazine (“Intercepted from target's radio: fire in the magazine.”) | E2 §5 |
| 208 «Intercettato dalla radio del bersaglio: allagano il deposito.» | magazine flooded (“Intercepted from target's radio: they are flooding the magazine.”) | E2 §5 |
| 430 «Immersione d'emergenza! Avanti tutta, alla quota di sicurezza.» | “Emergency deep! All ahead full, to safe depth.” (catalogo) | E3 §2.7 |
| 431 rilevamento costante | steady bearing (“Sonar: contact on a steady bearing, closing, bearing {RIL}!”, catalogo) | E3 §2.7 |
| 432 allarme collisione | collision alarm (“Collision alarm! Contact very close, bearing {RIL}!”) | E3 §2.7 |
| 433 quasi collisione con unità non in contatto | “Near collision with a unit we didn't hold, {COMANDANTE}!” (catalogo) | E3 §2.7 |
| 434 quasi collisione | “Near collision, {COMANDANTE}: we passed within two hundred meters.” (catalogo) | E3 §2.7 |
| 435 cavo vicino | warning 435 (“Sonar: the ship bearing {RIL} is streaming a towed array, the cable is close!”) | E3 §2.7 |
| 436 impigliati nel cavo | fouled (“We're fouled in a cable! The screw won't turn, {COMANDANTE}.”) | E3 §2.7 |
| 437 toccato il cavo | touched cable (“We touched a towed array cable, {COMANDANTE}.”) | E3 §2.7 |
| stazione Stato | Status station (classico: STATUS PANEL) | E3 §5 |
| 420 esplosioni in superficie | the sonar operator hearing the bursts (“Sonar: surface explosions at a steady rate, gunfire, bearing {RIL}!”) | E4 §5 |
| 421 vampe di cannone | gun flashes (“Lookout: gun flashes, bearing {RIL}!”) | E4 §5 |
| 422 colonne d'acqua vicine | shell splashes close aboard (“Shell splashes close aboard, {COMANDANTE}!”) | E4 §5 |
| 423 colpi d'avvertimento sulla prua | warning shots across the bow (“Warning shots across our bow, {COMANDANTE}.”) | E4 §5 |
| 424 periscopio d'attacco | attack periscope hit (“The attack periscope isn't responding!”, catalogo) | E4 §5 |
| 425 periscopio di ricerca colpito | search periscope hit (“The search periscope is hit!”, catalogo) | E4 §5 |
| 426 schegge sulla testa | fragments on the head (“Splinters on the periscope head: glass cracked, water coming in!”, catalogo) | E4 §5 |
| 427 colpito un albero | a mast (“A mast has been hit, {COMANDANTE}!”, catalogo) | E4 §5 |
| 428 colpo in pieno sulla vela | direct hit (“Direct hit on the sail, {COMANDANTE}!”) | E4 §5 |
| 429 illuminanti | star shells (“Flares in the sky, bearing {RIL}: they're looking for us.”, catalogo) | E4 §5 |
| 453 entrati nelle acque territoriali | entering territorial waters (“We have entered another country's territorial waters, {COMANDANTE}.”) | E4 §5 |
| 454 usciti dalle acque territoriali | leaving territorial waters (“We are out of territorial waters.”, catalogo) | E4 §5 |
| 455 bombe d'avvertimento | warning charges (“Explosions in the water: warning charges, {COMANDANTE}!”) | E4 §5 |
| opzione K «NEMICI (ASW, CANNONI)» | option K “ENEMIES: …” (catalogo: «NEMICI: » + FACILE/NORMALE/REALISTICO/MINACCIA PERCEPITA) | E4 §5 |
| difficoltà: facile, normale, realistico, minaccia percepita | easy, normal, realistic, perceived threat | E4 §5 |
| Ctrl+D (immersione d'emergenza) | Ctrl+D (emergency deep) | E4 §5 |
| difficoltà ASW: facile / normale (predefinita) / realistico / minaccia percepita | easy / normal (default) / realistic / perceived threat | E5 §2.10 (CLI invariata: `--asw facile\ |
| «NEMICI (ASW, CANNONI)» (opzione K) | “ENEMIES: …” (catalogo) | E5 §5 |
| livello del briefing «PORTATE ASW NEMICHE» | “ENEMY ASW RANGES” | E5 §5 |
| etichette sulla carta: TONFO, SUS, FUMOG., DIP, BOA ATT., SIL.AER., ESM AER. | SPLASH, SUS, SMOKE, DIP, ACT.BUOY, AIR TORP, AIR ESM (catalogo; SUS e DIP invariati nel codice) | E5 §5 |
| vista «Verità» | “Truth” view | E5 §5 |
| registro: «X ammara: la nave madre non c'è più» | “X ditches: the mother ship is gone” | E5 §7 |
| 380 «Comandante, aereo antisommergibile in zona.» | (forma breve: ASW aircraft on station) catalogo: “Captain, ASW aircraft in the area.” | E5 |
| 381 «Sonar: tonfo in superficie, rilevamento {RIL}.» | splash on the surface; proposta: “Sonar: splash on the surface, bearing {RIL}.” | E5 |
| 382 «Sonar: aereo in sorvolo, {COMANDANTE}.» | aircraft overhead; proposta: “Sonar: aircraft overhead, {COMANDANTE}.” | E5 |
| 383 «Sonar: sonar a immersione, rilevamento {RIL}, {COMANDANTE}!» | dipping sonar; proposta: “Sonar: dipping sonar, bearing {RIL}, {COMANDANTE}!” | E5 |
| 384 «Periscopio: fumogeno in superficie, {COMANDANTE}.» | smoke marker in periscope view; proposta: “Periscope: smoke marker on the surface, {COMANDANTE}.” | E5 |
| 385 «Sonar: segnalatore SUS, attacco simulato.» | SUS, simulated attack; proposta: “Sonar: SUS signal, simulated attack.” | E5 |
| 386 «Sonar: ping di boa attiva, rilevamento {RIL}.» | active buoy ping; proposta: “Sonar: active buoy ping, bearing {RIL}.” | E5 |
| 387 «Sonar: siluro aviolanciato in acqua, rilevamento {RIL}!» | air-launched torpedo in the water; catalogo: “Sonar: air-dropped torpedo in the water, bearing {RIL}!” | E5 |
| 388 «ESM: radar d'aereo in modo periscopio, {COMANDANTE}!» | aircraft radar in periscope mode on ESM; proposta: “ESM: aircraft radar in periscope mode, {COMANDANTE}!” | E5 |
| 389 «Radio: l'aereo amico ci passa un contatto.» | contact passed by friendly aircraft; proposta: “Radio: friendly aircraft is passing us a contact.” | E5 |
| 408 «Comandante, la vela affiora!» | “the sail is broaching”; proposta: “Captain, the sail is broaching!” | E7 |
| 409 «Sonar: transitorio impulsivo, nessun contatto.» | (descritto) the sonar hearing a transient with no contact; proposta: “Sonar: impulsive transient, no contact.” | E7 |
| bollettino «possibili rovesci», «possibili banchi» | “showers possible”, “fog patches possible” | E7 §2.7 |
| tipo di rapporto «previsione» | “forecast” | E7 §2.7, §7 |
| modi del meteo: Semplificato / Realistico / Fissato dall'autore | Simplified / Realistic / Set by the author | E7 §2.9 |
| tasto 6 alla Radio, poi 7 | key 6 in the Radio Room, then 7 | E7 §5 |
| W (scelta del meteo nella scelta della missione) | W | E7 §5 |
| menu Ctrl+O della carta: «SERVE IL CREPUSCOLO O LA NOTTE», «CIELO COPERTO» | “NEEDS TWILIGHT OR NIGHT”, “OVERCAST” (catalogo) | E8 §5 |
| carichi alternativi «sosus», «barriera», «guerra», «eco», «kiev_1987», «ricerca» | lasciati come chiavi, con traduzione fra parentesi: “barriera” (barrier), “guerra” (war), “eco” (echo), “ricerca” (search) | E5 §2.1 |
| msg 458 «Radar acceso: ci possono intercettare» | “Radar on: we can be intercepted, {COMANDANTE}.” (catalogo) | E6 §5 |
| msg 459 «Radar spento» | “Radar off” | E6 §5 |
| msg 312 «Ci stanno pingando» | “We're being pinged” | E6 §5 |
| SILURO IN ACQUA (allarme d'intercettazione, cfr. msg 311) | TORPEDO IN THE WATER | E6 §2.12 |
| SILURO IN ACQUISIZIONE (msg 475) | TORPEDO ACQUIRING | E6 §2.12 |
| sensore «forza» (contatto d'intelligence) | sensor “force” (`forza`) | E6 §2.8, §5 |
| sensore «transitorio» | sensor “transient” (`transitorio`) | E6 §2.12 |
| «CONTACT REPORT» | “CONTACT REPORT” (inglese anche nel codice, `missione_forze.cpp`) | E6 §2.8 |
| «LUOGO» (statistiche e serie della sandbox) | “LOCAL” (`LUOGO`) | E6 §2.7 |
| «COMANDANTE IA: fase - motivo» (pannello) | “AI CAPTAIN: phase - reason” (catalogo) | E6 §2.17 |
| «X non decolla: l'hangar di Y è bruciato» (registro) | “X does not take off: Y's hangar has burned” | E6 §2.13 |
| ping «ti tengo» | “got you” ping | E6 §2.6, §2.11 |
| reazione «pedina» (registro) | “trail” (`pedina`) reaction | E6 §2.11 |
| ritirata_ia «siluro», «colpito», «collisione», «ping» | “torpedo”, “hit”, “collision”, “ping” (identificatori fra backtick) | E6 §2.12 |
| opzione «1990+» | “1990+” | E6 §2.14 |
| livello «della missione» (sandbox) | “FROM MISSION” (catalogo) | E6 §2.17 |
| minaccia aerea (EMCON) | “air threat” | E6 §2.15 |
| FLASH «avviso radio» | “radio warning” FLASH | E6 §7 |
| sorvola … sotto i 500 piedi (registro INCSEA) | “overflies … below 500 feet” | E6 §2.11 |
| S08 «Valona» | S08 “Valona” | E6 §2.7 |
| S11 «Tenete il confine» | S11 “Hold the Line” | E6 §2.7 |
| S24 «Quota zero» | S24 “Zero Depth” (`Quota zero`) | E6 §2.11 |
| secondario «tre rotte» (S20) | “three courses” | E6 §7 |
| Volume 1, cap. 8 «Il nemico» | Volume 1, chapter 8 “The enemy” | E6 §5 |
| «SALA ANALISI» | “ANALYSIS ROOM” | E9 |
| «SALA ANALISI - REPLAY» | “ANALYSIS ROOM - REPLAY” | E9 |
| «SALA ANALISI - STATISTICHE DELLA SANDBOX» | “ANALYSIS ROOM - SANDBOX STATISTICS” | E9 |
| «SALA ANALISI - SERIE DELLA SANDBOX» | “ANALYSIS ROOM - SANDBOX SERIES” | E9 |
| «SALA ANALISI - STATISTICHE GLOBALI» | “ANALYSIS ROOM - OVERALL STATISTICS” (catalogo) | E9 |
| «SALA PIANI - EDITOR DI MISSIONE» | “PLANNING ROOM - MISSION EDITOR” | E9 |
| «IN CARICA» (timbro dell'albo) | “IN COMMAND” | E9 |
| «IV REA.» (didascalia dello spaccato, Alfa) | “IV REA.” (invariato: `OTSEK` in `app/interfaccia.cpp` non passa da `tr`) | E9 |
| «(SEGUE) n/m», «(FINE)» | “(CONTINUED) n/m”, “(END)” | E9 |
| Esc rifiuta, F7 sala siluri, Invio in mare (piede del briefing) | ESC  DECLINE MISSION, F7  TORPEDO ROOM, ENTER  PUT TO SEA (catalogo) | E9 |
| ESC INDIETRO, P REPLAY, SINISTRA PRIMA, DESTRA DOPO | ESC BACK, P REPLAY, LEFT PREVIOUS, RIGHT NEXT | E9 |
| G COMANDANTE / GIOCATORE, TAB SCHEDA | G COMMANDER / PLAYER, TAB CARD | E9 |
| ESC DEBRIEFING, INVIO CONTINUA / FINE | ESC DEBRIEFING, ENTER CONTINUE / END | E9 |
| «CON IDENTIFICA VA AL TELEMETRO» (libretto) | “IDENTIFY SENDS IT TO THE RANGEFINDER” | E9 |
| «FILTRO: PATTO / FREGATA / LANCIATORI» | “FILTER: PACT / FRIGATE / LAUNCHERS” | E9 |
| «12 TAVOLE» | “12 PLATES” | E9 |
| TUTTE (scheda del filtro) | ALL | E9 |
| «COSA VEDO» | “WHAT I SEE” | E9 |
| «ALTRE 5 SOPRA», «ALTRE 5 SOTTO» | “5 MORE ABOVE”, “5 MORE BELOW” | E9 |
| tavola «luci» | “lights” plate | E9 |
| Schermata dei comandi (F11) | Controls screen | E9 |
| Manovra (F4), Armi (F7), Radio (F2), Carta (F6) | Ship Control, Weapons, Radio, Chart (nomi delle stazioni come B1) | E9 |
| font «Fosforo 688», «Incisione 688», «Stampino URSS» | “Phosphor 688”, “Engraving 688”, “USSR Stencil” | E9 |
| «DI 1A CLASSE» (esempio di resa degli ordinali) | lasciato in italiano, con glossa “1st class” | E9 |
| riga «TRAFFICO CIVILE» della sandbox | “CIVIL TRAFFIC” row (catalogo) | E10 |
| «NAVI CIVILI NEI TEATRI» / «NESSUNO» | “MERCHANTS IN THEATERS” / “NOBODY” (catalogo) | E10 |
| «radar di navigazione civile» (ESM, `nav_civ`) | “civilian navigation radar” | E10 |
| categoria ROE «mercantili» | “merchants” | E10 |
| «ATTENZIONE» (avviso del pipeline) | lasciato “ATTENZIONE” (stringa stampata dallo strumento) | E10 |
| msg 484 «BQS-15: troppo veloci per quello che vediamo davanti, {COMANDANTE}.» | (citato solo per numero) proposta: “BQS-15: too fast for what we can see ahead, {CAPTAIN}.” | E11 |
| msg 486 «Sondatore: ghiaccio basso sopra di noi, {COMANDANTE}.» | (solo numero) catalogo: “Ice sounder: low ice overhead, {COMANDANTE}.” | E11 |
| msg 487 «Sonar del ghiaccio: chiglia a prua!» | (solo numero) proposta: “Ice sonar: keel ahead!” | E11 |
| msg 488 «acqua libera sopra» | “Ice sounder: open water overhead.” (catalogo) | E11 |
| msg 489 «alberi bloccati dal ghiaccio» | “masts blocked by the ice” | E11 |
| msg 312 «Ci stanno pingando» | “We're being pinged” | E11 |
| missione I16 «Il bastione bianco» | “The White Bastion” | E11 |
| missione I17 «La soglia di Ekaterina» | “The Yekaterina Sill” | E11 |
| vetrino S9 «Lo Sturgeon sotto il pack» | “The Sturgeon under the pack” | E11 |
| pagina del fondale (Ctrl+H) / pagina della volta | seabed page / canopy page | E11 |
| Riprendi da qui | Resume from here | F1 |
| passo di 2 s (commento del codice) | 2 s step | F1 |
| Spruance ha scoperto Los Angeles | Spruance has detected Los Angeles | F1 (da `testo_en` del registro) |
| Colpo mancato | missed (“… missed by …”) | F1 (da `testo_en`) |
| sorvola … contro l'accordo INCSEA | overflies … against the INCSEA agreement | F1 (da `testo_en`) |
| Riportare a casa il battello | Bring the boat home | F1 (dal codice) |
| Rispettare le regole d'ingaggio e le zone protette | Follow the rules of engagement and the protected areas | F1 (dal codice) |
| 460 «Sonar: un'arma in acqua a rilevamento {RIL}, non è diretta a noi.» | Sonar: a weapon in the water bearing {RIL}, not aimed at us. (catalogo) | F1 |
| 461 «Sonar: colpi d'artiglieria, rilevamento {RIL}.» | Sonar: gunfire, bearing {RIL}. | F1 |
| 462 «Vedetta: vampe di cannone, rilevamento {RIL}.» | Lookout: gun flashes, bearing {RIL}. | F1 |
| 463 «Sonar: rumore d'urto fra due scafi, rilevamento {RIL}.» | Sonar: collision noise between two hulls, bearing {RIL}. (catalogo) | F1 |
| SECRET; SEKRETNO | SECRET; SEKRETNO | F1 (invariati) |
| DEBRIEFING - | DEBRIEFING - | F1 |
| RAPPORTO DI CAMPAGNA - (Alfa) | PATROL REPORT - (catalogo) | F1 |
| I O O LA ROTELLA ZOOM, TRASCINA SPOSTA | I O OR WHEEL ZOOM, DRAG PANS (catalogo) | F1 |
| EVENTO i DI n | EVENT i OF n | F1 |
| MOMENTI SALIENTI; TUTTI GLI EVENTI | HIGHLIGHTS; ALL EVENTS | F1 |
| FRECCE EVENTO  TAB TUTTI/SALIENTI  V VERITA'/QUADRO  I O ZOOM  S STATISTICHE  INVIO AVANTI | ARROWS EVENT  TAB ALL/HIGHLIGHTS  V TRUTH/PICTURE  I O ZOOM  S STATISTICS  ENTER NEXT | F1 |
| ESC CHIUDI; R RIPRENDI DA QUI; P REPLAY; E ESITO | ESC CLOSE; R RESUME FROM HERE; P REPLAY; E OUTCOME | F1 |
| (NON NOTO ALLORA) | (NOT KNOWN AT THE TIME) | F1 |
| RAPPORTO DI MISSIONE; RAPPORTO DI CAMPAGNA (Alfa) | MISSION REPORT; PATROL REPORT (catalogo) | F1 |
| ESITO | RESULT (catalogo; il tasto resta E OUTCOME) | F1 |
| OBIETTIVI; fatti SU richiesti | OBJECTIVES; done OF required | F1 |
| ARMI E BERSAGLI; ORDINI NON RISPETTATI | WEAPONS AND TARGETS; ORDERS NOT FOLLOWED | F1 |
| INVIO: RAPPORTO ACINT; INVIO CHIUDE | ENTER: ACINT REPORT; ENTER CLOSES | F1 |
| ACINT REPORT; RAPPORTO ACINT (GRU) | ACINT REPORT; ACINT REPORT (GRU) | F1 |
| NESSUN CONTATTO REGISTRATO A LUNGO | NO CONTACT RECORDED FOR LONG (catalogo) | F1 |
| PATROL REPORT; DONESENIE O POKHODE | invariati | F1 |
| In memoriam | In memoriam | F1 |
| Missione conclusa (barra del Classico) | Mission over | F1 (come la libreria: «Mission over») |
| somma esatta × situazione × avversario × realismo × pericolo = totale | exact sum × situation × opponent × realism × danger = total | F2 |
| REALISMO PIENO (: NESSUN AIUTO ACCESO) | FULL REALISM: NO AIDS ON (catalogo) | F2 |
| GPS «1990+» | “1990+” GPS | F2 |
| formula `soccorso` USN | for heroism in the rescue of men at sea | F2 (da carriera.toml `formula_en`) |
| formula `soccorso` VMF | For courage and selflessness displayed in saving human lives at sea | F2 (da carriera.toml `formula_en`) |
| Solo orecchie | Ears only | F3 (achievement.toml `nome_en`) |
| Elusione, Occhio alle mine, Aggirate, Sotto il rotore | Evasion, Mine eyes, Steered clear, Under the rotor | F3 (achievement.toml `nome_en`) |
| Sotto il fuoco | Under fire | F3 (achievement.toml `nome_en`) |
| bacheca: «?» per i nascosti; «12 su 20» | trophy case: “?”; “12 of 20” | F3 |
| PING ATTIVI | PINGS SENT (catalogo) | F4 |
| PING / SPAZZATE SONAR | PINGS / SONAR SWEEPS | F4 |
| SPAZZATE DEL BQS-8 | BQS-8 SWEEPS | F4 |
| Riprendi da qui | Resume from here | F5 |
| SALA ANALISI - REPLAY | ANALYSIS ROOM - REPLAY | F5 |
| SEGUI IL BATTELLO | FOLLOW THE BOAT (CLICK) (catalogo) | F5 (come vol. 1) |
| CIO' CHE SAPEVI | WHAT YOU KNEW | F5 (come vol. 1) |
| TUTTE LE UNITA' | ALL UNITS | F5 (come vol. 1) |
| ESC ESCI, V LETTURA, INVIO RIPRENDI DA QUI | ESC EXIT, V VIEW, ENTER RESUME HERE (catalogo) | F5 |
| «R  RIPRENDI DA QUI» | R  RESUME FROM HERE (catalogo) | F5 |
| RIPRENDERE IL COMANDO DA T+HH:MM:SS? | RESUME COMMAND FROM T+HH:MM:SS? | F5 |
| RICOSTRUZIONE DELLA SITUAZIONE | REBUILDING THE SITUATION (catalogo) | F5 |
| RIPRESA DA T+HH:MM:SS | RESUMING FROM T+HH:MM:SS | F5 (schermata d'attesa) |
| RIPRESA DA T+HH:MM:SS - NON CONTA PER LA CARRIERA | RESUMED FROM T+HH:MM:SS - DOES NOT COUNT FOR THE CAREER | F5 (debriefing) |
| ANCHE LA NUOVA RIPRESA NON CONTA PER LA CARRIERA. | THE NEW RESUMPTION DOES NOT COUNT FOR THE CAREER EITHER. (catalogo) | F5 |
| Condizione normale (evento `posti_di_combattimento`, livello 0) | Secure from battle stations | F5 |
| Missione rapida (scheda) | Quick mission | F6 (come vol. 1) |
| Riportare a casa il battello (obiettivo) | Bring the boat home | F6 |
| Operazione COLD HARBOR | Operation COLD HARBOR | F6 |
| origine «rapida», «editor», «libreria» | “quick”, “editor”, “library” | F6, F7 |
| Editor (scheda) | Editor | F7 |
| + Nuova missione, + Da una originale | + New mission, + From an original | F7 (come vol. 1) |
| LIB., IMP. | LIB., IMP. | F7 (invariati) |
| SALA PIANI | PLANNING ROOM | F7 (come vol. 1) |
| schede: Missione, Unità, Rotte, Zone, Obiettivi, Regole, Briefing, Prova | Mission, Units, Routes, Areas, Objectives, Rules, Briefing, Test (sulle linguette: MISN, UNIT, RTES, AREA, OBJ, RULE, BRF, TEST) | F7 |
| Radio (Enhanced) | Radio (Enhanced) | F7 |
| voce STIMA: AOB AL PERISCOPIO, TMA AL MATE | ESTIMATE item: AOB AT PERISCOPE, TMA ON MATE (catalogo) | F7 |
| obiettivi: affondare, colpire, proteggere, raggiungere, scoprire, non essere scoperto, sopravvivere, minare, variabile, contatto, foto, zona inviolata, TLAM arrivati, scatola, identificare, telemetro, rotta stimata | sink, hit, protect, reach, detect, remain undetected, survive, mine, variable, contact, photo, inviolate zone, TLAMs arrived, box, identify, rangefinder, estimated course | F7 |
| condizioni dell'editor (tempo, unità colpita, unità fuori, giocatore in zona, fuori zona, unità in zona, allarme, giocatore ha lanciato, ostile ha lanciato, variabile, regola scattata, obiettivo compiuto, giocatore sotto/sopra i nodi, giocatore a quota, in superficie, alberi alzati, contatto su, senza contatto su, ping vicino, unità vede, unità non vede, vicino al cavo, unità in superficie, in avaria, a rimorchio, giocatore ha trasmesso, evento, unità classifica, giocatore vicino a) | time, unit hit, unit out, player in zone, out of zone, unit in zone, alarm, player has launched, hostile has launched, variable, rule fired, objective accomplished, player below / above knots, player at depth, on the surface, masts raised, contact on, no contact on, ping nearby, unit sees, unit does not see, near the cable, unit on the surface, disabled, in tow, player has transmitted, event, unit classifies, player near | F7 |
| azioni dell'editor (messaggio, fine missione, variabile, comportamento, vai a, entra in scena, cue ASW, allarme, sposta zona, radio, situazione, posa mine, avaria, rimorchia, molla il rimorchio, esercitazione, attacca unità, lancia missile, quota, rumore, comanda mine, togli unità, salvati) | message, end mission, variable, behavior, go to, enter the scene, ASW cue, alarm, move zone, radio, situation, lay mines, breakdown, tow, cast off tow, exercise, attack unit, launch missile, depth, noise, command mines, remove unit, rescued | F7 |
| riconoscimento «tutti salvati» | “all rescued” achievement | F7 |
| SALA ANALISI - STATISTICHE DELLA SANDBOX | ANALYSIS ROOM - SANDBOX STATISTICS | F8 |
| IN FIGURA | GRAPHS (catalogo) | F8 (come vol. 1, lì minuscolo) |
| TAB PAGINA SEGUENTE, ESC INDIETRO | TAB NEXT PAGE, ESC BACK | F8 |
| Colpo mancato | Missed shot | F8 |
| (XN) | (XN) | F8 (vol. 1 scrive “(×N)”) |
| LUOGO | LOCAL | F8 |
| SALA ANALISI - SERIE DELLA SANDBOX | ANALYSIS ROOM - SANDBOX SERIES | F8 |
| TAB PAGINA  FRECCE NUMERO O SCORRONO  CLIC SU UNA PARTITA: IL REPLAY | TAB PAGE   ARROWS FIGURE OR SCROLL   CLICK A GAME: THE REPLAY (catalogo) | F8 |
| volte SU totale; a segno SU lanciate | times OF total; hits OF launched | F8 (vol. 1: “how many OF how many”) |
| VETRINO DELL'IA | GOD'S-EYE SLIDE (catalogo) | F8 (come vol. 1) |
| Nuova missione, Da una originale | New mission, From an original | F8 |
| MESSAGGIO PERSO | MESSAGE LOST | F8 (come vol. 1) |
| DF, DF DELLA RETE | DF, NETWORK DF | F8 (come vol. 1) |
| CREDUTA | SEEN AS (catalogo: «CREDUTA {}» → «SEEN AS {}») | F8 (come vol. 1) |
| FORZE (famiglia d'interventi) | FORCES | F8 |
| messaggio 499 (Enhanced) «Ghiaccio nuovo sopra di noi, {COMANDANTE}: la polynya si chiude.» | citato solo per numero; proposta: “New ice above us, {COMANDANTE}: the polynya is closing.” | F8 |

## Termini per capitolo

Termini fissati dai traduttori dei singoli capitoli (oltre a quelli comuni sopra).

### D1, D2, D4, E1

| Italiano | Inglese | Note |
|---|---|---|
| testa (del siluro) | seeker | anche “seeker head”; testa attiva/passiva/mista → active/passive/mixed seeker |
| filo di guida, filoguidato | guidance wire, wire-guided | messaggio del classico: “guidance cable cut” |
| rocchetto (del filo) | spool | “pays out its spool” |
| filo «a rischio» | wire “at risk” | |
| impostazioni prima del lancio | presets before launch | campi del tubo; campi toccati → touched fields |
| corsa / ricerca / verifica / inseguimento / riacquisizione | run / search / verification / homing / reacquisition | fasi del siluro |
| esploso / spento / esaurito / perso | detonated / shut down / exhausted / lost | fine del siluro |
| attivazione (della testa), abilita | enable | run to enable (RTE) |
| quota di corsa / quota di ricerca | run depth / search depth | |
| soffitto / pavimento | ceiling / floor | preset Mk 48 |
| serpentina / cerchio / dritto | snake / circle / straight | schemi di ricerca |
| anti-circolare | anti-circular run (ACR) | |
| segui-scia | wake homer, wake-homing | 53-65K |
| spoletta, spoletta di prossimità | fuze, proximity fuze | grafia US “fuze” |
| aggancio / rifiuto | lock-on / rejection | eventi `aggancio`, `esca_rifiutata` |
| esca sedotta | decoy seduced | |
| forza di bersaglio | target strength (TS) | |
| rateo di virata | turn rate | |
| autonomia | endurance | |
| testata | warhead | |
| carica cava | shaped charge | Sting Ray |
| intercapedine (doppio scafo) | interhull space | |
| aviolanciato | air-dropped (torpedo) | |
| siluri leggeri | lightweight torpedoes | |
| armi antisom | ASW weapons | |
| tiro di risposta | snap shot in return | `tiro_di_risposta` |
| esperienza del sonarista: recluta / medio / esperto | recruit / average / expert | `[filo_ia.*]` |
| punto d'incontro | intercept point | |
| esca ferma / esca semovente | stationary decoy / mobile decoy | ADC Mk 2 / MG-74, MOSS |
| lanciatore d'esche | decoy launcher | tubi ausiliari 5 e 6 |
| disturbo (dell'esca sulla testa) | jamming | `ACCECAMENTO_M` |
| «quasi ferma» | “nearly stationary” | sotto 2 m/s |
| estensione (dell'eco) | extent | |
| falsa scia della virata | the turn's “false wake” (knuckle) | |
| allontanarsi a tutta forza | open at flank speed | navi contro siluro |
| posarsi sul fondo, battello posato | settle on the bottom, bottomed boat | |
| mina a influenza | influence mine | enum `influenza` |
| mina-razzo | rocket mine | enum `mina_razzo` |
| mina-siluro | torpedo mine | enum `mina_siluro` |
| posa, posatore, posamine | laying, layer, minelayer | |
| ormeggiata / ormeggio | moored / mooring | |
| fondale (profondità dell'acqua) | water depth | per le mine; “bottom” quando è il fondo |
| inerte | inert | |
| campo minato | minefield | |
| sonar da mine | mine-hunting sonar | BQS-15, MG-70, MG-24 |
| spazzata | sweep | BQS-15 |
| lobi laterali | side lobes | |
| contro-scoperta | counter-detection | |
| aggirare le mine | steer around mines | `evita_mine` |
| in silenzio (unità) | running silent | |
| contanavi | ship counter | |
| dragare | sweep (mines) | |
| obiettivi di minamento | minelaying objectives | |
| sfiato / getto / pennacchi / cupola bassa / profonda | blowout / jet / plumes / low dome / deep | regimi delle esplosioni |
| anello scuro (slick) | dark ring (slick) | |
| cupola di spruzzi | spray dome | Kolsky |
| gobba | hump | |
| gonna di spruzzi | spray skirt | |
| ricaduta, base surge, nebbia | fallback, base surge, mist | |
| chiazza di schiuma | foam patch | |
| pulsazioni, sussulti | pulsations, heaves | |
| impulso della bolla | bubble pulse | |
| palla di fuoco / schegge / nube / fungo / lampo | fireball / fragments / cloud / mushroom / flash | |
| deposito (munizioni) | magazine | |
| focolare | fire (fire base) | Heskestad |
| flusso di galleggiamento | buoyancy flux | Briggs |
| messa in scena | staging | |
| fotografie del debriefing | debriefing snapshots | |

### D3, D5, SCHEMA_AUTORI

| Italiano | Inglese | Note |
|---|---|---|
| carico (delle armi) | loadout | titolo D5: Loadout and Reloading |
| ricarica, ricaricare | reload, reloading | |
| sala siluri (schermata pre-missione) | torpedo room | |
| locale siluri (`LocaleSiluri`) | torpedo room (per classe) | §2.2 «The torpedo rooms» |
| posto (in rastrelliera) | space | «one space in the racks» |
| deposito (della missione) | depot | |
| dotazione | allowance | `dotazione` fra backtick la prima volta |
| scorte (armi) | stocks | |
| compito (carichi per compito) | task | task loadouts |
| divieti | restrictions | |
| scheda (arma) | weapon card | |
| esca mobile, esche dei lanciatori | mobile decoy, launcher decoys | |
| carrello (di caricamento) | skid | hydraulic skid (Sturgeon) |
| culatta | breech | |
| colpo (rumore di ricarica) | bang | |
| silenzio a bordo | quiet ship | ordine `silenzio_a_bordo` |
| armamento (stato del tubo) | arming | vuoto → reloading → loaded → arming → armed |
| porta (del tubo) | muzzle door | |
| caricatore automatico | automatic loader | Alfa |
| modo moderno | modern mode | |
| minamento | minelaying | |
| gestore (dell'arma, script) | handler | |
| registro (della missione) | log | |
| stazione Armi | Weapons station | |
| rifiuto (messaggio) | refusal | |
| salva | salvo | |
| canale (difesa antiaerea) | channel | «ties up a channel»; saturazione → saturation |
| affusto (Phalanx) | mount | |
| posti di combattimento | general quarters | |
| forze spente | forces off | |
| inganni (difese) | countermeasures | |
| missili antiaerei | surface-to-air missiles | |
| capsula (Harpoon) | capsule | |
| pozzo, pozzi verticali | VLS tube(s) | |
| piano di tiro | fire plan | |
| punto previsto | predicted point | |
| accensione del seeker | seeker activation | |
| aggancio, agganciare (missile) | lock-on, acquire / lock onto | |
| scatola (RBL), ventaglio (BOL), serpentina (TASM) | box, fan, serpentine | |
| semiapertura | half-angle | |
| autodistruzione | self-destruct | DSTR |
| di traverso (errore) | across, cross error | |
| radente (Harpoon 84C) | sea-skimming | |
| tratta sul mare / a terra | sea leg / overland leg | |
| ordine d'esecuzione (TLAM) | execute order | |
| ora sul bersaglio | time on target | |
| pacchetto di missioni | mission package | |
| libreria di bordo | onboard library | |
| sicuro di sé e sbagliato | confident and wrong | dossier 27 §4 |
| fotografia (dei livelli) | snapshot | |
| prova (del byte) | roll | «two independent rolls» |
| antisom a distanza | standoff antisubmarine weapons | |
| comandante dell'IA | AI commanding officer | |
| contatto lungo (radar) | long-held contact | |
| rilievo delle 110 partite | 110-game survey | come B2a |
| schema (per gli autori) | template | titolo SCHEMA_AUTORI |
| sigla (del capitolo) | code | |
| tavole del kit | the kit's plates | |

### E2, E3, E4

| Italiano | Inglese | Note |
|---|---|---|
| trave dello scafo | hull girder | E2 |
| resistenza della trave | girder strength | E2; `k_classe` |
| modulo minimo di regolamento (IACS) | minimum rule section modulus (IACS) | E2 §2.5 |
| coefficiente di blocco | block coefficient | E2 |
| momento flettente, taglio | bending moment, shear | E2 |
| carichi d'inerzia (d'Alembert) | inertia loads (d'Alembert) | E2 |
| stazione (dello scafo) | station | E2 |
| opera viva | underwater body | E2 |
| carena (volume) | underwater hull | E2 |
| semilarghezza | half-breadth | E2 |
| centro di carena | center of buoyancy | E2 |
| baricentro | center of gravity | E2 |
| GM intatto | intact GM | E2 |
| cella stagna | watertight cell | E2 |
| compartimentazione | subdivision | E2 |
| paratia di collisione | collision bulkhead | E2 |
| locale | compartment | E2 |
| cassa laterale | side tank (wing tank per le petroliere) | E2 |
| deposito (munizioni) | magazine | E2, E4 |
| deposito corazzato | armored magazine | E2 (Iowa) |
| stiva, cisterna (petroliera) | hold, cargo tank | E2 |
| permeabilità | permeability | E2 |
| nafta, gasolio, benzina avio | fuel oil, diesel, avgas | E2 |
| perdita (di una paratia) | leakage | E2 |
| soglia di cedimento | failure threshold | E2 |
| paratia squarciata / ceduta | ruptured / collapsed bulkhead | E2 |
| aperture di coperta | deck openings | E2 |
| acqua imbarcata | shipped water | E2 |
| pelo libero, superfici libere | free surface, free surfaces | E2 |
| metodo della falsa posizione (variante dell'Illinois) | false-position method (regula falsi, Illinois variant) | E2 |
| sussulto, rollio, beccheggio | heave, roll, pitch | E2 |
| masse aggiunte, smorzamento, frequenze proprie | added masses, damping, natural frequencies | E2, E3 |
| sbandamento, assetto, appoppamento | list (heel), trim, trim by the stern | E2 |
| apprua (si) | trims by the bow | E2 §1 |
| falla | hole | E2, E3, E4 |
| frusta (della bolla) | whipping | E2 |
| inarcamento, insellamento | hogging, sagging | E2 |
| rottura della chiglia | keel break | E2 |
| asportata (prua/poppa) | blown off | E2 |
| troncone | piece (broken piece) | E2 |
| a candela (poppa) | standing on end | E2, didascalia |
| proietto | shell (round) | E2, E4 |
| schegge | fragments | E2, E4 |
| squadre (controllo danni) | repair parties | E2 |
| qualità del controllo danni | damage control quality | E2 |
| tamponare, controallagare | plug, counterflood | E2 |
| motopompe | portable pumps | E2 |
| allagamento d'emergenza (deposito) | emergency flooding | E2 |
| sensibilità del deposito | sensitivity (S) | E2; `sensibilita_deposito` |
| fungo (dell'esplosione) | mushroom cloud | E2 |
| petroliera in zavorra, gas inerte | tanker in ballast, inert gas | E2 |
| abbandono nave | abandon ship | E2 |
| ritirata, soccorso | withdrawal, rescue | E2 |
| nave menomata | crippled | E2; `menomata` |
| fuori combattimento | out of action | E2, E4 |
| condannata (nave) | doomed | E2 |
| colpo di grazia | coup de grâce | E2 |
| integrità dell'originale | the original's integrity | E2, E4 |
| scafo per i danni | damage hull | E2, E3 |
| regola d'impatto / classica / di simulazione | hit rule / Classic rule / simulation rule | E2 |
| rumori di rottura | breakup noises | E2 |
| esplosione secondaria | secondary explosion | E2 |
| pedinamenti | trailing operations | E3 |
| piastrelle anecoiche | anechoic tiles | E3 |
| duomo (sonar) | sonar dome | E3 |
| vela, falsatorre | sail, fairwater | E3, E4 |
| scafo resistente | pressure hull | E3 |
| timoni della vela, timoni orizzontali | sail planes, stern planes | E3 |
| quota di collasso, quota di collaudo | collapse depth, test depth | E3 |
| test degli assi separatori | separating axis test | E3 |
| urtante | striking unit | E3 |
| urto radente | glancing impact | E3 |
| parti a lama | blade-like parts | E3 |
| squarcio | gash | E3 |
| ammaccatura | dent | E3 |
| rigidezza | stiffness | E3 |
| scossa / scossone | jolt / shudder | E3 |
| schianto, stridio, pale | crash, screech, blade strikes | E3 |
| speronamento | ramming | E3 |
| quasi collisione | near miss | E3 |
| anticollisione (IA) | collision avoidance | E3 |
| immersione d'emergenza | emergency deep | E3, E4 (USN) |
| rilevamento costante | constant bearing | E3 |
| impigliarsi (nel cavo) | foul (the cable) | E3 |
| pesce del VDS | VDS fish | E3 |
| urto voluto | deliberate bump | E3 |
| monte sottomarino | seamount | E3 |
| riconoscimenti | commendations | E3, E4 |
| pezzo (d'artiglieria) | gun | E4 |
| colpi pronti | ready-service rounds | E4 |
| cadenza | rate of fire | E4 |
| carica di scoppio | bursting charge | E4 |
| velocità iniziale | muzzle velocity | E4 |
| tavola di volo | time-of-flight table | E4 |
| angolo di caduta | angle of fall | E4 |
| errore in direzione / in distanza | error in deflection / in range | E4 |
| direzione del tiro (5"/38) | fire control director | E4 |
| spazio pericoloso | danger space | E4 |
| tiro radente | flat fire | E4 |
| spoletta a percussione / di prossimità (VT) | point-detonating fuze / proximity (VT) fuze | E4 |
| rimbalzo | ricochet | E4 |
| tonfo (proietto inerte) | dud splash | E4 |
| raffica | burst | E4 (AK-630, AK-230) |
| binato | twin mount | E4 |
| affusto | mount | E4 |
| tamburo (Mk 45) | drum | E4 |
| colpo d'avvertimento | warning shot | E4 |
| bomba d'avvertimento | warning charge | E4 |
| illuminante | star shell | E4 |
| colpi d'aggiustamento | adjustment rounds | E4 |
| vampe | gun flashes | E4 |
| colonne d'acqua | shell splashes | E4 |
| cadute (sulla carta) | falls of shot | E4 |
| posto di combattimento | battle stations | E4 |
| condizione III | Condition III | E4 |
| vedette, plancia (della vela) | lookouts, bridge | E4 |
| piuma (della testa) | feather | E4 |
| sagoma esposta | exposed silhouette | E4 |
| punto di mira | aim point | E4 |
| fuoco amico, cessate il fuoco | friendly fire, cease fire | E4 |
| armi libere / trattenute (ROE) | weapons free / weapons hold | E4 |
| acque territoriali, paese costiero | territorial waters, coastal state | E4 |
| artiglieria fra navi | ship-versus-ship gunfire | E4 |
| sparo (conteggio) | firing | E4 §5: l'uscita di una canna |
| principiante (difficoltà) | novice | E4 |
| perdita al fondo | bottom loss | E4 |
| scelta di gioco | game design choice | E2, E4 |

### E5, E7, E8

| Italiano | Inglese | Note |
|---|---|---|
| ASW aereo | airborne ASW | titolo E5 |
| mezzo (aereo ASW) | platform | colonna «Mezzo» → Platform |
| pattugliatore antisommergibile | (ASW) maritime patrol aircraft | |
| boa sonora, sonoboa | sonobuoy, buoy | |
| schema di posa | buoy pattern, sonobuoy pattern | |
| posare (boe) | lay; drop (singola boa) | |
| errore di posa | drop error | |
| sonar a immersione; calare, dip | dipping sonar; dip, lower | ciclo: approach, lowering, listening, ping, raising, jump to the next station |
| stazione di ricerca; salto | search station; jump | |
| in caccia | in prosecution / while hunting | |
| tonfo (di boa, di siluro) | splash | |
| fumogeno | smoke marker | |
| siluro col paracadute, aviolanciato | parachute-retarded torpedo; air-launched torpedo | |
| bombe (PLAB) | depth bombs, PLAB bombs | |
| carico predefinito; carichi alternativi | default load; alternative loads | |
| tempo in zona (TOS) | time on station (TOS) | |
| cambio (stato C) | relief | |
| rientro (stato X) | return (to base) | |
| inseguimento (stato I) | trailing | |
| localizzazione | localization | |
| verifica | verification | |
| stabilizzazione (boa) | settling | |
| portata indicativa | nominal range | |
| mare max; mare N | max sea state; sea state N | |
| guasto (boa) | failure | |
| passiva omni / direzionale | passive omni / directional | |
| attiva a comando | command-activated active | DICASS, RGB-55A |
| infrasonora | infrasonic | |
| batitermografo | bathythermograph | SSQ-36 |
| radar-faro | radar beacon | RLB |
| ping-secondi | ping-seconds | |
| deriva | drift | |
| canali; boe seguite | channels; monitored buoys | |
| eccesso di segnale | signal excess (SE) | |
| rivelazione | detection | |
| biologici | biologics | |
| falso allarme | false alarm | |
| rumore magnetico in gamma | magnetic noise in gammas | |
| distanza obliqua | slant range | |
| punto di minima distanza | point of closest approach | |
| striscia spazzata | swept swath | |
| barriera, campo, cerchio, cuneo, chevron, trappola, incrocio | barrier, field, circle, wedge, chevron, trap, cross | schemi |
| box DICASS, passaggio MAD | DICASS box, MAD pass | |
| scacchiera, barriera circolare, barriera stretta, intercettazione | checkerboard, circular barrier, tight barrier, intercept | schemi sovietici |
| datum fresco / medio / vecchio | fresh / medium / old datum | |
| ricerca d'area | area search | |
| fix vecchio | stale fix | |
| rischio per passo | per-step hazard | |
| in linea (Ka-27) | in line abreast | |
| compagno (del gruppo) | wingman | |
| quadrifoglio (passaggi MAD) | cloverleaf | |
| a girasole (ricerca MAD) | in a sunflower pattern | distinto dal quadrifoglio (cloverleaf) |
| punto di sgancio; sganciare | drop point; drop | |
| ingresso in acqua col mare | water entry in a seaway | |
| armi libere / trattenute | weapons free / weapons tight | ROE |
| attacco simulato | simulated attack | SUS Mk 84 |
| luci di navigazione, anticollisione | navigation lights, anti-collision lights | |
| elicottero imbarcato | embarked helicopter | |
| appontare; ammarare | land on deck; ditch | |
| nave madre | mother ship | |
| finestra di Snell | Snell window | |
| sorvolo | overflight; «aereo in sorvolo» → aircraft overhead | |
| uscire di scena | leave the scene | |
| equipaggio esperto / medio / scarso | expert / average / poor crew | |
| sortita | sortie | |
| piana di Porcupine; scarpata delle Fær Øer | Porcupine Abyssal Plain; Faeroe slope | |
| fascia (del dossier) | band | |
| stato del mare (scala di Douglas) | sea state (Douglas scale) | |
| altezza significativa | significant wave height (Hs) | |
| mare da vento; swell, onda lunga | wind sea; swell | |
| regime sinottico | synoptic regime | |
| prefrontale, settore caldo, postfrontale, bloccato | prefrontal, warm sector, postfrontal, blocked | |
| bora chiara e scura | clear bora and dark bora | |
| ciclone esplosivo, flusso nebbioso | explosive cyclone, foggy flow | |
| fumo di mare | sea smoke | |
| spruzzo gelante | freezing spray | |
| trombe marine | waterspouts | |
| ottavi (di nubi) | oktas | |
| plafond | ceiling | |
| coperto | overcast | |
| nebbia d'avvezione, di radiazione, da precipitazione | advection, radiation, precipitation fog | |
| foschia | haze | |
| cella temporalesca; lampo; colpo | thunderstorm cell; flash; stroke | |
| nube-mare | cloud-to-sea | |
| bollettino; avviso di burrasca / di tempesta | weather bulletin; GALE WARNING / STORM WARNING | |
| tendenza: in peggioramento / miglioramento / stazionaria | trend: deteriorating / improving / steady | |
| visibilità buona / moderata / scarsa | good / moderate / poor visibility | |
| testa (del periscopio) | (periscope) head | |
| piuma | feather | |
| errore di quota (periscopio) | depth-keeping error | |
| tremolio | shake | |
| la vela affiora; affioramento | the sail broaches; broaching | |
| cavo d'onda | wave trough | |
| mare al traverso / in poppa / di prua | beam sea / following sea / head sea | |
| colpi di mare | sea slaps | |
| scariche HF | HF static | |
| barba del vento | wind barb | |
| semplificato / realistico / fissato dall'autore | simplified / realistic / set by the author | modi del meteo |
| periodo d'incontro | encounter period | |
| mare formato | fully developed sea | |
| luce ambiente | ambient light | |
| crepuscolo nautico | nautical twilight | |
| illuminanti | illumination rounds | |
| luce di sala | compartment lighting | |
| intensificatore; bassa luminosità e TV; camera termica | image intensifier; low-light TV; thermal imager | |
| lembo illuminato; falce; gobba; scia sul mare | bright limb; crescent; gibbous; glitter path | |
| punto nave astronomico | celestial fix | |
| macchia di fluoresceina | fluorescein patch | |

### E6

| Italiano | Inglese | Note |
|---|---|---|
| STIMA DI GIOCO | GAME ESTIMATE | marcatore in grassetto; alla prima occorrenza anche `STIMA DI GIOCO` fra backtick (è la dicitura dei commenti del codice) |
| simmetria | symmetry | principio dell'IA |
| nucleo / missione (parti del codice) | core / mission | |
| percezione | perception | |
| vista automatica | automatic sighting | |
| traccia solida | solid track | |
| qualità, durata (del contatto) | quality, duration | campi `qualita`, `durata` |
| eccesso di segnale | signal excess | |
| specchio della schiera | the array's mirror image / mirror ambiguity | |
| teste (dei periscopi) | periscope heads, heads | come in C10 |
| alberi | masts | |
| fanali | (navigation) lights | |
| sagoma | silhouette | |
| portata a vista / della sagoma / dei fanali | visual range / silhouette range / lights range | |
| chiglie (del ghiaccio), echi delle chiglie | ice keels, keel echoes | |
| transitori dello scafo | hull transients | |
| soffiata (d'emergenza) | (emergency) blow | |
| paesaggio sonoro | soundscape | come in C3 |
| idrofoni d'intercettazione | intercept hydrophones | |
| biologico | biologic | |
| livelli del sonarista: recluta, medio, esperto | recruit, average, expert | |
| avversario (carriera): impreparato, regolare, veterano, élite | opponent: untrained, regular, veteran, elite | |
| rivalutazione | reassessment | |
| riga sola | single line | |
| falso contatto; fedeltà | false contact; fidelity | |
| vibrazione del cavo della schiera | strumming of the array cable | |
| libretto (identificazione a vista) | booklet | libretto di riconoscimento → recognition book |
| parte creduta | believed side | `lato_creduto` |
| gamba (TMA) | leg | |
| mascone | bow (port or starboard); in tabella “bow offset” | |
| oltre il traverso | abaft the beam | |
| scarto (TMA) | residual | |
| sezione aurea | golden-section search | |
| raddrizzamento della schiera | array straightening | |
| rinuncia | give-up, giving up | |
| paranoia (0 distratta, 1 normale, 2 all'erta, 3 paranoica) | paranoia (0 distracted, 1 normal, 2 on alert, 3 paranoid) | |
| vigilanza; avvicinamento; tracce medie | vigilance; closing in; medium tracks | tabella COMPORTAMENTI_2 |
| allerta della forza / della formazione | force alert / formation alert | |
| discesa dell'allerta | (alert) decay | |
| posto di combattimento | battle stations | |
| situazione: pace, crisi, guerra | situation: peace, crisis, war | |
| provocazione | provocation | |
| armi libere / trattenute | weapons free / weapons held | |
| categoria trattenuta | category on hold | ROE per categoria |
| parte del luogo; luogo | local party | M7 |
| quadro radio; dato (radio) | radio plot; (radio) datum | |
| quota d'antenna | antenna depth | |
| ciclo del broadcast; finestra | broadcast cycle; window | |
| copiare (il messaggio) | copy | |
| spia (vetrino) | spy | F8 §2.7b |
| disturbo (radio, vetrino) | interference | `disturbo_radio` |
| falso ordine | false order | |
| raffica HF | HF burst | |
| rete strategica | strategic network | radiogoniometria |
| bersaglio agganciato | locked target | `agganciato` |
| caccia sul dato | hunt on the datum | |
| rinvio (per esperienza) | postponement | |
| area d'azione mobile | moving haven | zone dei sottomarini amici |
| tenere sotto (un sottomarino) | hold down | |
| pedinamento; pedinatore; pedinato | trailing; trailer; trailed boat | |
| pedinamento ravvicinato | close trailing | |
| cono sordo | deaf cone | |
| minimo avvicinamento | closest point of approach (CPA) | |
| anticollisione | collision avoidance | |
| ritirata | withdrawal | |
| tiro di risposta | return fire | snap shot del dossier |
| transitorio di lancio | launch transient | |
| stimolo (evasione): ping lontano, tonfo, sorvolo, ping vicino, siluro, siluro vicino | stimulus: distant ping, splash, overflight, close ping, torpedo, torpedo close | |
| velocità dosata / silenziosa | measured / quiet speed | |
| posarsi sul fondo | bottom (verb), bottoming | |
| cassa squarciata | ruptured (ballast) tank | |
| carico (dell'unità) | loadout | |
| stelle d'efficacia | effectiveness stars | |
| distanza d'armamento | enable run | |
| testa mista | seeker mode mixed | |
| dotazione di salve | salvo allowance | |
| scorta (armi delle navi) | stowage | |
| deposito (pezzo d'artiglieria) | magazine | |
| elicottero imbarcato; appontaggio | embarked helicopter; landing on | |
| scatola pulita | clean box | `scatola_pulita` |
| pilota del fondale | bottom-following pilot | |
| franco | clearance | |
| acqua comoda / minima | comfortable / minimum water | |
| aggiramento a vista | avoidance by sight | |
| freno d'emergenza | emergency brake | |
| sonar da mine; varco | mine-detection sonar; gap | |
| navigazione incerta / stimata | uncertain navigation / dead reckoning | |
| punto nave | fix | |
| fondo creduto | believed bottom | |
| comandante prudente | prudent captain | |
| sondatore della volta | ice canopy sounder | |
| sonar fuori scafo; pesce (VDS) | off-board sonar; fish | |
| comandante IA | AI commander | |
| condotta (comandante IA) | conduct | |
| regolazioni per parte | per-side settings | |
| interruttori di confronto; levette | comparison switches; toggles | |
| esche mobili | mobile decoys | |
| rilievo (delle 110 partite) | survey | |
| impronta | fingerprint | |
| da nascosto (S22) | from hiding | |

### E9, E10, E11

| Italiano | Inglese | Note |
|---|---|---|
| tela | canvas | E9 |
| fascia (della palette) | band | E9 |
| rampa (di colori) | ramp | E9 |
| retinatura, retino di Bayer | dithering, Bayer dither | E9; «retino» delle zone/fondo → hatching |
| al pixel più vicino | nearest-neighbor | E9 |
| nitida (uscita) | crisp (valore `nitida`) | E9, modo d'uscita F10 |
| maschera (CRT), riga di scansione | mask, scan line | E9 |
| centrale | control room | E9 (F9) |
| lamiera; «Lamiera di bordo» (variante A) | plating; “Ship's Plating” | E9; `grafica/lamiera` invariato |
| «Il quadro di comando» (variante C) | “The Control Board” | E9; `grafica/quadro` invariato |
| piede (della schermata) | footer | E9; piede comune → common footer; piede di cerimonia → ceremony footer |
| riga d'aiuto | help line | E9 |
| tasti a spia | lamp keys | E9 |
| spia | indicator light / light | E9 |
| filo d'oro (tasto predefinito) | gold rim | E9 |
| vetro, campo a vetro, elenco nel vetro | glass, glass field, list in the glass | E9 |
| targhetta | nameplate | E9 |
| linguetta | tab | E9 |
| testata | header | E9 |
| modulo continuo (telescrivente) | teletype continuous form | E9 |
| fori di trascinamento | tractor-feed holes | E9 |
| foglio | sheet | E9 |
| voce a puntini | dotted-leader entry | E9 |
| timbro della classifica | classification stamp | E9 |
| posto libero | empty slot | E9 |
| cartellino (albo) | name card | E9 |
| fototessera | ID photo | E9 |
| albo | roster | E9 (≠ albo d'onore → Honor Roll) |
| fascicolo | service record | E9 |
| bacheca | showcase | E9 |
| esito (schermata) | outcome | E9 |
| schedario, scheda tecnica | card index, data sheet | E9 |
| tavola (bozze, libretto) | plate | E9 |
| spaccato | cutaway | E9 |
| allestimento generico | generic fit-out | E9 |
| mobilia della carta | chart furniture | E9 |
| cartiglio | title block | E9 |
| scandagli | soundings | E9 |
| tinte di quota | hypsometric tints | E9 |
| barbe del vento | wind barbs | E9 |
| segni del lucido | overlay marks | E9 |
| cadute (sulla carta) | drops | E9; senso incerto |
| rette del punto nave | lines of position of the fix | E9 |
| medaglione | medallion | E9 |
| sagoma (arma, libretto) | silhouette | E9 |
| oculare | eyepiece | E9 |
| intensificatore | image intensifier | E9 |
| reticolo | reticle | E9 |
| stadimetro | stadimeter | E9 |
| foschia, fumo di mare | haze, sea smoke | E9 |
| strisce di schiuma, spruzzaglia | foam streaks, spindrift | E9 |
| piume dei periscopi | periscope feathers | E9 |
| illuminanti | star shells | E9 |
| tughe, alberi a traliccio, fumaioli, imbarcazioni | deckhouses, lattice masts, funnels, ship's boats | E9 |
| opera viva | underwater hull | E9 |
| sbandamento, assetto, immersione | heel, trim, sinkage | E9 |
| tronconi | sections (hull broken into sections) | E9 |
| falle | holes | E9 |
| filo di lavoro | worker thread | E9 |
| istantanea | snapshot | E9 |
| foro stenopeico | pinhole model | E9 |
| motocannoniera | gunboat | E9 (Hauk) |
| cianciolo | purse seiner | E9, E10 |
| peschereccio costiero, petroliera costiera | coastal trawler, coastal tanker | E9 |
| nave oceanografica | research vessel | E9 |
| portarinfuse | bulk carrier | E9 |
| a proravia del traverso | forward of the beam | E9 |
| visiera liscia / con foglie di quercia | plain visor / with oak leaves | E9 |
| barretta, controspalline | ribbon bar, shoulder boards | E9 |
| rombo (distintivo) | diamond | E9 |
| distintivo del comandante | command badge | E9 |
| pedana dei periscopi; ferro di cavallo | periscope stand; horseshoe | E9 |
| finestrelle d'allarme; pulsanti coperti; levette; tamburi | alarm annunciator windows; guarded pushbuttons; toggle switches; drum counters | E9 |
| schermi sotto la cappa | hooded screens | E9 |
| pennelli dei radar | radar sweeps | E9 |
| pavimento / tetto (scala della cascata) | floor / ceiling | E9 |
| bagliore, grana | glow, grain | E9 |
| fascio puntato; ciechi | steered beam; blind ones (sectors) | E9 |
| segnalibri (tracker) | bookmarks | E9 |
| cieco di poppa | stern blind sector | E9 |
| ripetitore di manovra | maneuvering repeater | E9 |
| l'ordinato contro l'attuale | ordered against actual | E9 |
| riserva (font) | fallback | E9 |
| corsia (traffico) | lane | E10 |
| spezzata | polyline | E10 |
| schema di separazione | traffic separation scheme | E10 |
| ventagli | fans | E10 |
| portata (corsia) | flow | E10 |
| scarto laterale | lateral offset | E10 |
| rimorchio (peschereccio) | tow | E10 |
| ora solare | mean solar time | E10 |
| fuga (delle navi) | flight | E10 |
| tetto (di navi) | cap | E10 |
| lampare | lampara boats | E10 |
| tonno bianco; pesce azzurro | albacore; pelagic fish | E10 |
| zona grigia (Barents) | the Grey Zone | E10 |
| Ouessant | Ushant | E10 |
| Gibilterra, Celtica, Baltico, Faroe (teatri) | Gibraltar, Celtic, Baltic, Faroe | E10 |
| Golfo di Kola | Kola Inlet | E10 |
| Fossa Sud-Adriatica | South Adriatic Pit | E10 |
| appunti 26 | notes 26 | E10 |
| banchisa; pack pluriennale; primo anno | ice pack; multiyear pack; first-year | E11 |
| volta del ghiaccio, la volta | ice canopy, the canopy | E11 |
| chiglia (di ghiaccio), cresta | keel, ridge | E11 |
| pescaggio (chiglia) | draft | E11 |
| ghiaccio livellato | level ice | E11 |
| polynya / polynye; canali | polynya / polynyas; leads | E11 |
| nilas | nilas | E11 |
| deriva a tratti | piecewise drift | E11 |
| sondatore verso l'alto | upward-looking sounder | E11 |
| spazzata delle chiglie | keel sweep | E11 |
| quadro della volta | canopy picture | E11 |
| pagina del fondale / della volta | seabed page / canopy page | E11 |
| fessure termiche | thermal cracking | E11 |
| radenza | grazing | E11 |
| sotto la banchisa (blocco) | under the ice pack; under-ice block | E11 |
| punto nave batimetrico; a stima | bathymetric fix; dead reckoning | E11 |
| segui-scia | wake-homers | E11 |
| soffiata d'emergenza | emergency blow | E11 |
| sonar da ghiaccio | ice sonar | E11 |
| intercettatore | intercept receiver | E11 |

### F1, F2, F3, F4

| Italiano | Inglese | Note |
|---|---|---|
| registro degli eventi | event log | F1; «il registro» → the log |
| registro dei messaggi | message log | Ctrl+L |
| coda dei messaggi | message queue | |
| messaggio critico | critical message | `critico` |
| sottopasso | substep | |
| gancio alla fonte | source hook | |
| esito; esito dettagliato | outcome; detailed outcome | |
| pagina dell'esito | outcome page | |
| completezza; riuscita | completeness; success | voci C e R del punteggio |
| vincoli (obiettivi) | constraints | |
| interesse (di un evento) | interest | 0-100 |
| noto (evento) | known | «noto falso» → known false |
| inquadratura | framing | |
| momenti salienti | highlights | |
| figurina (dell'evento) | vignette | accanto a minicartolina (mini postcard) |
| icona di riserva | fallback icon | |
| fotografia (dell'istante) | photograph | |
| alzo (camera) | elevation | |
| voce a puntini | dotted-leader entry | |
| in negativo | in reverse video | |
| lamiera della consolle | console sheet metal | |
| GDO | DTG | date-time group |
| navi maggiori | major ships | |
| sessione mancata; compito scaduto | missed session; task expired | tipi di evento radio |
| fix radiogoniometrico | direction-finding fix | |
| testa fuori (periscopio) | head up | esposizione lunga |
| posti di combattimento; condizione normale | battle stations; normal condition (stand-down) | |
| intercettatore (allarme siluro) | intercept receiver | |
| sonar da mine | mine-hunting sonar | |
| margine di collasso | crush margin | |
| anticipo medio (classificazioni) | mean lead time | |
| reazioni IA: tiene_sotto, allontana, ascolta, copre, pedina | hold down, open, listen, cover, trail | valori di `classe_arma`, identificatori lasciati accanto |
| fasi del comandante IA: transito, pattuglia, attacco, difesa, ritirata | transit, patrol, attack, defense, withdrawal | |
| giornale d'epoca; comunicato TASS | period newspaper; TASS communiqué | |
| punteggio di missione; voce | mission score; item | |
| discrezione (voce S) | stealth | |
| efficienza; danni; violazioni | efficiency; damage; violations | |
| esposizione | exposure | |
| moltiplicatore; situazione; avversario; realismo; pericolo | multiplier; situation; opponent; realism; danger | |
| impreparato, regolare, veterano, élite | unprepared, regular, veteran, elite | |
| aiuti | aids | |
| giudizio (a parole) | grade | livelli da carriera.toml `en`: outstanding … unsatisfactory |
| fasi compresse | compressed phases | |
| carriera breve | short career | |
| commissione; commissione mancata | selection board; failure of selection | |
| in zona / sotto zona / sopra zona | in zone / below zone / above zone | termini USN delle promozioni |
| congedo; pensione | separation; retirement | |
| caratteristica dello zampolit | zampolit's character reference | |
| esami di guardia (VMF) | watch-standing exams | |
| provvedimenti | disciplinary actions | |
| rimozione dal comando | relief of command | |
| corte marziale; degradazione | court-martial; reduction in rank | |
| inchiesta (colpa o fatalità) | board of inquiry (fault or misfortune) | |
| richiamo (USN); biasimo (VMF) | letter of reprimand; censure | provvedimenti |
| richiamo (categoria d'esito, `richiamato`) | recall | esito della missione |
| trasferimento a terra | transfer ashore | |
| indulgenza: realistica, indulgente, arcade | leniency: realistic, lenient, arcade | |
| carriera «aperta» | “open” career | |
| fascicolo | service record | |
| albo dei comandanti | Captains' Roster | |
| note caratteristiche | fitness reports | |
| graduatoria «1 di N»; pari grado | “1 of N” ranking; peers | |
| anagrafica | personal data | |
| incarichi | billets | |
| decorazioni personali, di reparto, automatiche | personal, unit, automatic decorations | «di reparto» → unit awards |
| al coraggio | for gallantry | Navy and Marine Corps Medal / Order “For Personal Courage” |
| distintivi | insignia | |
| motivazione | citation | formule da carriera.toml `formula_en` |
| barretta; nastrini; dispositivo | ribbon bar; ribbons; device | |
| postuma | posthumous | |
| riconoscimenti (achievement) | achievements | |
| misura; livelli (bronzo, argento, oro); ambito; condizioni | measure; levels (bronze, silver, gold); scope; conditions | |
| categorie: tattico, stealth, tecnico, storico, carriera, editor, nascosto | tactical, stealth, technical, historical, career, editor, hidden | |
| bacheca | trophy case | |
| medaglioni | medallions | |
| schede (comandanti storici) | cards | |
| impresa | feat | |
| caduti | those killed / the fallen | |
| cumulate (statistiche) | cumulative statistics | |
| primati | records | |
| livello irradiato | radiated level | |
| spazzate del sonar | sonar sweeps | |
| pedinamento; in coda | trailing; trailing (astern) | |
| avvisi delle chiglie | keel-clearance warnings | |
| urti col ghiaccio | ice strikes | |

### F5, F6, F7, F8

| Italiano | Inglese | Note |
|---|---|---|
| ripresa («Riprendi da qui») | resume (“Resume from here”) | sostantivo: the resume; partita ripresa → resumed game |
| ricostruzione (della ripresa) | reconstruction | |
| seme | seed | |
| regola (di simulazione) Classico/Enhanced | simulation rule | “Enhanced simulation rule” |
| impronta (della partita, dei parametri) | fingerprint | |
| impronta (SHA-256 del pacchetto) | hash | `impronta` resta in backtick |
| codice partita | game code | |
| codice missione (rapide) | mission code | |
| codice sandbox | sandbox code | |
| fotogramma; fotogramma chiave | frame; keyframe | traccia del replay |
| segnalibro | bookmark | record `E` |
| interesse (evento) | interest | |
| linea del tempo, timeline | timeline | |
| lettura (verità/quadro) | view | come vol. 1 §10.4 |
| lettura (riquadro in alto a destra) | readout | come vol. 1 |
| profilo verticale | vertical profile | |
| replay dal vivo / vista dal vivo | live replay / God's-eye view | scelta della principale, 14/12/2026 |
| replay del dopo | after-action replay | |
| storico degli ordini, registro degli ordini | order history, order log | |
| carico di partenza (Sala siluri) | starting load (Torpedo Room) | |
| lucido della carta | chart overlay | |
| fondale (batimetria) | bathymetry; water depth; bottom | «carta d'epoca o fondale vero» → period chart or real bathymetry |
| fondale VGA (immagine) | VGA background | |
| luogo del Sole | position of the Sun | |
| fascicolo | service record | |
| albo dei comandanti | Captains' Roster | come vol. 1 |
| comandante (della carriera) | commander | come vol. 1 |
| comandante IA | AI captain | come vol. 1 cap. 12 |
| esito; pagine dell'esito | outcome; outcome pages | |
| provvedimento | disciplinary action | |
| riconoscimenti (carriera) | achievements | come vol. 1 |
| rifinitura estetica (variante A/C) | visual polish (variant A/C) | E9 §2.9 |
| sala analisi | analysis room | |
| missione rapida, rapida | quick mission | |
| tipologie: pattuglia, caccia, antinave, scorta, ricognizione, minamento, inserimento | patrol, hunt, anti-surface, escort, reconnaissance, minelaying, insertion | come vol. 1 cap. 11 |
| forze 1 poche, 2 medie, 3 molte | 1 light, 2 medium, 3 heavy | |
| paranoia 0 distratta, 1 normale, 2 all'erta, 3 paranoica | 0 distracted, 1 normal, 2 alert, 3 paranoid | |
| momento (alba, giorno, tramonto, notte) | time of day (dawn, day, dusk, night) | |
| ASW aereo | airborne ASW | come vol. 1 |
| unità di pregio | high-value unit | |
| gruppo d'altura | ocean task group | |
| in rada | at anchor in the roadstead | |
| esfiltrazione; incursori; ospiti | exfiltration; naval commandos; passengers | |
| avversario impreparato, regolare, veterano, d'élite | unprepared, regular, veteran, elite | |
| scrittore (`scrivi_missione_lua`) | writer | |
| verifica (editor): errori, attenzioni | verification: errors, warnings | |
| ambiente Lua isolato | sandboxed Lua environment | |
| libreria dei comportamenti 1/2 | behavior library 1/2 | |
| comportamenti: solo rotta, nave, sottomarino, aereo, pedinamento, pedinamento ravvicinato | route only, ship, submarine, aircraft, trailing, close trailing | |
| cono sordo | baffles | |
| zone radio: d'azione, libera ASW, protetta | operating area, ASW free area, protected area | da verificare con C11 |
| mine in sicurezza; comandate da terra | safed mines; shore-controlled mines | |
| luci: moto, fonda, pesca, manovra_limitata, non_governa, spente | underway, at anchor, fishing, restricted in ability to maneuver, not under command, off | valori lasciati fra parentesi |
| cisterne: zavorra, zavorra_inerte | ballast, inerted ballast | |
| parte del luogo; «LUOGO» | local party; “LOCAL” | |
| il Patto | the Pact | come vol. 1 |
| regolazioni (sandbox) | settings | come vol. 1 cap. 12 |
| interruttori dell'IA | AI switches | |
| ROE: trattenute, libere | weapons hold, weapons free | come vol. 1 |
| livello: recluta, regolare, esperto | recruit, regular, expert | |
| vetrino; vetrini pronti; vetrino di Dio | slide; ready-made slides; God's-eye slide | |
| serie (sandbox) | series | |
| catena di scoperta | detection chain | |
| ritardo (di scoperta) | delay | |
| scambio (perse/inflitte) | exchange (loss exchange) | |
| contro-scoperta | counter-detection | |
| punti nave | navigation fixes | |
| spazzate (sonar per mine e ghiaccio) | sweeps | |
| interventi: forze, guasti, ambiente, comunicazioni, inganno | forces, failures, environment, communications, deception | |
| condotte: caccia, scorta, pedinamento, evasione, transito, attacco_terra | hunt, escort, trailing, evasion, transit, land attack | |
| scatto e deriva | sprint and drift | |
| STIMA DI GIOCO | GAME ESTIMATE(S) | F8 §3 |
| tetto (istruzioni, secondi) | cap; ceiling | |
