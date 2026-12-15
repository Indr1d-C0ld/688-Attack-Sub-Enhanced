# Sessione D: testi delle missioni (avanzamento)

14/12/2026. Copia `melchior-688-en`. Proprietà: le stringhe dopo `en =` in `data/missioni/libreria/LIB_*.lua`,
`data/missioni/obiettivi/SCENE*.lua`, `data/missioni/radio/SCENE*.lua`, `data/missioni/prove/PROVA_*.lua`.

## Stato trovato

Tutte le 2022 coppie `{ it, en }` (881 testi diversi: 41 missioni della libreria, 22 file di obiettivi, 22 di radio,
24 prove) avevano già l'inglese, scritto insieme alle missioni. Nessuna coppia con l'italiano pieno e l'inglese vuoto.
Il lavoro è stato quindi una **rilettura completa** di tutti i testi (it accanto a en) e una revisione per uniformità.

## Strumenti (in questa cartella)

- `D_controllo.py`: lettore Lua minimo (stringhe, commenti, tabelle) che trova ogni coppia it/en e controlla:
  inglese non vuoto e diverso dall'italiano; liste del briefing con le stesse righe; stessi segnaposto
  (`{COMANDANTE}`, `{}`, `{0}`, `%d`); stessi numeri (avviso; migliaia e decimali normalizzati per lingua); parole
  italiane rimaste; grafie britanniche; virgolette « »; lo stesso italiano con un solo inglese in tutto il file
  (missione = blocco `editor`); ogni testo del blocco `editor` presente nella missione. `--elenco FILE.tsv` scrive tutte
  le coppie per la rilettura; `--applica FILE` corregge **solo** le stringhe `en` (tre forme: stringa intera, regex,
  per italiano). Esce con 1 se ci sono errori.
- `D_correzioni.tsv`: le correzioni applicate (regole per `--applica`).
- `D_cambi_en.tsv`: ogni stringa inglese cambiata, vecchia → nuova (93 testi, 182 stringhe nei file contando il blocco
  editor).
- `D_allinea_generatori.py`: riporta gli stessi cambi nei generatori C++ (vedi sotto). Senza `--scrivi` è una prova.

Risultato: `python3 docs/traduzione_en/avanzamento/D_controllo.py` → 109 file, 2022 coppie, **0 errori**, 14 avvisi
(tutti legittimi: «anni Ottanta» → «1980s», «le 22 locali» → «22:00 local»).

## Correzioni fatte

- Inglese americano: Theatre → Theater (84), metres → meters, kilometre, recognise, towards, harbours, afterwards,
  SELF-DEFENCE, ACKNOWLEDGEMENT; north-east/south-west… → northeast/southwest.
- Termini uniformi: «armi trattenute» sempre *weapons hold* (c'era anche *weapons tight*); Ekaterina → Yekaterina
  (come la carta, `kunashir.toponimi.toml`); POLYARNYY → POLYARNY (come la carta); Celtic Shelf maiuscolo; «» → ''.
- *Comrade Captain* al comandante sovietico (I04, il sonarista sull'Alfa).
- Unità come nell'italiano (convenzioni §5): gli strati termici della radio delle missioni originali erano in piedi
  (LAYER AT 400 FEET per 120 metri…): ora in metri, come già SCENE0A; il cavo di Ivy Bells (120 m), il braccio della
  Deep Harvest (5 km), la costa di T9 (2,5 km).
- Titoli con le maiuscole dei titoli inglesi (The Defector, Wounded Wolf, The First Echo, Launch Window, Shallow
  Water, Taut Nerves); SCENE7B: obiettivo più vicino all'italiano.

## Attenzione: i .lua sono generati

I `.lua` della libreria e delle prove sono **uscite** di `engine/strumenti/libreria_missioni.cpp` e
`engine/strumenti/scene_interazioni.cpp` (di A), che contengono gli stessi testi inglesi. Se A rifà la libreria o le
prove senza riallineare i generatori, le correzioni tornano indietro. `D_allinea_generatori.py --scrivi` cambia nei
due generatori gli stessi 79 letterali (uno spezzato su due righe viene riunito). Va lanciato da A (i file sono suoi).

Verifica fatta da D senza toccare `engine/`: copia dei sorgenti nello scratchpad, `D_allinea_generatori.py --scrivi`
sulla copia, build di `libreria_missioni` e `scene_interazioni`, uscita in una cartella a parte. Risultato: i 41
`LIB_*.lua`, i 24 `PROVA_*.lua` e `vetrini.toml` sono **identici byte per byte** a quelli corretti qui; dei 41
`.m688m` cambiano solo le stringhe inglesi e l'impronta sha256 del contenuto (le impronte di teatro, classi e kit
restano uguali). I `.m688m` rigenerati sono stati copiati in `data/missioni/libreria/`.

Gli obiettivi e la radio delle SCENE sono scritti a mano: nessun generatore.

## Prove

Build propria nello scratchpad (`cmake -S engine -B <scratch>/build_D`, `melchior688` e `prove`), senza toccare
`engine/build_en` di A.

- `prove -tc="*scene*,*interazioni*,*pacchett*,*editor*,*radio*,*obiettiv*,*stazione missili*,*lingua*,*testi*"`:
  83 casi, 211215 asserzioni, tutte superate.
- `prove -tc="libreria*"` (il caso «i file sono aggiornati»: rilettura e riscrittura identica del `.lua` con lo
  scrittore dell'editor, import del `.m688m`, 30 minuti nei due livelli, più vittorie e sconfitte preparate):
  53 casi, 4195 asserzioni, tutte superate.
- `melchior688 --lingua en --secondi 900 --istantanea` su LIB_I04, LIB_S16, LIB_S23, PROVA_S8 (1200 s) e SCENE1A
  (500 s): nessun errore, scene integre. `--schermata briefing` su LIB_I04 e SCENE1A: vedi la nota per A (il motore non
  mostra ancora l'inglese delle missioni: titolo, esiti, corpo del briefing).
