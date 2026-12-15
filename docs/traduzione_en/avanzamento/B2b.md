# Avanzamento B2b — volume 2, parti D, E, F

Sessione B2b, avviata il 14/12/2026. File: `docs/manuale_enhanced_en/2_riferimento/{D*,E*,F*,SCHEMA_AUTORI}.md`.
Convenzioni: nota condivisa `B2b-convenzioni-traduzione.md`. Termini: `docs/traduzione_en/termini_B2b.md`.
Controllo meccanico: `python3 docs/traduzione_en/avanzamento/B2b_controllo.py [SIGLA ...]`.

| Capitolo | Parole (it) | Stato (14/12/2026) |
|---|---|---|
| D1 Siluri | 5963 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| D2 Esche e contromisure | 2927 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| D3 Missili e difese | 8010 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| D4 Mine | 2865 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| D5 Carico e ricarica | 4113 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E1 Esplosioni | 1956 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E2 Danni e affondamento delle navi | 5297 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E3 Collisioni | 2808 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E4 Artiglieria | 5581 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E5 ASW aereo | 8261 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E6 L'IA | 20934 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E7 Meteo e mare | 4844 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E8 Giorno, notte e cielo | 1531 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E9 Grafica | 7263 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E10 Traffico civile | 2658 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| E11 Sotto il ghiaccio | 3173 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| F1 Registro e debriefing | 7979 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| F2 Carriera | 2968 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| F3 Riconoscimenti e albo d'onore | 2974 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| F4 Statistiche | 1238 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| F5 Replay e ripresa | 3223 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| F6 Missioni rapide | 3757 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| F7 Editor e pacchetti | 5556 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| F8 La sandbox | 4877 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |
| SCHEMA_AUTORI | 709 | tradotto, controllato, riletto (dal traduttore; a campione da B2b) |

## Esito

Tutti i 25 file sono tradotti per intero, con gli stessi titoli numerati, gli stessi segnaposto generati (contenuto
italiano intatto, lo rigenera A) e le stesse figure. `B2b_controllo.py` non segnala differenze reali: restano solo
falsi positivi (formule con le parole tradotte, «anni '80» → «1980s», plurali inglesi delle sigle, orari 0900).
Lavoro fatto con otto traduttori in parallelo e una passata di coerenza finale (titoli delle missioni dal campo `en`
della libreria e delle prove, «local party», «simulation rule», «survey of the 110 Classic games»).

## Da allineare (per A e per la principale)

- Voci d'interfaccia e messaggi citati nei capitoli allineati il 14/12/2026 al catalogo di A (3363 chiavi) e a
  `messaggi_bordo_en.tsv`: 52 correzioni in 17 capitoli (D1-D5, E2, E3, E5, E6, E9, E10, E11, F1, F2, F4, F5, F7, F8),
  segnate «(catalogo)» in `termini_B2b.md`. Fra queste le 13 di A che compaiono qui (E9, F1, F4, F5, F8) e Centrale →
  Conn (E9). I riassunti dei messaggi per numero restano descrittivi, avvicinati alle parole del gioco.
- Scritte delle stazioni allineate il 14/12/2026 dopo l'unione di A2 in `codice_app.tsv`: opzione K “ENEMIES: …”
  (E4, E5), menu Ctrl+O “NEEDS TWILIGHT OR NIGHT” / “OVERCAST” (E8), etichette ASW della carta (E5), «esca pronta»
  = messaggio 15 “Noisemaker ready to launch” (D2, D5), “IV REA.” invariato (E9). “(AT LAUNCH)”, “AT RISK” e
  “CONTACT REPORT” erano già giusti.
- Imprecisioni dell'italiano corrette nelle due lingue il 14/12/2026 (annotate in `docs/31_traduzione_inglese.md`):
  opzione K «NEMICI: …» (E4 §5, E5 §5); messaggio 15 «Esca acustica pronta al lancio.» per l'esca semovente
  (D2 §5, D5 §2.4).
- F5 §2.2 e §5: «R RIPRENDI» → «R  RIPRENDI DA QUI», come mostra il gioco (`app/debriefing.cpp:288`); corretto nelle
  due lingue il 14/12/2026 (annotato in `docs/31_traduzione_inglese.md`).
- Controllo con lo strumento di B1 adattato (`B2b_scritte_catalogo.py`): 5 segnalazioni, tutte falsi positivi
  (valore `urss`, prefissi di prove, «ATTENZIONE» della pipeline, «in servizio dal …» che collide con «IN SERVIZIO DAL»).
- Divergenze fra sessioni risolte dalla principale (14/12/2026) e applicate: «recognition book», «Captains' Roster»,
  «God's-eye slide», «God's-eye view» (vista dal vivo).

## Errori dell'originale italiano

Verificati sul codice e corretti in tutte e due le lingue il 14/12/2026 (dettagli in `docs/31_traduzione_inglese.md`,
«Correzioni di fatto all'italiano»): D3 messaggio 232; righe d'autore di E6 e F8 (le date del 18-19/11 erano giuste);
E10 traffico acceso di norma (la prova parla della `Missione` da sola); F1 85 tipi di evento. Resta solo da guardare
E5 §6 contro §2.6.2 (contatto della nave ogni 60 s in una prova, ogni 45 s nell'altra: probabilmente due prove diverse).
