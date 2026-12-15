# Convenzioni della traduzione inglese

Sessione A, 14/12/2026. Vale per tutte le sessioni della traduzione (piano in `docs/31_traduzione_inglese.md`).
Regola di fondo: **l'italiano resta la lingua di riferimento** e non cambia; l'inglese si aggiunge accanto, e dove
manca il gioco mostra l'italiano (ricaduta). Nessuna sessione cambia un testo italiano per far posto all'inglese.

## 1. Il meccanismo della lingua

- Una sola lingua per processo: `it` (predefinita) o `en`. Si sceglie con `--lingua it|en`, con la voce
  «Lingua / Language» del menu Opzioni, o in `~/.config/melchior688/preferenze.toml` (`lingua = "en"`). La riga di
  comando vince sulle preferenze.
- Nel motore: `engine/nucleo/include/nucleo/lingua.hpp`.
  - `inglese()`: vero se la lingua è `en`.
  - `tr("testo italiano")`: il testo nella lingua scelta. In italiano restituisce la stringa così com'è, senza
    cercarla: il gioco in italiano resta identico byte per byte.
  - `trc("contesto", "testo italiano")`: come `tr`, per lo stesso italiano che in inglese si dice in due modi.
  - `trf("Siluro {} lanciato da {}", a, b)`: testo con segnaposto. Gli argomenti sono stringhe o interi; i numeri
    con decimali si formattano prima con `num(v, cifre)`, che usa la virgola in italiano e il punto in inglese.
  - `bil(it, en)`: per i dati che hanno già i due campi (missioni, enciclopedia, carriera…): `en` se la lingua è
    inglese e `en` non è vuoto, altrimenti `it`.
- Nel Python (generatori del manuale, pipeline): `tools/lingua/catalogo.py`, stesse funzioni (`tr`, `trc`, `trf`,
  `bil`) e stesso catalogo; i generatori prendono `--lingua en`.

## 2. Il catalogo (stringhe senza un campo inglese proprio)

- File: `data/motore/lingua/en/*.tsv`, UTF-8, letti tutti all'avvio (anche dalla cartella dei file importati).
  La chiave è **il testo italiano esatto**, come sta nel codice o nel dato.
- Una riga per testo: `italiano<TAB>inglese<TAB>contesto`. Il contesto è facoltativo (serve solo con `trc`).
  Sequenze: `\n` a capo, `\t` tabulazione, `\\` barra. Le righe che cominciano con `#` sono commenti.
- Inglese vuoto = non ancora tradotto: il gioco mostra l'italiano e il controllo lo elenca.
- Segnaposto: `{}` in ordine, oppure `{0}`, `{1}`… per cambiare l'ordine in inglese. Quelli con un nome
  (`{COMANDANTE}`, `{N}`…) restano uguali e li sostituisce il codice. L'inglese deve avere gli stessi segnaposto.
- File per area (li scrive e li aggiorna A; una sessione che trova un testo mancante lo segnala nella nota):

| File | Contiene |
|---|---|
| `codice_app.tsv`, `codice_missioni.tsv`, `codice_nucleo.tsv`, `codice_grafica.tsv` | i letterali di `engine/<area>` passati a `tr`/`trc`/`trf` |
| `dati_<nome>.tsv` | i campi visibili dei file di `data/motore` che non hanno un campo `_en` (per esempio `dati_libretto.tsv`, `dati_comandi_schermata.tsv`, `dati_tasti.tsv`, `dati_crediti.tsv`) |
| `classico.tsv` | l'interfaccia del Classico con i testi del 1989 (generato, vedi §4; contesto `classico`) |
| `varie.tsv` | traduzioni di testi che arrivano dai dati (`tr(variabile)`) e non ancora reclamati da un file `dati_` |
| `tools/lingua/manuale_en.tsv` | i testi fissi dei generatori del manuale (`T('...')`): non va nel pacchetto |

