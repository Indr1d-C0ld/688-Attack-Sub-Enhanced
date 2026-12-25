# 30 — Importatore dei file del gioco originale (proposta, fase 1)

Stato: proposta del 18/11/2026; decisioni D1-D5 approvate dall'utente lo stesso giorno; **realizzato il 19/11/2026**
(§9). La proposta sotto resta com'era: dove la realizzazione ha cambiato strada, lo dice il §9.

Scopo: un pacchetto distribuibile senza file di Electronic Arts (`BASE=si`). Il giocatore lo completa dalla sua
copia del 1989: l'importatore legge i file originali e ricava nella casa dell'utente gli stessi 64 file che oggi
stanno in `data/`, byte per byte. Il gioco li trova lì.

## 1. Inventario dei 64 file

Elenco da `data/motore/crediti.toml` (categoria `originale`, lo stesso di `LICENZE/PROPRIETARI.txt`). Per ogni
gruppo: da quale file originale viene, con quale strumento oggi, e se è stato verificato che si rifà uguale.

| # | File in `data/` | Origine nel gioco del 1989 | Strumento di oggi | Lavoro di conversione | Verifica fatta oggi |
|---|---|---|---|---|---|
| 1 | `motore/immagini/TITLE.img`, `TITLE.pal` | `TITLE.PAK` (64000 byte grezzi), `TITLE.PAL` | `tools/re/assets.py` → PNG → `esporta_motore.py` | intestazione `IMG1` + copia | identici ai file originali |
| 2 | `motore/immagini/MAIN.img`, `MAIN.pal` | `DISK2.MLB` → `MAIN.LZW` (LZW + RLE «ENC», righe dal basso); palette = `DAY.PAL` di `DISK1.MLB` | `mlb.py`, `lzw.py`, `assets.py`, `esporta_motore.py` | MLB + LZW + ENC | identici (ricalcolati dal MLB) |
| 2 | `motore/palette/giorno.pal`, `notte.pal` | `DAY.PAL`, `NIGHT.PAL` di `DISK1.MLB` | `esporta_motore.py` (`esporta_palette`) | copia + 7 colori degli effetti nei posti liberi (tabella del progetto) | `giorno.pal` differisce da `DAY.PAL` in 7 colori, come atteso |
| 1 | `motore/font/originale.fnt` | font proporzionale di `GAME.EXE` (DS:9D5C), EXE compresso con EXEPACK | `unexepack.py`, `cls_layout.py`, `esporta_motore.py` (`esporta_font`) | EXEPACK + glifi + accenti e simboli aggiunti dal progetto | da verificare in fase 2 (deterministico) |
| 1 | `motore/testi/messaggi_bordo.tsv` | testi di bordo di `GAME.EXE` (DS:0208), **tradotti in italiano dal progetto** (`docs/traduzione/messaggi_bordo.json`, `messaggi_exe.json`) + messaggi propri del motore (codici 200+) | `esporta_motore.py` (`esporta_testi`) | composizione: traduzione + testi propri | — |
| 6 | `motore/suoni_classici/*.t` | `EXP1.T`, `PROP2.T`, `PROPV2.T`, `SONAR1.T`, `TORPRAMP.T`, `WHALE2.T` di `DISK2.MLB` | `tools/pipeline/suoni_classici.py` | copia senza modifiche | identici (ricalcolati dal MLB) |
| 3 | `motore/musica/titolo_{adlib,covox,tandy}.wav` | sequencer di `CALLS.EXE` (EXEPACK) | `tools/re/adlib_musica.py` (+ `vgmrender` di ymfm), `covox_musica.py`, `tandy_musica.py` (+ scipy) | emulazione del sequencer e del chip, render a 44,1 kHz | — |
| 22 | `missioni/SCENE*.lua` | `SCENE*.TOK` (bytecode) e `SCENE*.LZA` (testi, configurazione) di `DISK1.MLB`; tabelle di `GAME.EXE`; **traduzioni italiane** dei briefing (`docs/traduzione/scene/*.json`); dati propri del progetto (georeferenza dei teatri, fondali, classi) | `tools/re/missioni_lua.py` con `tok_ops`, `tok_disasm`, `tok_schede` (esecutore simbolico, probabilità esatte), `prestazioni`, pyproj, numpy, scipy | **la parte grossa** | **rigenerate il 18/11 in `engine/build_importatore/rigenera`: 22 su 22 identiche byte per byte a `data/missioni`** |
| 2 | `motore/missioni_rapide/kit_usa.lua`, `kit_urss.lua` | ricavati da `SCENE1A.lua` e `SCENE3B.lua` convertiti | `tools/rapide/estrai_kit.py` (88 righe, espressioni regolari) | trasformazione di testo | — |
| 22 | `missioni/obiettivi/SCENE*.lua` | **scritti a mano dal progetto**: riassumono briefing e condizioni di vittoria, citano le etichette degli script | nessuno | non si possono ricavare dai file originali | — |
| 1 | `motore/sandbox_originali.toml` | piano del comandante IA, scritto nel generatore; il campo `fonte` cita frasi dei briefing in inglese | `tools/pipeline/sandbox_originali.py` | non si ricava dai file originali | — |

