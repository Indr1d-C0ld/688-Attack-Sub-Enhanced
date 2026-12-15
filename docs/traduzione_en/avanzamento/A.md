# Avanzamento della sessione A (infrastruttura della lingua e interfaccia)

## 14/12/2026

- Convenzioni: `docs/traduzione_en/convenzioni.md` (mandate alla principale), guida per il codice `guida_codice.md`,
  termini `termini_A.md`.
- Meccanismo: `engine/nucleo/{include/nucleo,src}/lingua.*` (tr, trc, trf, trcf, N_, bil, num, decimali, catalogo con
  ricaduta); `--lingua it|en`, `[avvio] lingua` in preferenze.toml, tasto L «LINGUA / LANGUAGE» nel menu di scelta
  (anche nel Classico). Prova: `prove_lingua` (doctest, anche il catalogo vero e i messaggi inglesi).
- Strumenti: `tools/lingua/catalogo.py` (--aggiorna, --controlla, API Python T/Tf/bil/num), `classico_en.py`
  (classico.tsv dai .CLS del 1989), `sintassi.sh` (compila un file solo), `conta_letterali.py` (stima).
- Messaggi di bordo inglesi: `data/motore/testi/messaggi_bordo_en.tsv` (1989 come in GAME.EXE, verificati byte per
  byte; 237 messaggi del motore tradotti in `tools/pipeline/messaggi_motore_en.tsv`); `carica_testi` li sovrappone in
  inglese con `forma_1989`; Captain / Comrade Captain. Importatore: `messaggi_bordo_en.ricetta.tsv`, produttore dei
  messaggi, attesi.toml (42 file), crediti (classico.tsv e messaggi_bordo_en.tsv fra i file dell'originale).
- Dati: `decorazione_en` dei comandanti storici (achievement.py).
- Pacchetto: README.txt inglese accanto al LEGGIMI, riga sulla lingua, 688.sh bilingue, manuale/en se c'e'.
- Regressione: casi.sh, rilievo_classico.sh, suite.sh, sandbox_scene.sh puntavano al progetto originale: ora usano la
  propria radice ed `engine/build_en`; `LINGUA=en` per lanciarli in inglese; `rilievo_missioni --lingua en`.
- In corso (agenti della sessione A, file di lavoro `data/motore/lingua/en/lavoro_g1..g6.tsv`): le stringhe del codice
  per gruppi (editor; carriera e statistiche; sandbox; stazioni; nucleo e missioni; grafica, replay e menu) e i
  generatori del manuale (`--lingua en`).
- Agenti finiti: g1 editor e scenari (546 chiavi), g2 carriera e statistiche (662), g3 sandbox e vetrino (252),
  g5 nucleo e missioni (325), dati del libretto e dei comandi (414). g4 stazioni (485 chiavi) **fermato dalle
  protezioni del modello** a metà di `interfaccia.cpp` (gli altri file delle stazioni sono fatti e compilano).
- Fatti da A: `scelta_missione.cpp` (menu di scelta, con l'importazione che non cerca piu' il testo del problema),
  `N_` sui nomi degli eventi del registro, enciclopedia.py coi file inglesi di C, licenze.py (CREDITS, OWNERS, README),
  DATI del catalogo (libretto, comandi_schermata, acustica, gradi VMF), traduzioni in `lavoro_a.tsv`.
- Restano: g6 (grafica, replay, menu, museo, main), generatori del manuale; poi catalogo --aggiorna, build, prove,
  schermate, casi e rilievo nelle due lingue.
- Catalogo unito (`catalogo.py --aggiorna`): codice_*.tsv, dati_*.tsv, varie.tsv; le traduzioni dei dati del manuale in
  tools/lingua/manuale_dati.tsv (fuori dal pacchetto). Nessuna traduzione persa (4744 prima e dopo).
- Build pulita di engine/build_en. Casi in italiano identici a riferimento.txt; in inglese stesse impronte. Rilievo del
  Classico 0/110 in italiano e in inglese. Suite: 1385/1386, l'errore era una tabella guastata dall'agente del nucleo
  (contatti_giocatore.cpp, nome_tipo_originale), corretta; prove_importatore aggiornata a 42 file (passa: l'importatore
  rifa' anche messaggi_bordo_en.tsv identico).
- Generatori del manuale: --lingua en; blocchi rigenerati in docs/manuale_enhanced_en (94 file, solo fra i segni) e in
  italiano (appendici: tasto L; vol. 3: enciclopedia aggiornata).
- D: generatori riallineati (D_allinea_generatori.py), refuso «arrivata» di S23 corretto nel generatore.
- interfaccia.cpp: affidato dalla principale alla sessione A2 (local_858347e4-937d-4231-9eea-fd9e006311cb); alla fine si
  unisce il suo lavoro_g4.tsv e si rifanno build, casi, rilievo e schermate.
- A2 unito (interfaccia.cpp); catalogo finale: 3644 chiavi, tutte tradotte (`catalogo.py --controlla`: 0/0).
- Correzioni dalle schermate di B1 e B2a/B2b: sonar (SPHERE, SOVIET, classi), carriera (globali, aiuti, sigle del
  rapporto, nomi delle classi civili, fascicolo), teatri nel menu e sul cartiglio NATO, bacheca (nomi degli achievement,
  linguette), comandante IA, esiti delle serie e dei confronti, NESSUNO → NONE, F4 SHIP CTL, CARICO → LOADOUT,
  IDENT., ANLZ; strumenti delle figure (anteprima_stazioni, libretto_tavole, anteprima_periscopio, la prova della
  scheda dal vivo) con M688_LINGUA=en; `id_mostrato` in nucleo/lingua per gli id dei dati.
- «Theatre» negli ordini delle rapide resta: le rapide della versione 1 devono uscire identiche byte per byte.
- Verifica finale (build definitiva): casi in italiano identici a riferimento.txt, impronte inglesi uguali, rilievo
  0/110 in italiano e in inglese, ctest 6/6 (suite completa, prima delle ultime correzioni di visualizzazione) e 183
  prove mirate dopo.
- Scene sandbox (24 prove x 3 semi, 600 s): 72 partite per lingua, tutte con uscita 0, impronte identiche fra italiano e inglese.
