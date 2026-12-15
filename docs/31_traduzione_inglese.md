# 31. Traduzione inglese e scelta della lingua

Avviata il 14/12/2026 dalla principale, su richiesta dell'utente: «ogni aspetto deve essere tradotto, anche il manuale
e ogni aspetto del gioco», con la scelta fra italiano e inglese per il giocatore.

Si lavora **solo nella copia** `/media/randolph/Data/Claude/melchior-688-en`. Il progetto `melchior-688` non si tocca:
alla fine la principale porta il lavoro nel progetto, dopo la verifica.

## Obiettivo

- Un'opzione «Lingua / Language» (menu e `~/.config/melchior688/preferenze.toml`, più `--lingua it|en`), con
  l'italiano come predefinito finché l'utente non decide altrimenti.
- In inglese è tradotto **tutto** ciò che il giocatore vede o legge: interfaccia, stazioni, messaggi di bordo, radio,
  sonarista, briefing e debriefing, carriera, decorazioni, albo, statistiche, museo ed enciclopedia, editor, sandbox,
  missioni rapide, missioni della libreria e originali, scene di prova della sandbox, aiuto in linea, tasti, carte
  (note d'epoca), crediti, il pacchetto (LEGGIMI, 688.sh) e i quattro volumi del manuale in PDF.
- **Classico in inglese:** il gioco del 1989 era in inglese. Il Classico in inglese usa i testi originali
  (docs/traduzione: interfaccia_en.json, memoria_en.json, i testi di GAME.EXE), non una ritraduzione dall'italiano.
  Il rilievo del Classico deve restare 0/110 in tutte e due le lingue.
- Fuori: la documentazione tecnica per lo sviluppo (`docs/` tranne il manuale) e i commenti del codice.

## Sessioni e proprietà dei file

| Sessione | Possiede (scrive solo qui) |
|---|---|
| **A. Infrastruttura e interfaccia** | `engine/`, le uscite in `data/motore/`, `tools/pipeline/` (tranne `manuale_pdf.py` e i testi dell'enciclopedia), `tools/rilascio/`, `tools/regressione/`, questo capitolo e `docs/traduzione_en/convenzioni.md` |
| **B1. Manuale, volumi 1 e 4, e PDF** | `docs/manuale_enhanced_en/1_uso/`, `docs/manuale_enhanced_en/4_tattiche/`, `docs/manuale_enhanced_en/README.md`, le figure con testo in `docs/manuale_enhanced_en/figure/`, la scelta della lingua in `tools/pipeline/manuale_pdf.py` e `tools/pdf/` |
| **B2a. Manuale, volume 2, parti A, B e C** | `docs/manuale_enhanced_en/2_riferimento/{00,A*,B*,C*}*.md` |
| **B2b. Manuale, volume 2, parti D, E e F** | `docs/manuale_enhanced_en/2_riferimento/{D*,E*,F*,SCHEMA_AUTORI}*.md` |
| **B3. Manuale, volume 3** | `docs/manuale_enhanced_en/3_storia/` e `docs/traduzione_en/episodi_23_en.md` (gli episodi di `docs/ricerca/23_episodi_guerra_fredda.md` §2, stesso formato, voci in inglese: li legge `manuale.py episodi()` in inglese, collegamento di A) |
| **C. Enciclopedia e museo** | `tools/pipeline/enciclopedia_testi_en/` (stessi file e chiavi di `enciclopedia_testi/`) e `tools/pipeline/enciclopedia_reali_en.yaml` |
| **D. Missioni** (dopo la convenzione di A) | i testi delle missioni secondo la convenzione di A |

Chi ha bisogno di cambiare un file che non possiede lo chiede al proprietario, o alla principale, con la nota condivisa.

## Regole comuni

- Le tabelle e le parti del manuale **generate** dai dati (`tools/pipeline/manuale.py --controlla`) non si traducono a
  mano: A dà ai generatori la lingua, B le lascia ai generatori.
- Terminologia: per i termini del 1989 vale `docs/traduzione/glossario.md` (l'inglese originale). Per i termini nuovi
  ogni sessione tiene `docs/traduzione_en/termini_<sessione>.md` (italiano → inglese, una riga per termine); alla fine
  la principale li unisce in un glossario unico e fa una passata di coerenza. Inglese americano (US Navy), terminologia
  navale vera (NATO e US Navy dell'epoca), unità come nell'italiano.
- Spazi a 640×480: nelle stringhe dell'interfaccia il testo inglese non deve superare lo spazio dell'italiano; dove
  serve si usa una forma breve.
- Ogni sessione riferisce in 4 punti alla principale e tiene il proprio avanzamento nella nota condivisa.

## Termini decisi dalla principale

- 14/12: libretto di riconoscimento → «recognition book»; albo dei comandanti → «Captains' Roster»; vetrino di Dio →
  «God's-eye slide»; vista dal vivo della sandbox → «God's-eye view».

## Correzioni di fatto all'italiano trovate traducendo (da riportare nel progetto)

- 14/12, B3: volume 3 §6.6 (`3_storia/06_dottrine.md`): Warner firmò l'INCSEA come segretario alla Marina, non da
  ammiraglio. Corretto nella copia.
- 14/12, B2b: volume 2 D3 §2.2: il rifiuto del missile non pronto è il messaggio 232 del 1989, «Non possiamo ancora
  lanciarne un altro» (`MSG_NON_ANCORA`, `armi_giocatore.cpp`; GAME.EXE «can't launch another yet, captain»), non
  «Non ancora». Corretto nell'italiano e nell'inglese.
- 14/12, B2b: volume 2 E6 e F8: le date dal 19/11/2026 (E6 §2.4, perdita dei raggi per il sonarista dell'IA,
  `missione_sonarista.cpp`) e dal 18/11/2026 (F8 §2.5, spazzate dei sonar per mine e ghiaccio, `traccia_missione.cpp`)
  sono giuste: le funzioni esistono e sono di quei giorni. Era vecchia la riga d'autore: aggiunto l'aggiornamento del
  19/11 e del 18/11, in tutte e due le lingue.
- 14/12, B2b: volume 2 E10: nessuna contraddizione nel gioco. Il traffico è acceso di norma in ogni partita
  (`main.cpp`, `regolazioni_sandbox.hpp`: `traffico = true`); la prova «spento di norma» parla della `Missione` da
  sola, che lo tiene spento finché il gioco non chiama `usa_traffico`. Chiarito nel §6, in tutte e due le lingue.
- 14/12, B2b: volume 2 F1 §2.1: i tipi di evento sono 85, da `inizio` a `posti_di_combattimento` (`TipoEvento` in
  `missioni/registro_missione.hpp`, come la tabella generata), non 72 fino a `comandante_ia`. Corretto in tutte e due
  le lingue.
- 14/12, B2a: volume 2 B1 §2: le missioni integrano al passo fisso di 1/9 s (`main.cpp`, `passo_sim`; capitolo A1), in
  sottopassi di al più `PASSO_S` = 1/9 s (`Missione::avanza`), non a 1/30 s (che vale solo per la scena di prova).
  Corretto in tutte e due le lingue.
- 14/12, B2a: volume 2 C2 §3: sotto l'angolo critico la roccia perde 0,3 dB fino a 250 Hz (1,0 a 1 kHz), non 0,2
  (`acustica.cpp`, `perdita_fondo_db`, riga `basso = … 0.3`; il commento poco sopra dice ancora 0,2: difetto del commento,
  lasciato alla principale). Corretto in tutte e due le lingue.
- 14/12, B2a: volume 2 C2 §2.3, §2.5 e §3: Fær Øer in febbraio strato 225 m, asse 600 m, prima CZ 54,9 km; Otranto in
  agosto asse 75 m, CZ 41,4 km (`ProfiloSuono::analizza`, come la tabella generata). Rifatte col motore di oggi le due
  tabelle di perdite del §2.5 (`tools/manuale/esempi_acustica.cpp` contro `libnucleo.a`): a 50 km il livello A non è
  ancora in CZ e sotto lo strato il motore chiama «diretto» il percorso in ombra (non c'è un percorso «ombra»).
  Corretto in tutte e due le lingue. Restano da rifare le figure `c2_perdite_otranto.svg` (scrive «prima CZ, 39,5 km»)
  e `c2_perdite_faroe.svg` (`tools/manuale/figure_acustica.*`).
- 14/12, B2a: volume 2 C5 §3: le soglie del nome di ANALIZZA vengono dalla regola P1 del 07/11/2026, il passo dalle due
  voci dalle misure del 19/11/2026 del §7 (`sonar_enhanced.cpp`, `passo_da_voci`). Corretto in tutte e due le lingue.
- 14/12, B2a: volume 2 C6 §8: il testo cita anche B1, B3 ed E10; l'elenco dei capitoli è ora B1, B2, B3, C1, C3, C5,
  C13, E3 ed E10. Corretto in tutte e due le lingue.
- 14/12, B2a: volume 2 C7 §7: l'IA tiene le mine viste dal BQS-15 (o da MG-70 e MG-24), ognuno le sue, e il pilota le
  aggira (`missione_bqs15.cpp`, `mine_scoperte_ia_[u.id]`, `evita_mine`); tolta la frase «le scoperte le tiene solo il
  giocatore». C7 §2.10: la spazzata vera è ogni 8 s (`SPAZZATA_S`); il catalogo delle emissioni dice 2 s
  (`[emissioni.bqs15] pri_s = 2.0`, da `tools/pipeline/acustica.py`): difetto dei dati, lasciato alla principale; il
  testo ora lo dice. Corretto in tutte e due le lingue.
- 14/12, B2a: volume 2 C10 §2.10 e §3: la Krivak II ha la navigazione a 23,8 m e l'Head Net-C a 26,0 m
  (`emettitori.toml [antenne.krivak2]`, usati da `Missione::altezza_radar`); ricalcolati ESM 30,2 / 33,9 km e
  orizzonte 26,0 km. Nel §3 le altezze non sono più tutte STIMA: misurate sui modelli del kit, STIMA solo la mediana.
  Corretto in tutte e due le lingue.
- 14/12, B2a: volume 2 C11 §2.9: l'errore del fix dei sottomarini dell'IA è nella tabella dello stesso §2.9, non nel
  §2.8: ora «la tabella sopra». Corretto in tutte e due le lingue.
- 14/12, B1: volume 1, indice (`1_uso/00_indice.md`): il capitolo 9 elencava cinque sezioni ma ne ha sei; aggiunta
  «9.5 Sotto il ghiaccio» e «Il meteo via radio» diventa la 9.6. Corretto in tutte e due le lingue.
- 14/12, B1 (trovato da B2b nel codice): volume 1 §6.4 (i missili), il lancio rifiutato dal piano di tiro non dà «Non ancora» ma il
  messaggio 232, «Non possiamo ancora lanciarne un altro, Comandante» / “Can't launch another yet, Captain”. Corretto
  in tutte e due le lingue.

- 14/12, C (enciclopedia, `tools/pipeline/enciclopedia_testi/`; corretto anche il vecchio `en` accanto e il file
  inglese di C; aggiunte le fonti nella voce):
  - `sonar.aqs13b` (uso): «uno o tre minuti di silenzio» → «da uno a tre minuti». Fonte: dossier 17 §2.2 e §8.3
    («ascolto passivo 1-3 min»).
  - `radar.spy1a`: «quindici in servizio alla fine del 1989» era giusto, ma lo SPY-1A l'avevano solo i primi dodici
    (CG-47–CG-58); dal CG-59 Princeton (in servizio l'11/2/1989) c'è lo SPY-1B. A fine 1989 erano in servizio
    CG-47–CG-60 e CG-62 (4/11/1989); il CG-61 entra nel 1990. Fonti: Wikipedia EN «Ticonderoga-class cruiser»; FAS
    «AN/SPY-1»; DANFS Monterey (CG-61). Confidenza alta.
  - `siluro.tp42` (uso): «La testata è piccola, 45 kg, quasi quanto quella del Mk 46» → peso non pubblicato, 45 kg
    nel gioco (STIMA), come il Mk 46 (44 kg). Fonti: dossier 35 §5 (dati del Tp 42 non pubblicati); dossier 01 §6.2
    (Mk 46: 44 kg PBXN-103). Nessuna fonte aperta dà la testata del Tp 42.
  - `sottomarino.delta3`: la boa «Paravan» non è per l'ELF. È una boa rimorchiata per le comunicazioni, con ogni
    probabilità in VLF; per l'ELF il 667BDR ha un'antenna rimorchiata a parte («Lastochka»). Fonti: dossier 08
    (Paravan: «riceve VLF»), ru.wikipedia «Podvodnye lodki proekta 667BDR». Confidenza media: nessuna fonte nomina la
    banda in modo esplicito.
  - `missile.vyuga`: «Entrò in servizio nel 1969 o nel 1973 … il primo battello armato fu un Pr.705» → adottato il
    4/8/1969 (il 1973 è una stima occidentale), provato sul sottomarino diesel S-65 (Pr.613RV); primi vettori il
    Pr.705 K-64 (lancio di prova nel dicembre 1971) e i Victor I (671V, K-314 in servizio nel 1972). Fonti:
    ru.wikipedia «Vyuga (raketny kompleks)»; ot-a-do-ya.org RPK-2; russianships.info progetto 671. Confidenza alta
    sulla data, media sui primi vettori.
  - `teatro.faroe`: «Il varco fra le Isole Faroe e il Mar di Norvegia» → «le acque delle Isole Faroe, fra l'Islanda e
    le Shetland, nel varco GIUK … che separa il Mar di Norvegia dall'Atlantico»; «piattaforma delle Faroe, sotto i 200
    metri» (ambiguo) → «in genere a meno di 200 metri». Fonte: dossier 03 §A1.
  - `base.hachinohe`, `base.misawa`: non sullo stretto di Sōya ma presso lo stretto di Tsugaru. Hachinohe era la base
    dei pattugliatori della marina giapponese (P-3C dal 1985-86, prima P-2J); a Misawa si alternavano gli squadroni di
    P-3 della US Navy. Sorvegliavano gli stretti di Tsugaru e di Sōya. Fonti: Wikipedia EN «JMSDF Hachinohe Air Base»,
    «VP-9». Confidenza alta.
  - `radar.initsiativa2km`: il Sovremennyj non va fra le navi col Ka-27PL. Imbarca un Ka-27 (in origine anche il
    Ka-25Ts), ma la versione non è certa. Fonti: Wikipedia EN «Sovremenny-class destroyer»; ru.wikipedia, progetto
    956. Confidenza media.
  - `nave.petroliera`: «per la compagnia petrolifera kuwaitiana» → «per la Kuwait Oil Tanker Company». Fonte:
    `extracted/navi/petroliera/RAPPORTO.md`.
  - `siluro.umgt1` (uso): «Va subito in moto: lancia un'esca…» (ambiguo: sembrava il siluro) → «Bisogna muoversi
    subito: lanciare un'esca, allontanarsi … e cambiare quota. Il siluro scende fino a 550 metri».
  - `mina.pmr2`: «quando sente un sottomarino fra 50 e 200 metri» → «che naviga fra 50 e 200 metri di quota»: è la
    quota dei bersagli, non la distanza. Fonte: forum.allmines.net (PMR-2), dossier 14 §2.12.
  - Volume 3: questi testi vi compaiono solo nelle parti generate dall'enciclopedia (capitoli 09, 11, 12, 14, 15 e
    17, `<!-- generato: unita_* -->`), quindi si aggiornano rigenerando; a mano non c'è niente da toccare.
- 14/12, B1 (fa fede il gioco): volume 1 §1.5, la scheda del briefing mostra il codice della partita solo se resta
  posto (`briefing.cpp`, il campo «si tace»): col riquadro del meteo nelle missioni originali non c'è più; il codice
  resta in fondo al foglio dell'esito del debriefing (`debriefing.cpp`). Testo corretto in tutte e due le lingue.
- 14/12, B1: volume 1 §9.2, didascalia di mare_2_5_7: a forza 2 l'altezza significativa è 0,5 m (come lo strumento
  anteprima_periscopio e la scala WMO, 0,1-0,5 m), non 0,8 m d'onda. Corretto in tutte e due le lingue.

## Difetti nel codice o nei dati trovati traducendo (li decide la principale, non si toccano nelle sessioni)

- B2a, 14/12: `[emissioni.bqs15] pri_s = 2.0` (tools/pipeline/acustica.py) contro la spazzata vera di 8 s
  (SPAZZATA_S). **Risolto il 15/12 (principale):** `DatiEmissione::pri_s` si carica ma il gioco non lo usa (la
  cadenza degli intercetti si misura dagli impulsi ricevuti); portato a 8 s, acustica.toml rigenerato (cambia solo
  quella riga), partite invariate.
- B2a, 14/12: commento di `perdita_fondo_db` in engine/nucleo (acustica.cpp) che dice 0,2 dB per la roccia; il
  valore vero è 0,3 dB. **Risolto il 15/12:** commento corretto.
- 14/12, B2a: volume 2 C1 §2.7, esempi riallineati col motore di oggi (`tools/manuale/esempi_acustica.cpp` contro
  `libnucleo.a`): a 3 km TB-16 TL 64,5, SE +12,7 e sfera TL 64,7, SE +7,7; a 10 km TB-16 TL 74,6, SE +2,6 e sfera
  TL 75,3, SE −2,8; a 20 km TL 80,2, SE −2,9; BQQ-5 attivo SE +4,3 (anche nel rimando di C7 §2.6). Portate: Los
  Angeles 6,4 km (1,8), Akula 4,3 (1,8), Kilo 4,2 (2,6), Victor III 13,6 (8,0), Akula a 15 kn 26,1 (15,3), Charlie II
  68 (32), Alfa 161 (125); le stesse in C4 §6. C3 (rumore ambiente e rumore proprio) e l'assorbimento di C2 tornavano
  già. Corretto in tutte e due le lingue.
- 14/12, B2a: figure di C2 rigenerate col motore di oggi (`tools/manuale/figure_acustica.cpp` contro `libnucleo.a`,
  nuovo `figure_acustica.dat`): `c2_perdite_faroe.svg`, `c2_perdite_otranto.svg` e anche `c2_profilo_faroe.svg`
  (strato 225 m, asse 600 m, profondità critica 2283 m, vertice 1482,8 m/s; era 250, 650, 2333, 1483,7). In
  `figure_acustica.py` aggiornate le costanti scritte a mano (CZ 54,9 e 41,4 km, strato, asse e asse del canale nelle
  didascalie). Le figure di C3 e C8 escono identiche. Inglesi fatte con `figure_en.py` di B1 e dieci voci nuove, da
  aggiungere a `tools/pdf/figure_en.json` (nota condivisa `B2a-per-B1-figure-c2.md`).
- 14/12, C: restano sbagliati, in file che C non possiede:
  - `tools/pipeline/basi.yaml`, riga «Ruolo» di `hachinohe` e `misawa`: dice ancora «stretto di Sōya». Va «stretti di
    Tsugaru e Sōya» e, per Misawa, «P-3 della US Navy». Esce anche nella tabella di `3_storia/17_basi.md`.
  - Dossier: `docs/ricerca/31_firme_lotto1.md` riga 67 (Paravan «per l'ELF»); `32_firme_lotto2.md` riga 43 («15 … da
    CG-47 a CG-62»: erano CG-47–CG-60 e CG-62); `03_teatri_fondali_storia.md` riga 252 (P-3 da Hachinohe e Misawa
    sullo stretto di Sōya); `14_carico_armi.md` §2.11 (Vyuga «dal 1969 o dal 1973»).
- 14/12, B2b: `2_riferimento/F5_replay_e_ripresa.md` §2.2 (tabella, riga «debriefing») e §5: il pulsante del debriefing è
  «R  RIPRENDI DA QUI», non «R RIPRENDI» (`engine/app/debriefing.cpp:288`; «R RIPRENDI» c'è solo nelle bozze,
  `strumenti/bozze_strumenti.cpp:378`). Corretto nell'italiano e nell'inglese (“R  RESUME FROM HERE”, dal catalogo).
- 14/12, B2b: `2_riferimento/E4_artiglieria.md` §5 ed `E5_asw_aereo.md` §5: l'opzione K della scelta della missione
  non si chiama «NEMICI (ASW, CANNONI)»: il gioco scrive «NEMICI: » più il livello (`engine/app/scelta_missione.cpp:515`).
  Ora «NEMICI: …»; in inglese “ENEMIES: …”.
- 14/12, B2b: `2_riferimento/D2_esche_e_contromisure.md` §5 e `D5_carico_e_ricarica.md` §2.4: l'esca semovente armata
  non dà «esca pronta» ma il messaggio 15, «Esca acustica pronta al lancio.» (`MSG_ARMATO + esca`,
  `engine/nucleo/src/armi_giocatore.cpp:313`). Corretto nelle due lingue (“Noisemaker ready to launch”).

## Stato dell'infrastruttura (sessione A, 14/12/2026)

- **Meccanismo:** `engine/nucleo/include/nucleo/lingua.hpp` (`tr`, `trc`, `trf`, `N_`, `bil`, `num`, `decimali`),
  `--lingua it|en`, `[avvio] lingua` in preferenze.toml, tasto L «LINGUA/LANGUAGE» nel menu di scelta (anche nel
  Classico), museo con la stessa lingua. Convenzioni in `docs/traduzione_en/convenzioni.md`, guida per il codice in
  `guida_codice.md`, termini in `termini_A.md`.
- **Catalogo:** `data/motore/lingua/en/` (codice_*.tsv, dati_*.tsv, varie.tsv, classico.tsv), 3564 chiavi tutte
  tradotte; i testi dei generatori del manuale in `tools/lingua/manuale_en.tsv` e `manuale_dati.tsv`.
  `tools/lingua/catalogo.py --aggiorna | --controlla`; prova `prove_lingua` (anche nella suite, ctest).
- **Classico in inglese:** interfaccia dai .CLS del 1989 (`classico.tsv`, contesto `classico`), messaggi di bordo dal
  testo di GAME.EXE (`testi/messaggi_bordo_en.tsv`, messo in forma da `forma_1989`), briefing ed esiti dal campo `en`
  delle SCENE. Nel pacchetto base messaggi_bordo_en.tsv lo rifa' l'importatore (42 file); classico.tsv no, e il
  Classico usa per le etichette il catalogo del progetto.
- **Dati e generatori:** enciclopedia.py coi file inglesi di C; achievement.py (decorazione_en); licenze.py (CREDITS,
  OWNERS, README); manuale*.py `--lingua en` (blocchi rigenerati in docs/manuale_enhanced_en); pacchetto con README.txt
  e 688.sh bilingue.
- **Verifiche:** casi in italiano identici a riferimento.txt; in inglese le stesse impronte (cambiano solo le
  istantanee); rilievo del Classico 0/110 in italiano e in inglese (`LINGUA=en tools/regressione/rilievo_classico.sh`).
  Gli script di regressione ora usano la radice della copia ed `engine/build_en` (prima puntavano al progetto originale).
- **Lavorando nel progetto:** dopo un cambio dei testi italiani del codice, `catalogo.py --aggiorna` e la traduzione
  delle chiavi nuove; dopo un cambio dei messaggi del motore, `messaggi_motore_en.tsv`, `esporta_motore.py`
  (esporta_testi_en) e `tools/importatore/prepara_ricette.py`.