Totale: 8 + 6 + 3 + 22 + 2 + 22 + 1 = 64.

File originali che servono all'importatore: `GAME.EXE`, `CALLS.EXE`, `TITLE.PAK`, `TITLE.PAL`, `DISK1.MLB`,
`DISK2.MLB`. Non servono: `688.PAK/PAL`, `ALFA.PAK/PAL`, `TITLE.EXE`, `MAIN.EGA`, `688.BAT`, `MODEM.688`,
`PROFILE.688` (quest'ultimo cambia con la configurazione del giocatore).

### Tre famiglie

1. **Ricavabili dai soli file originali** (41): palette, schermate, font, campioni `.T`, musiche, scenari (al netto
   delle traduzioni), kit. L'importatore li rifà.
2. **Traduzioni italiane di testi EA** (dentro `messaggi_bordo.tsv` e i 22 `SCENE*.lua`): non stanno nei file
   originali. Il pacchetto dovrebbe portarle come «patch di traduzione»: solo l'italiano, ognuna legata
   all'impronta del testo inglese (`id` = primi 10 caratteri dello SHA-1, già usato da `lza_testi.py`).
   L'importatore legge l'inglese dalla copia del giocatore, controlla l'impronta e accoppia la traduzione.
   **Decisione dell'utente (D1)**.
3. **Dati scritti dal progetto che parlano delle missioni** (23: obiettivi e piano della sandbox): l'importatore
   non li può ricavare. Proposta: riclassificarli come dati del progetto e metterli nel pacchetto base, togliendo
   le citazioni lunghe dei briefing dal campo `fonte` (al loro posto il riferimento al paragrafo). Senza gli
   scenari importati non servono a niente, ma non fanno danno. **Decisione dell'utente (D2)**.

Restano fuori dall'importatore, perché non sono fra i 64: i WAV MT-32 (servono le ROM Roland, questione
separata, già esclusi da `BASE=si`) e i punti della nota `pacchetto-base-futuro-08-11.md` (codice che cita
`GAME.EXE`, figure del manuale col font originale, due campioni da verificare).

## 2. Versioni del gioco originale

In `original-game/` c'è **una sola versione**, la DOS inglese, in due forme uguali (cartella e
`688_attack_sub.zip`, 16 file). Le date dicono che è una copia ridistribuita: `PROFILE.688` è del 28/02/2008.