- Strumento: `tools/lingua/catalogo.py --aggiorna` raccoglie le chiavi nuove dal codice e dai dati (lasciando
  intatte le traduzioni già scritte); `--controlla` elenca le chiavi senza inglese, i segnaposto che non tornano e
  le chiavi che non esistono più, ed esce con 1 se ce ne sono. La stessa verifica gira nella suite (doctest).

## 3. Dove va l'inglese, sorgente per sorgente

| Sorgente | Dove va l'inglese | Chi |
|---|---|---|
| Stringhe C++ visibili (`engine/app`, `missioni`, `nucleo`, `grafica`) | il codice le passa a `tr`/`trf`; l'inglese nel catalogo `codice_<area>.tsv`. La diagnostica (log, `--verifica`, eccezioni che il giocatore non vede) resta italiana | A |
| Messaggi di bordo (`data/motore/testi/messaggi_bordo.tsv`) | nuovo `data/motore/testi/messaggi_bordo_en.tsv`, stessi codici. Codici del 1989: il testo di `GAME.EXE` (`docs/traduzione/messaggi_bordo.json`, `messaggi_exe.json`, campo `en`). Codici del 1989: il testo di `GAME.EXE` così com'è (minuscolo, senza punteggiatura; il motore lo mette in forma con `forma_1989`). Codici del motore (200 e oltre): `tools/pipeline/messaggi_motore_en.tsv` (codice TAB inglese). `esporta_motore.py` unisce le due parti; nel pacchetto base lo rifà l'importatore (`messaggi_bordo_en.ricetta.tsv`). Dopo una modifica: `esporta_motore.py` (o solo `esporta_testi_en`) e `tools/importatore/prepara_ricette.py` | A |
| TOML che hanno già i campi `_en`/`en` (`achievement`, `carriera`, `missioni_rapide`, `albo_onore_storico`, `enciclopedia`) | il campo inglese **nel sorgente della pipeline** (`tools/pipeline/achievement.py`, `carriera.py`, …), poi si rigenera. Mai nell'uscita | A (enciclopedia: C) |
| Altri TOML e TSV di `data/motore` con testo visibile (`libretto`, `comandi_schermata`, `tasti_predefiniti`, `crediti`, `decorazioni_grafica`, `sandbox_originali`, `interazioni`, …) | catalogo `data/motore/lingua/en/dati_<nome>.tsv`, chiave = valore italiano del campo. Il file di dati non cambia | A |
| Missioni della libreria (`data/missioni/libreria/LIB_*.lua`) | ogni testo visibile è già una coppia `{ it = "…", en = "…" }`: titolo, obiettivi, briefing, esiti, messaggi propri, radio, scritte. Si cambia **solo** la stringa dopo `en =`. Il blocco `editor = { … }` in fondo ripete titolo e testi: va tenuto uguale al blocco della missione (l'editor rilegge quello). Il `.m688m` accanto si rifà dal `.lua` (A dà il comando) | D |
| Missioni originali (`data/missioni/SCENE*.lua`) | generate da `tools/re/missioni_lua.py`: `en` è già il testo del 1989 (briefing, esiti). **Non si toccano** | — |
| Obiettivi (`data/missioni/obiettivi/SCENE*.lua`) | campi `testo = { it, en }`: solo `en` | D |
| Radio (`data/missioni/radio/SCENE*.lua`) | campi `testo = { it, en }`; `da`, `oggetto`, `classifica` sono già in inglese militare e valgono per tutte e due le lingue | D |
| ASW (`data/missioni/asw/*.lua`) | nessun testo visibile | — |
| Prove della sandbox (`data/missioni/prove/PROVA_*.lua`) | come la libreria: solo `en` | D |
| Kit delle rapide e apertura (`data/motore/missioni_rapide/*.lua`, `data/motore/apertura/*.lua`) | generati o del motore: se hanno testo visibile, coppie `{ it, en }` messe da A | A |
| Missioni rapide (`missioni_rapide.toml`) | campi `en` nel sorgente `tools/rapide/` | A |
| Enciclopedia e museo | `tools/pipeline/enciclopedia_testi_en/` (stessi file e chiavi di `enciclopedia_testi/`) e `tools/pipeline/enciclopedia_reali_en.yaml`; `enciclopedia.py` li unisce nei campi `_en` di `enciclopedia.toml` | C (generatore: A) |
| Parti generate del manuale (`<!-- generato: NOME -->`) | i generatori `tools/pipeline/manuale*.py --lingua en` scrivono fra i segni nei file di `docs/manuale_enhanced_en/`, prendendo l'inglese dal catalogo e dai campi `_en`. B tiene i segni e non traduce a mano quello che c'è in mezzo | A |
| Carte e note d'epoca (toponimi, annotazioni, enti, cartigli) | toponimi: campo `en` già presente (`toponimi.py`); annotazioni e cartigli: le sigle nautiche (ED, PA, Rep) valgono in tutte e due le lingue, le scritte libere vanno in `dati_carte.tsv` | A |
| Crediti (schermata e `LICENZE`) | titoli, gruppi e note visibili in `dati_crediti.tsv`; nomi, licenze e URL non si traducono | A |
| Pacchetto: `LEGGIMI.txt`, `688.sh` | accanto a `LEGGIMI.txt` un `README.txt` inglese; i messaggi di `688.sh` seguono `LANG` (inglese se non comincia con `it`) | A |
| Manuale (prosa) | `docs/manuale_enhanced_en/` (stessa struttura e stessi nomi di file di `docs/manuale_enhanced/`) | B1–B3 |

Testi che non si traducono in nessun caso: nomi propri di unità, navi, basi e persone; sigle militari (SOSUS,
LAMPS, TMA, CPA…); le didascalie `[NOME BATTELLO]` della protezione SEND CODE; i nomi dei file.

## 4. Il Classico in inglese

- Il Classico in inglese usa **i testi originali del 1989**, non una ritraduzione: interfaccia da
  `docs/traduzione/interfaccia_en.json` (accoppiata a `interfaccia_it.json`, anche nelle forme `it_breve`),
  messaggi da `messaggi_bordo.json`/`messaggi_exe.json` (`en`), briefing ed esiti dal campo `en` delle `SCENE*.lua`,
  manuale originale da `memoria_en.json`.
- `classico.tsv` lo genera `tools/lingua/classico_en.py` da quei file (contesto `classico`); a mano non si scrive.
  Dove l'originale scriveva in minuscolo o con refusi, il Classico mostra il testo com'era (MAIUSCOLO come la
  barra dell'originale); i refusi dell'originale si correggono solo se la correzione non cambia lo spazio.
- Il rilievo del Classico (`tools/regressione/rilievo_classico.sh`) deve dare 0/110 in tutte e due le lingue.

## 5. Stile e spazi

- Inglese americano, terminologia US Navy e NATO dell'epoca (1989): conn, sonar room, maneuvering, fire control,
  TMA, *Captain* per il comandante americano e *Comrade Captain* per quello sovietico. Unità come nell'italiano
  (nodi, iarde, piedi o metri dove l'italiano li usa); punto decimale in inglese.
- Termini del 1989: `docs/traduzione/glossario.md` (l'inglese originale vince). Termini nuovi: ogni sessione li
  annota in `docs/traduzione_en/termini_<sessione>.md`, una riga `italiano → inglese` (nota facoltativa).
- Interfaccia a 640×480: il testo inglese non deve occupare più spazio dell'italiano. Se non entra, nel catalogo si
  scrive direttamente una forma breve (non c'è un campo `breve` a parte). A controlla le schermate di tutte le
  stazioni in inglese (`--schermata`, `--istantanea`).
- Maiuscole: il codice fa il maiuscolo dove serve (`maiuscolo()`): nel catalogo si scrive con le maiuscole
  normali dell'inglese, come l'italiano accanto.

## 6. Avanzamento

Ogni sessione tiene `docs/traduzione_en/avanzamento/<sessione>.md` e lascia nella nota condivisa le richieste per
file che non possiede.
