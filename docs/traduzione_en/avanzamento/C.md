# Avanzamento della sessione C (enciclopedia e museo)

14/12/2026. Piano: `docs/31_traduzione_inglese.md`. Stato: **fatto**. Manca il caricamento, che spetta ad A (nota
condivisa `C-enciclopedia-per-A.md`).

## Fatto

- `tools/pipeline/enciclopedia_testi_en/`: 13 file, 239 voci, stessi file, voci e ordine di
  `enciclopedia_testi/`. Per ogni voce:
  - `nome`: il nome inglese (campo nuovo; 104 nomi tradotti, gli altri uguali all'italiano, tutti in caratteri latini);
  - `en`, `uso_en`;
  - `fonti`, `armi_tipiche` (`voci` invariate, `altre` e `fonte` tradotte).
  Non ci sono `it` e `uso_it`.
- `tools/pipeline/enciclopedia_reali_en.yaml`: 42 classi e voci, 97 valori, con `valore` e `conf` invariati. In
  inglese ci sono `nota`, `fonte`, `testo_en` e `gioco_en`.
- Base: la vecchia versione inglese che stava già nei YAML italiani (`en`, `uso_en`), portata in grafia americana e
  con le virgolette “ ”. Poi una rilettura voce per voce contro `it` e `uso_it`, divisa in 6 gruppi di file, più una
  passata finale di coerenza fra i file.
  - Correzioni di fedeltà, sempre piccole (nessun numero, data o nome era sbagliato). Esempi: Oscar II «due eliche»;
    Trafalgar «capoclasse»; Kidd; Spruance; Kitty Hawk; Ka-27 «di quota»; Barents «strato di 20-40 metri»; Baltico,
    sopra l'alocline; Tomahawk «72 ore»; UMGT-1.
  - Lessico US Navy e NATO: seeker, fairwater planes, VLS tubes, flank speed, baffles, variable-depth sonar, Kola
    Inlet, engine order telegraph, drain and trim pumps, stricken, Cuban Missile Crisis.
  - STIMA è diventato ESTIMATE in tutte le voci: per ogni voce il numero di STIMA nell'italiano è uguale al numero di
    ESTIMATE nell'inglese.
  - Date all'americana, numeri con la virgola delle migliaia, 1980s.
- Controllo: `python3 tools/pipeline/enciclopedia_testi_en/controlla_en.py <radice> [--avvisi]`. Oggi dà 0 errori e
  0 avvisi. Verifica:
  - file, voci e ordine;
  - campi obbligatori e non vuoti: `nome` (in caratteri latini), `en`, `uso_en`, `fonti` (stesso numero di voci),
    `armi_tipiche` (`voci` identiche);
  - reali: `valore` e `conf` identici.

  Gli avvisi segnalano:
  - italiano rimasto, grafia britannica, virgolette «» o dritte;
  - numeri dell'italiano che mancano nell'inglese (spia di testi divergenti).

  Provato anche su copie guaste: senza `nome`, senza `uso_en`, con `conf` diverso o con `altre` vuota esce con 1.
- Termini: `docs/traduzione_en/termini_C.md`.
- Sorgenti esterne del museo e delle schede F1 che restano in italiano: segnalate ad A, con l'inglese proposto
  (nazioni, periscopi, ghiaccio dei teatri, 25 didascalie di foto, etichette della scheda, «(SEGUE)», basi e sistemi
  in grafia britannica). Sono nella nota `C-enciclopedia-per-A.md`.

## Dubbi sull'italiano: risolti (14/12, su incarico della principale)

Gli 11 dubbi sono stati verificati sui dossier e, dove non bastavano, sul web (sola lettura). Sono corretti
nell'italiano (`enciclopedia_testi/`, anche nel vecchio `en`) e nell'inglese di C, con le fonti aggiunte nelle voci.
L'elenco, con il valore giusto e la fonte, è in `docs/31_traduzione_inglese.md`, «Correzioni di fatto all'italiano».
Restano da sistemare `basi.yaml` (righe «Ruolo» di Hachinohe e Misawa) e quattro dossier, che C non possiede: sono
nella sezione «Difetti» dello stesso capitolo.

## Se l'italiano cambia

Ogni modifica a `enciclopedia_testi/` o a `enciclopedia_reali.yaml` va riportata a mano nel file inglese
corrispondente. Il controllo segnala voci e campi nuovi, e con `--avvisi` anche i numeri cambiati.