| File | Data | Byte | SHA-256 |
|---|---|---|---|
| `GAME.EXE` | 12/06/1989 | 104572 | `7159f9dbc9b89ce19e122bdeb116f7d4ed6c5aad10fe2756d7ce33862375370e` |
| `CALLS.EXE` | 04/03/1989 | 64861 | `2ffc067a18c1ba7a98641620f9294c6ebe41d94e28b6a4613343083c496ae1c7` |
| `TITLE.PAK` | 04/03/1989 | 64000 | `886d91ed407b5ebd5332adb13f367e6f1ec6ec88df930d933b4a90ac78a9b283` |
| `TITLE.PAL` | 04/03/1989 | 768 | `61fa299215d4d560dd25ce531896709badbebb219235fe3a0cc46f4ba022e01d` |
| `DISK1.MLB` | 04/03/1989 | 157239 | `4a8a327b191d708659a994b60b3a0f7e03392b8f73a68e90f8d88e816c15dc21` |
| `DISK2.MLB` | 04/03/1989 | 342097 | `8fc6ef2882772ed1182709e2cb795baa0c3f4fb8c2cbc5aac3f0e348f668e404` |

Supportata con certezza: questa (chiamiamola **DOS 1989, GAME.EXE del 12/06/1989**). Altre edizioni possibili,
che non abbiamo e quindi non possiamo provare: un `GAME.EXE` precedente o successivo, i dischi da 5¼" con un'altra
divisione dei file, la versione Amiga del 1990 (formati diversi: **non supportata**).

Regola proposta: l'importatore riconosce la versione dalle impronte dei 6 file. Se una non torna, prova lo
stesso (i formati sono gli stessi) e confronta ogni file prodotto con l'impronta attesa (§5): le uscite che non
tornano non si installano e il rapporto dice quali, con le impronte d'ingresso, così un giocatore può mandarcele e
la versione si aggiunge.

Accettare anche: i nomi in minuscolo (copie su Linux), la cartella con dentro una sottocartella (lo zip si apre in
`688 attack sub/`), e lo **zip** stesso se l'utente lo vuole (D3: costa una libreria piccola, miniz, licenza MIT).

## 3. Dove va l'importatore

**Proposta: in C++, dentro il motore, come libreria `engine/importatore/` senza SDL**, usata da due ingressi dello
stesso binario `melchior688`:
- la schermata d'importazione nel gioco (primo avvio e menu);
- la riga di comando `melchior688 --importa CARTELLA [--forza]`, senza finestra, per le prove e per chi preferisce
  il terminale.

Niente Python e niente secondo eseguibile da allegare. Scartate:
- **Python congelato** (PyInstaller): numpy, scipy e pyproj pesano più del gioco, e la richiesta è senza Python;
- **convertitore in Lua** dentro il motore: possibile, ma le prove (doctest), le prestazioni e i tipi del C++ sono
  già lì, e servirebbero comunque razionali esatti e la proiezione;
- **dati cifrati con una chiave tratta dai file originali**: il pacchetto conterrebbe comunque le opere EA, solo
  cifrate. Non la propongo.

Pezzi da portare (Python di oggi → C++):

| Pezzo | Python | Note per il C++ |
|---|---|---|
| Archivi MLB, LZW, ENC, EXEPACK | `mlb.py` 28, `lzw.py` 59, `assets.py` (parte), `unexepack.py` 57 | semplici |
| Font e tabelle di `GAME.EXE` | `cls_layout.py` (parte), `esporta_font`; `re/tok/messaggi.txt`, `tipi_unita.txt` | le aggiunte del progetto (accenti, °, ×, §, ;) restano codice del progetto |
| Palette, schermate, `.T` | `esporta_palette`, `esporta_schermate`, `suoni_classici.py` | semplici |
| Messaggi di bordo | `esporta_testi` | traduzioni e testi propri nel pacchetto (§1, D1) |
| Scenari | `tok_ops` 155, `tok_disasm` 180, `tok_schede` 357, `prestazioni` 178, `missioni_lua` 471, `lza_testi` 74 | razionali esatti al posto di `Fraction`; proiezione azimutale equidistante WGS84 con `geodesic.c` di Karney (MIT, la stessa che usa PROJ: serve la stessa cifra alla quarta decimale); fondali dai `.fdl` già nel pacchetto (da verificare che coincidano con `heightmap_u16.png`), il filtro di minimo 5×5 e la ricerca dell'acqua più vicina; i parametri di posa (`associazione_surf.json`, `re/surf/ricollocazione.json`) in un file del progetto nel pacchetto |
| Kit delle rapide | `estrai_kit.py` 88 | testo |
| Musiche | `adlib_musica.py` 205 + `vgmrender`, `covox_musica.py` 85, `tandy_musica.py` 226 | ymfm è già nel motore (`terzi/ymfm`); il Tandy usa `resample_poly` di scipy: si rifà il filtro, ma il WAV potrebbe non uscire identico al bit (D4) |

## 4. Interfaccia per il giocatore

Dove finiscono i file: `$XDG_DATA_HOME/melchior688/originale/` (di solito `~/.local/share/melchior688/originale/`),
con la stessa struttura del pacchetto (`motore/…`, `missioni/…`) e un `importazione.toml` (data, cartella
d'origine, impronte d'ingresso, versione riconosciuta, esito file per file). Mai nel pacchetto, mai nella cartella
del gioco originale (che si apre in sola lettura).

Come il gioco li trova: un risolutore unico `percorso_dato("palette/giorno.pal")` cerca nell'ordine
`--dati` esplicito, la cartella del pacchetto (o della build di sviluppo), poi la cartella importata. Il pacchetto
privato e la build di sviluppo, che hanno già i file, non cambiano comportamento. I punti da toccare nel gioco sono
pochi: `risorse.hpp` (palette e font), `partita.cpp` (messaggi), `musica_titoli.cpp` e `main.cpp` (musica, `.T`,
sandbox, rapide), `scelta_missione.cpp` e il caricamento delle missioni (le `SCENE*` si cercano in tutte e due le
cartelle). Gli strumenti di sviluppo in `engine/strumenti` restano come sono.

Primo avvio del pacchetto base (file mancanti):
1. una schermata d'importazione disegnata **col font e la palette del progetto** (`fosforo688`, colori fissi),
   perché quelli dell'originale non ci sono ancora;
2. il gioco cerca da solo una copia (fino a 3 livelli sotto la casa, `~/Games`, `~/dosbox`, `~/.dosbox`,
   `~/Scaricati`/`~/Downloads`, i supporti in `/media` e `/run/media`): riconosce la cartella da `GAME.EXE` +
   `DISK1.MLB` + `DISK2.MLB` e la propone;
3. altrimenti «Scegli la cartella»: la finestra di sistema di SDL3 (`SDL_ShowOpenFolderDialog`, portale o zenity);
   se non c'è, un campo di testo per il percorso;
4. l'importazione mostra l'avanzamento (pochi secondi; la musica è la parte lenta) e alla fine il rapporto: file
   fatti, file saltati e perché;
5. poi il menu, come oggi.

Dopo: nel menu Opzioni una voce «File del gioco originale» con lo stato (importati il…, da…) e «Importa di nuovo».

## 5. Controllo dei risultati e file mancanti

Il pacchetto porta `data/motore/importazione/attesi.toml`: lo SHA-256 di ognuno dei 64 file come sono oggi in
`data/` (un'impronta non contiene l'opera). L'importatore scrive in una cartella temporanea accanto, confronta
ogni file con l'impronta, e installa solo quelli che tornano (rinomina atomica). Così il Classico resta identico
all'originale per costruzione: stessi byte, stesso rilievo.

Se manca qualcosa:

| Manca | Effetto | Proposta |
|---|---|---|
| palette, font, messaggi di bordo | niente gioco | resta la schermata d'importazione |
| schermate `TITLE`/`MAIN` | si perde la schermata dei titoli dell'originale | si salta, il gioco parte |
| musiche | niente musica dei titoli del 1989 | si salta (oggi c'è già il caso «nessuna musica») |
| `.T` | il Classico senza i suoi campioni | si salta, avviso nel menu Classico |
| uno scenario | quella missione non compare | si salta solo quella |
| kit delle rapide | niente missioni rapide (e quindi niente editor e sandbox che le usano) | voci del menu spente con una riga che dice perché |
| impronta sbagliata | — | il file non si installa; il rapporto lo nomina |

Il gioco controlla lo stato a ogni avvio leggendo `importazione.toml` e la presenza dei file (non ricalcola le
impronte a ogni avvio: lo fa «Importa di nuovo»).

## 6. Prove e verifica (fase 2)

- prove doctest per ogni formato (MLB, LZW, ENC, EXEPACK) sui file di `original-game/`, saltate se mancano;
- `melchior688 --importa original-game/…` in una casa finta (`XDG_DATA_HOME` in `engine/build_importatore/casa`):
  64 su 64 identici a `data/`, anche partendo dallo zip;
- rilievo del Classico (`tools/regressione/rilievo_classico.sh`) e casi di `tools/regressione/casi.sh` col
  pacchetto `BASE=si` + importazione: 0/110 e riferimento invariato;
- `verifica_pacchetto.sh` sul pacchetto base: nessun file dell'elenco `originale` dentro; partenza da zero,
  schermata d'importazione, importazione, partita;
- le pagine del manuale (volume 1, installazione) e il LEGGIMI del pacchetto base.

## 7. Stima

In giornate di lavoro della sessione, con le prove:

| Tappa | Contenuto | Stima |
|---|---|---|
| A | formati, font, palette, schermate, `.T`, messaggi; impronte attese; `--importa` | 1,5 |
| B | scenari (porto di `tok_*`, `prestazioni`, `missioni_lua`, geodetica, fondali), kit; 22 su 22 identici | 4–5 |
| C | musiche AdLib, Covox, Tandy | 1,5–2 |
| D | risolutore dei percorsi, schermata d'importazione, voce del menu, comportamento coi file mancanti | 2 |
| E | pacchetto `BASE=si`, verifica completa su `engine/build_importatore`, manuale | 1,5 |
| | **totale** | **10–12** |

Le tappe A–C non toccano file condivisi (libreria nuova + `CMakeLists.txt`). La D tocca `main.cpp`,
`risorse.hpp`, `partita.cpp`, `scelta_missione.cpp`, `musica_titoli.cpp`: file della principale, e `main.cpp` è
in mano alla sessione dei difetti della release; si fa con una finestra annunciata. La E tocca
`tools/rilascio/pacchetto_linux.sh` e `verifica_pacchetto.sh`.

Rischio principale: l'identità byte per byte degli scenari (arrotondamenti della proiezione e dei fondali). Se
non si raggiunge su qualche scena, la scena si scarta (§5) e si corregge il porto: il Classico non cambia mai in
silenzio.

## 8. Decisioni per l'utente

- **D1 — traduzioni.** Le traduzioni italiane dei testi EA (briefing, esiti, messaggi di bordo) nel pacchetto
  base come patch di traduzione legata all'inglese del giocatore? Proposta: **sì**. Alternativa: il base mostra
  quei testi in inglese, letti dalla copia del giocatore. (Non è un parere legale: le traduzioni sono opere
  derivate, distribuite di solito proprio così, come patch che richiedono l'originale.)
- **D2 — obiettivi e piano della sandbox.** I 23 file scritti dal progetto nel pacchetto base, con le citazioni
  lunghe dei briefing tolte dal campo `fonte`? Proposta: **sì**.
- **D3 — zip.** Importare anche direttamente dallo zip della copia? Proposta: **sì** (miniz, MIT, una tappa di
  mezza giornata dentro A).
- **D4 — musica del Tandy.** Accettare che `titolo_tandy.wav` importato possa differire di pochi bit da quello di
  oggi (stesso suono, impronta controllata con una tolleranza invece che uguale)? Proposta: **sì**; tutto il resto
  deve uscire identico.
- **D5 — priorità.** 10–12 giornate, con una finestra su `main.cpp` nella tappa D. Si parte subito con A–C, che
  non toccano nessuno?

## 9. Realizzazione (19/11/2026)

- **Risultato:** dalla copia DOS del 1989 (cartella o zip) l'importatore rifà 41 file su 41: 40 identici byte per
  byte a `data/`, il Tandy a tolleranza (D4). Il Classico resta 0/110 sia coi dati di `data/` sia con quelli
  importati. Gli altri 23 file dei 64 (obiettivi e piano della sandbox) sono dati del progetto nel pacchetto base
  (D2): nel piano le citazioni lunghe dei briefing sono diventate inizio della frase + id del paragrafo.
- **Codice:** libreria `engine/importatore` (senza SDL). Formati (MLB, LZW, ENC, EXEPACK, zip con l'inflate del
  motore: niente miniz), impronte SHA-1/SHA-256 proprie, convertitore degli scenari portato da Python (esecutore
  simbolico con razionali a 128 bit, numeri scritti come Python), kit, musiche (AdLib con ymfm come vgmrender, Covox,
  Tandy col filtro di `resample_poly` rifatto), proiezione dei teatri con la geodetica di Karney di PROJ 9.8.1
  (`engine/terzi/geodesic`, MIT).
- **Ricette** in `data/motore/importazione`, prodotte da `tools/importatore/prepara_ricette.py`: `attesi.toml` (impronte;
  per il Tandy una firma di RMS a blocchi), `versioni.toml`, `messaggi_bordo.ricetta.tsv` e `scene_traduzioni.tsv`
  (traduzioni legate allo SHA-1 dell'inglese, D1), `posa_scene.toml` (posa delle carte e griglie dei teatri).
- **Nel gioco, diverso dal §4:** niente risolutore in ogni punto di caricamento. L'importatore prepara una *vista*
  (`<importati>/vista`): uno specchio di `data/` del pacchetto fatto di collegamenti, con dentro i file importati. Il
  gioco la usa come `data/motore` e `data/missioni`. Così obiettivi, libreria, prove e `../suoni` restano dove il
  codice li cerca, e in `main.cpp` bastano poche righe (`app/avvio_originale.hpp`). A ogni avvio il gioco confronta
  la firma della vista (cartella, contenuto dei dati del pacchetto, data dell'importazione) e, se è cambiata, la rifà:
  segue un pacchetto spostato e, dalla v0.6.0, una versione nuova estratta sopra la vecchia.
- **Indispensabili** (senza, solo la schermata d'importazione): palette, font, messaggi di bordo e, diverso dal §5, i
  kit delle rapide (il menu e l'editor li caricano sempre).
- **Interfaccia:** `--importa CARTELLA|ZIP`, `--schermata importazione`, la schermata al primo avvio
  (`app/schermata_importazione`); manuale, volume 1, capitolo 13 e appendice A.25.
- **Prove:** `engine/build_*/prove_importatore` (la verifica completa la lancia sempre); il pacchetto con
  `tools/rilascio/verifica_pacchetto.sh` (impronte, importazione nell'isola).

## 10. I testi inglesi del 1989 (14 e 15/12/2026)

- Con la traduzione inglese (`docs/31_traduzione_inglese.md`) l'importatore rifà anche `testi/messaggi_bordo_en.tsv`
  (l'inglese letto da `GAME.EXE` con la ricetta `messaggi_bordo_en.ricetta.tsv`): 42 file.
- Dal 15/12/2026 rifà anche `lingua/en/classico.tsv`, l'interfaccia del Classico coi testi dei `.CLS` del 1989 (prima
  restava fuori: il pacchetto base mostrava il Classico inglese con le scritte della traduzione, «BACK ... MAX» invece
  di «REV ... FLANK»). Ricetta `classico_en.ricetta.tsv`: per ognuna delle 204 voci l'italiano e i pezzi dell'inglese
  nei `.CLS` di `DISK1.MLB`/`DISK2.MLB` (`FILE.CLS:inizio:lunghezza`); il produttore li unisce con uno spazio, li pulisce
  come `tools/lingua/classico_en.py` (via il markup `@TESTO:TASTO@`, spazi compressi) e controlla lo SHA-1 di ogni
  voce. In tutto 43 file.
