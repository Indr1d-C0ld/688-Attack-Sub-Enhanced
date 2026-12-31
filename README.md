# 688 Attack Sub Enhanced

Enhanced Edition: complete tour of the simulation, v0.1.0 preview:
https://www.youtube.com/watch?v=CFubJLEGWzI

[![Listed on Reversed with AI](https://reversedwithai.com/badge.svg)](https://reversedwithai.com/p/688-attack-sub-9a1d49f9?utm_source=badge&utm_medium=readme (https://reversedwithai.com/p/688-attack-sub-9a1d49f9))

> **In English, in short.** A fan-made, non-commercial remake of *688 Attack Sub* (1989), written from scratch in
> C++20 with SDL3 and Lua 5.4. It has two modes. **Classic** replays the 1989 game: the same 22 missions, rules and
> screens, rebuilt from a study of the original executable. **Enhanced** keeps those missions and adds 41 new ones,
> plus quick missions, a mission editor and a sandbox with a "god's-eye" view of the AI. Enhanced also models what the
> original only suggested: sonar and acoustics (waterfalls, LOFAR, DEMON, towed arrays), weather and sea state, real
> bathymetry for seven theatres, real periscopes, a radio room, damage and flooding, and an AI that sees and does what
> the player does. Around it come a career with briefings and debriefings, playable as the US Navy or the Soviet Navy,
> and an in-game museum and encyclopedia. It runs on **Linux x86-64 and on Windows 10/11 (64-bit)**: the Windows build
> plays exactly the same games as the Linux one, number for number, so seeds, mission codes and replays carry over.
> Six stations (Sonar, Chart, Periscope, Ship Control, Radio, Status) are redrawn at 960×540 in 256-color pixel art and
> work with the mouse, on both boats: the Los Angeles and the Soviet Alfa each have their own consoles, instruments and
> systems. Everything else is at 640×480 for now. The preview packages are self-contained: binaries, data, FM and MT-32 music and a four-volume PDF manual; unpack and
> play, no installation. The distributable package carries no Electronic Arts files: on first start it imports fonts,
> palettes, missions and music from your own copy of the 1989 DOS game.
> **The game is fully playable in English or Italian**: press `L` in the menu (*Lingua / Language*) or start it with
> `--lingua en`. Everything is translated: interface, stations, crew reports, missions, briefings, career, museum and
> encyclopedia; the Classic mode in English uses the original 1989 texts. The four-volume manual comes in English too
> (`manuale/en/` in the package). Developer documentation and code comments are in Italian.
> Not affiliated with or endorsed by Electronic Arts, who own the *688 Attack Sub* trademark.

---

**Remake non ufficiale e amatoriale.** Non è affiliato a Electronic Arts, titolare del marchio *688 Attack Sub*, né
approvato da essa. Il gioco originale (Electronic Arts, 1989) resta dei suoi proprietari.
In `data/` ci sono file ricavati dal gioco originale, elencati in [`LICENZE/PROPRIETARI.txt`](LICENZE/PROPRIETARI.txt),
che non vanno ridistribuiti.

## Che cos'è

*688 Attack Sub Enhanced* rifà da zero il simulatore di sottomarini del 1989, in C++20 con SDL3. Le missioni sono in
Lua 5.4. Il gioco si apre con una scelta fra due modi:

- **Classico.** Il gioco del 1989 com'era: le 22 missioni originali con le loro regole e i loro schermi, col 688 o con
  l'Alfa sovietico. Si va subito in mare, senza briefing e senza carriera. Il comportamento viene dallo studio
  dell'eseguibile originale (`docs/01_analisi_tecnica_originale.md`, `docs/04_vm_missioni.md`). Un rilievo
  automatico controlla che resti identico all'originale (vedi [Prove e regressione](#prove-e-regressione)).
- **Enhanced.** Le stesse missioni e molte altre. Sonar, acustica, meteo e IA sono modellati sul vero. C'è una carriera
  con l'albo dei comandanti, per la US Navy o la Marina sovietica (VMF), con briefing e debriefing. Ci sono anche le
  missioni rapide, l'editor delle missioni e il vetrino dell'IA.

Il modo si cambia quando si vuole dal menu delle missioni, col tasto `O`, e la scelta resta.

## Novità rispetto all'originale

- **Sonar.** Cascate (waterfall) nello stile dei ricevitori SDR, LOFAR, DEMON e analizzatore di banda stretta. Le
  schiere sono quattro: sferica BQQ-5, di prua, rimorchiata TB-16 col filo filato e VDS sulle navi. Il sonar attivo ha
  echi e riverbero. Il tracker assegna i contatti. Il sonarista dell'equipaggio ha quattro livelli, da nessuno a
  esperto, e classifica con la scala vera: NONSUB, POSSUB, PROBSUB solo con la conferma del DEMON, CERTSUB mai dalla
  sola acustica.
- **Acustica.** Propagazione coi profili del suono di ogni teatro, rumore del mare e del traffico, firme acustiche
  delle classi, cavitazione e transitori. L'audio di bordo cambia stazione per stazione.
- **Fondali veri e carte d'epoca.** Sette teatri (Baltico, Barents, Mar Celtico, Fær Øer, Gibilterra, Kunashir,
  Otranto) con la batimetria EMODnet (ETOPO dove EMODnet non arriva). La carta nautica è quella che una parte aveva nel 1989: rilievi,
  annotazioni e lacune comprese. Ha tre stili: VGA, nautica e foglio. La navigazione può essere perfetta o realistica,
  coi punti nave e, se si vuole, il GPS «1990+».
- **Meteo e mare.** Vento, stato del mare, visibilità, nebbia, giorno e notte col Sole vero. Di notte si vedono le luci
  di navigazione (COLREG 1972).
- **Periscopi veri.** Il Type 2 d'attacco e il Type 18 di ricerca, con 1,5× e 6×, stadimetro, libretto di
  riconoscimento con 47 classi a tre angoli e angolo sulla prora per la TMA. Le foto si giudicano in debriefing.
- **Armi e danni.** Mk 48 filoguidati, Harpoon, Tomahawk e mine, con la sala siluri e il carico. I danni sono per
  compartimento, con allagamento, incendi, assetto e affondamento fisico. Dentro c'è anche lo spaccato del battello.
- **Sala radio.** Le finestre di comunicazione, gli ordini FLASH e IMMEDIATE, l'ELF sotto il ghiaccio e l'ESM, con i
  messaggi della missione da leggere a tempo.
- **IA simmetrica.** Le unità controllate dall'IA vedono e fanno solo ciò che può fare il giocatore, coi loro
  sensori. Questo vale anche fra loro: scorte, ASW aereo con boe e sonar a immersione, artiglieria.
- **Carriera.** Fascicoli, gradi, decorazioni, albo d'onore e statistiche. Briefing e debriefing sono nello stile dei
  simulatori MicroProse dell'epoca, con gli eventi uno alla volta.
- **Missioni.** Le 22 originali portate in Lua, 41 nuove della libreria, le missioni rapide generate da un codice e
  l'editor.
- **Sandbox e vetrino di Dio.** Gli esperimenti `.m688v`, la vista dal vivo con la verità di tutte le unità, il
  registro degli eventi, i replay e le serie di partite con statistiche (`serie_sandbox`, `serie_ab`).
- **Museo ed enciclopedia.** Voci su unità, sensori e armi con foto «alla 1989» e fonti. La scheda tecnica si apre da
  ogni stazione con F1.
- **Musica.** FM dal vivo con un OPL3 emulato (ymfm), i titoli del 1989 per AdLib, Tandy e Covox, oppure MT-32: i brani
  resi con le ROM dell'utente, che stanno nel pacchetto privato. Si sceglie col tasto `M` nel menu.
- **Manuale.** Quattro volumi in PDF: uso, riferimento tecnico, storia e unità, tattiche.

## Schermate

Sei stazioni (Sonar, Carta, Periscopio, Manovra, Radio e Stato) sono a 960×540, sul 688 e sull'Alfa, ognuno con le sue
consolle; le altre schermate sono a 640×480. In finestra il gioco ingrandisce i pixel a multipli interi. Le due segnate «Windows» vengono da `melchior688.exe` del pacchetto Windows, girato
sotto Wine: il gioco disegna da sé ogni pixel, quindi su Windows lo schermo è identico.

| | |
|---|---|
| ![Menu iniziale: Classico o Enhanced](docs/immagini_readme/01_menu.png) | ![Sala briefing di una missione Enhanced](docs/immagini_readme/02_briefing.png) |
| Il menu iniziale: Classico o Enhanced. | La sala briefing: ordini, livelli d'informazione, regole d'ingaggio. |
| ![Sonar Enhanced: cascata, LOFAR e tracker](docs/immagini_readme/03_sonar_cascata.png) | ![Carta di navigazione d'epoca delle Fær Øer, attorno a Suðuroy](docs/immagini_readme/04_carta_navigazione.png) |
| Il Sonar del 688 a 960×540: cascata dei rilevamenti, LOFAR, DEMON e contatti. | La Carta del 688 a 960×540: il tavolo da carteggio con la carta d'epoca delle Fær Øer e lo schermo del plottaggio. |
| ![Periscopio d'attacco a quota periscopica](docs/immagini_readme/05_periscopio.png) | ![Quadro danni con lo spaccato del Los Angeles](docs/immagini_readme/06_quadro_danni.png) |
| Il Periscopio del 688 a 960×540: la testa del Type 2 d'attacco, coi rilevamenti, lo stadimetro e il cronometro dell'esposizione. | Lo Stato del 688 a 960×540: lo spaccato dopo un'esplosione vicina, i sistemi in ordine di riparazione, i compartimenti e i rapporti. |
| ![Museo ed enciclopedia: scheda del Los Angeles](docs/immagini_readme/07_museo_enciclopedia.png) | ![Sandbox: sala analisi dal vivo con la verità delle unità](docs/immagini_readme/08_sandbox_dal_vivo.png) |
| Il Museo: la scheda del Los Angeles (SSN-688). | La sandbox: la sala analisi dal vivo, col registro dell'IA. |
| ![Classico: carta di navigazione del 1989](docs/immagini_readme/09_classico_carta.png) | ![Classico: sonar del 1989](docs/immagini_readme/10_classico_sonar.png) |
| Il Classico: la carta com'era nel 1989. | Il Classico: la vista del sonar del 1989. |
| ![Centrale del Los Angeles disegnata con PixelLab](docs/immagini_readme/11_centrale_688.png) | ![Albo dei comandanti coi ritratti PixelLab](docs/immagini_readme/12_albo_comandanti.png) |
| La centrale del 688 nell'Enhanced, disegnata con PixelLab; di notte prende la luce rossa. | L'albo dei comandanti: i ritratti PixelLab, con gradi e decorazioni disegnati dal gioco. |
| ![The Enhanced sonar in English](docs/immagini_readme/13_sonar_inglese.png) | ![The briefing room in English](docs/immagini_readme/14_briefing_inglese.png) |
| Il sonar Enhanced in inglese (`--lingua en`, o tasto `L` nel menu). | La sala briefing in inglese. |
| ![Windows: la scelta della missione](docs/immagini_readme/15_windows_scelta_missione.png) | ![Windows: il sonar a Gibilterra col traffico civile](docs/immagini_readme/16_windows_sonar_gibilterra.png) |
| La versione Windows: la scelta della missione, in inglese. | La versione Windows: il sonar a Gibilterra, coi mercantili nello stretto. |
| ![Il Sonar del 688 nel modo 1989, a fosforo verde](docs/immagini_readme/19_sonar_1989.png) | ![La pagina dell'analizzatore](docs/immagini_readme/20_sonar_analizzatore.png) |
| Lo stesso Sonar nel modo 1989: fosforo verde e nessun aiuto. | La pagina dell'analizzatore: le voci provate, le righe lette e gli otto spettri salvati. |
| ![La Carta del 688 di notte, in luce rossa](docs/immagini_readme/21_carta_notte.png) | ![Il foglio bianco di plottaggio con gli anelli di distanza](docs/immagini_readme/22_carta_foglio.png) |
| La Carta di notte: il tavolo in luce rossa, gli schermi e i numeri accesi. | Il foglio di plottaggio, con gli anelli a 1, 2 e 5 miglia. |
| ![Il periscopio di notte, con la testa in luce rossa](docs/immagini_readme/23_periscopio_notte.png) | ![Il Type 18 in televisione, col libretto di riconoscimento](docs/immagini_readme/24_periscopio_tv.png) |
| Il periscopio di notte: la testa in luce rossa, la vista coi suoi colori. | Il Type 18 di ricerca in televisione, col libretto di riconoscimento aperto accanto. |
| ![La Manovra del 688: casse, quadranti, cloche e telegrafo](docs/immagini_readme/25_manovra.png) | ![La Manovra di notte, in luce rossa](docs/immagini_readme/26_manovra_notte.png) |
| La Manovra del 688 a 960×540: il quadro delle casse, i quadranti, le due cloche e il telegrafo di macchina. | La Manovra di notte: si accelera a tutta, e il foglio ELICA dice che si sta cavitando. |
| ![La sala radio del 688](docs/immagini_readme/27_radio.png) | ![La sala radio mentre trasmette](docs/immagini_readme/28_radio_trasmette.png) |
| La Radio del 688 a 960×540: l'ESM, la telescrivente, il terminale del traffico e il trasmettitore. | La Radio mentre si trasmette un rapporto. |
| ![Lo Stato: lo sgombero delle macchine](docs/immagini_readme/29_stato_sgombero.png) | ![Lo Stato di notte](docs/immagini_readme/30_stato_notte.png) |
| Lo sgombero delle macchine prima di chiudere le porte: la targa sullo spaccato conta i secondi. | Lo Stato di notte, in luce rossa, col foglio dello scafo. |
| ![Alfa: il sonar Okean col tubo tondo Enisej](docs/immagini_readme/31_alfa_sonar.png) | ![Alfa: il tavolo tracciatore Sozh](docs/immagini_readme/32_alfa_carta.png) |
| L'Alfa, il Sonar «Okean»: a sinistra il tubo tondo «Enisej» con la cascata polare, a destra spettro, LOFAR e DEMON. | L'Alfa, la Carta: il complesso di navigazione «Sozh» col tavolo tracciatore. |
| ![Alfa: la testa del periscopio Signal](docs/immagini_readme/33_alfa_periscopio.png) | ![Alfa: il pult di governo Boksit](docs/immagini_readme/34_alfa_manovra.png) |
| L'Alfa, il Periscopio «Signal» col televisore TV-1. | L'Alfa, la Manovra «Boksit»: rotta e quota a mano, in automatico o a programma, con una leva sola. |
| ![Alfa: la sala radio Molnija](docs/immagini_readme/35_alfa_radio.png) | ![Alfa: il quadro danni Ritm durante un incendio](docs/immagini_readme/36_alfa_stato.png) |
| L'Alfa, la Radio «Molnija» con l'intercettazione «Bukhta», durante una trasmissione. | L'Alfa, lo Stato «Ritm»: i sei compartimenti, i quadri a lampade e la televisione di bordo durante un incendio. |
| ![Sala siluri: il deposito, la rastrelliera e la scheda del Mk 48](docs/immagini_readme/17_sala_siluri.png) | ![Bacheca dei riconoscimenti](docs/immagini_readme/18_bacheca.png) |
| La sala siluri: deposito, tubi, rastrelliera e scheda dell'arma. | La bacheca dei riconoscimenti, divisi in sette schede. |

## Novità della v0.7.0

- **Le sei stazioni dell'Alfa a 960×540.** L'Alfa sovietico non usa le consolle del 688 ridipinte: ha le sue, disegnate da
  capo in smalto chiaro e bachelite, coi nomi dei sistemi veri del progetto 705. Si usano col mouse, come quelle del 688;
  i tasti restano. Le Armi, la pagina dell'intercettazione, le schermate di contorno e tutto il Classico restano a 640×480.
- **Sonar «Okean».** La cascata dei rilevamenti è polare, su un tubo tondo («Enisej»): la prua in alto, il tempo dal bordo
  verso il centro, il settore cieco a poppavia. Accanto, il tubo dell'analisi con spettro, LOFAR e DEMON e l'elenco dei
  contatti. Nei modi moderno e 1989.
- **Carta «Sozh».** Il tavolo tracciatore del complesso di navigazione, con gli stessi strumenti della Carta del 688.
- **Periscopio «Signal».** La testa con la scala della vista, la bussola dei rilevamenti, il telemetro e il cronometro
  dell'esposizione, e il televisore TV-1 con la telecamera verticale sulla vela, per guardare il ghiaccio da sotto.
- **Manovra «Boksit».** Rotta e quota sono due canali gemelli, a mano, in automatico o a programma lungo i punti della carta.
  Una leva sola governa i due assi. Il pannello ПОКС ha le casse, gli sfoghi e le lampade delle aperture dello scafo.
- **Radio «Molnija» e «Bukhta».** Telescrivente, ricevitore d'allarme radar, terminale del traffico e trasmettitore. Niente
  satellite: ci sono la seduta di comunicazione, l'ora di Mosca e l'ELF di ZEVS.
- **Stato «Ritm».** Lo spaccato coi sei compartimenti, tre quadri a lampade («Gamma», «Tembr», «Takt-T»), le finestre
  d'avaria e la televisione di bordo in bianco e nero, che mostra l'acqua, il fumo e il fuoco nei locali.
- **F11 per battello.** L'elenco dei comandi dice quelli del battello su cui si è, mouse compreso.
- **Manuale.** I capitoli dell'Alfa sono riscritti nei volumi 1 e 2, nelle due lingue, con dodici figure nuove. Nel manuale
  inglese tre righe dell'elenco dei comandi erano rimaste in italiano.
- **Difetto corretto: due avvii insieme dopo un aggiornamento.** Col pacchetto distribuibile potevano guastare la cartella di
  lavoro dei dati importati.

La simulazione non cambia: partite, codici, replay e carriera della v0.6.0 restano validi.

## Novità della v0.6.0

- **Sei stazioni del 688 a 960×540.** L'Enhanced passa a 960×540 (16:9, 256 colori) una stazione alla volta: sono pronte
  Sonar, Carta, Periscopio, Manovra, Radio e Stato. Le Armi, la pagina dell'intercettazione, l'Alfa e le schermate di
  contorno restano per ora a 640×480; la finestra si adatta da sola. La prima è il
  **Sonar del 688**: la consolle ridisegnata in pixel art, la cascata dei rilevamenti con un punto per grado, LOFAR e
  DEMON più larghi, i contatti su uno schermo a parte, nei modi moderno e 1989. A 1920×1080 la tela sta esattamente due
  volte. Il Classico resta identico, a 640×480.
- **La Carta del 688, un tavolo da carteggio.** Anche la seconda stazione è a 960×540: la carta d'epoca fissata al tavolo
  di legno, righello, matite, compasso, cronometro e regolo di Ekelund nel vassoio, uno schermo del plottaggio con le
  pagine dei contatti, della rotta, della nave e del meteo e con le letture di ogni strumento, l'ecoscandaglio con la sua
  carta termica. La rotta fra i punti è tracciata a matita, coi gradi e le miglia. Di notte il tavolo è in luce rossa. Il
  foglio si trascina e si ingrandisce col mouse, un clic su un contatto lo fa bersaglio.
- **Il Periscopio del 688, la testa vera.** La terza stazione a 960×540: l'oculare grande al centro, il nastro dei
  rilevamenti nella scala della vista coi contatti sotto, le due maniglie, il cerchio dei rilevamenti polari, il quadrante
  dell'elevazione, lo stadimetro a dischi col volantino, il cronometro della testa fuori con una luce al secondo e uno
  schermo coi fogli degli alberi, dei contatti, dell'ESM e delle guardate. Col Type 18 in televisione al posto dell'oculare
  c'è il monitor. La vista si trascina con la mano, la rotella ingrandisce, ogni strumento si gira col mouse; di notte la
  testa è in luce rossa.
- **La Manovra del 688, il posto dei timonieri.** La quarta stazione a 960×540: a sinistra il quadro delle casse, con le
  leve del soffiaggio d'emergenza, il sinottico dell'acqua nelle casse e nei compartimenti e diciotto spie per le aperture
  dello scafo; al centro velocità, girobussola e quota sui quadranti, gli indicatori dei piani e del timone e le due cloche
  che si muovono; a destra il telegrafo di macchina e uno schermo coi fogli del profilo, degli ordini, delle casse,
  dell'elica e del diario. Si tocca una rotta sulla bussola, una quota o una velocità sui quadranti e il battello ci va; le
  cloche e le leve si trascinano, le manopole girano con la rotella.
- **La Radio del 688, la sala radio.** La quinta stazione a 960×540: la telescrivente scrive i messaggi sulla carta mentre
  arrivano, l'ESM WLR-8 mostra ogni radar alla sua frequenza e la traccia nel tempo, il terminale ha i fogli del traffico,
  delle trasmissioni in onda, delle antenne, dell'intelligence e degli inviati. Ci sono l'orologio Zulu coi minuti di
  silenzio, le regole d'ingaggio e il trasmettitore col pulsante sotto la guardia.
- **Lo Stato del 688, il quadro del controllo danni.** La sesta stazione a 960×540: lo spaccato del battello a tutta
  larghezza con acqua, fiamme, guasti e squadre al lavoro, la lente su un compartimento, i tredici sistemi in ordine di
  riparazione, i livelli di acqua, fuoco, fumo e ossigeno. Lo schermo ha cinque fogli: rapporti, squadre, scafo, impianti e
  storico, il grafico dell'ultima mezz'ora. Le porte si chiudono e i sistemi si riordinano con un clic.
- **Difetto corretto: il 688 torna sotto dopo un soffiaggio d'emergenza.** Restava in superficie, perché l'aria nelle casse
  non aveva modo di uscire. Ora `Ctrl+G` apre gli sfoghi su ogni battello, e `Ctrl+K` e `Ctrl+J` regolano l'assetto a mano:
  fino alla v0.5.1 erano comandi della sola Alfa.
- **La costa al periscopio.** Monti e scogliere hanno pendii lisci, con bosco, roccia e neve, anche a 6× e 12×; dov'è la
  terra lo dice sempre il fondale vero.
- **Difetto corretto: la freccia su del periscopio.** Alza la linea di mira, come dice il manuale; nella v0.5.1 e nelle
  precedenti l'abbassava.
- **La consolle si usa col mouse.** Un clic sulla cascata punta il fascio, uno sul LOFAR porta il cursore; i tasti si
  premono, le manopole girano, la sfera si trascina, la rotella ingrandisce. I comandi da tastiera sono gli stessi.
- **Difetto corretto: la leva del telegrafo.** Dopo un ordine rifiutato restava sulla posizione chiesta; ora torna su quella
  vera.
- **Aggiornare il pacchetto distribuibile.** Estratto sopra la versione vecchia, il gioco si accorge dei dati nuovi e rifà
  la sua cartella di lavoro; prima poteva continuare a usare l'elenco dei file precedente.
- **F11 in inglese.** L'elenco dei comandi scrive in inglese anche i nomi dei tasti (Shift, Enter, le frecce) e i consigli in
  rosso in cima alle schede, che erano rimasti in italiano.

## Novità della v0.5.1

- **Avvio più rapido.** Il gioco apriva all'avvio tutti i 68 modelli 3D; ora ognuno si legge la prima volta che serve, e
  la decompressione è più veloce. Il tempo di processore per arrivare in mare scende da 5,8 a 0,9 secondi.
- **Schermo intero.** `Alt+Invio` da ogni schermata, oppure `--schermo-intero` e `--finestra`; la scelta resta.
- **Briefing.** La scheda della missione mostra sempre tutti i campi: il meteo mancava in italiano, il codice della
  partita in inglese.
- **Quota.** Centrale, quadro danni e Manovra dicono la stessa quota: a quota periscopica le prime due segnavano 6 m
  invece di 18.
- **Testi per intero.** I nomi della bacheca, le schede tecniche del Museo e le note della Sala siluri si leggono fino in
  fondo.
- **F10.** Cambiare l'uscita a schermo non riporta più la grafica «procedurale» a «pixellab».
- **Sala siluri in inglese.** Guida e note delle armi e carichi per compito erano rimasti in italiano: ora sono
  tradotti, e il controllo del catalogo guarda anche quel file.

## Novità della v0.5.0

- **Versione per Windows.** Windows 10 (1903 o successivo) e Windows 11, a 64 bit: uno zip da estrarre, senza
  installazione, con `688.bat` per avviarlo. È compilata da Linux con llvm-mingw.
- **Partite identiche fra Linux e Windows, numero per numero.** Stesso seme, stesso codice della missione rapida, stessi
  replay. Per riuscirci il gioco porta con sé le funzioni matematiche di glibc 2.41 (`sin`, `cos`, `exp`, `log`...),
  invece di usare quelle di Microsoft che differiscono nell'ultima cifra. Fissa anche l'ordine delle estrazioni
  casuali, che in C++ dipende dal compilatore. I casi di regressione danno le stesse impronte sotto Wine e su Linux.
- **Percorsi di Windows.** Il gioco scrive solo in `%APPDATA%\melchior688\` e `%LOCALAPPDATA%\melchior688\`. Accetta
  cartelle con spazi e lettere accentate, e cerca la copia del 1989 anche in `C:\GOG Games`, `C:\Games` e sugli altri
  dischi.
- **Il Classico in inglese anche col pacchetto distribuibile.** L'importatore ricava ora dai `.CLS` del 1989 anche le
  scritte inglesi dell'interfaccia del Classico (43 file in tutto): prima il pacchetto senza file EA mostrava quelle
  della traduzione («BACK ... MAX» invece di «REV ... FLANK»).
- **Sonarista: PROBSUB col DEMON.** Quando la classe riconosciuta è un sottomarino e il DEMON ne conta le pale, la
  classificazione sale a PROBSUB anche se la seconda ipotesi è una nave. Una prova leggeva un dato già distrutto e
  nascondeva il difetto; Windows l'ha fatto vedere.
- **Correzioni nelle prove.** Due prove cancellavano una cartella con un file ancora aperto: su Windows non si può.
- **Manuale:** il capitolo 13 ha la sezione «Linux e Windows» (§13.6), nelle due lingue.

## Novità della v0.4.0

- **Il gioco in inglese.** Si sceglie la lingua col tasto `L` nel menu (*Lingua / Language*), con `--lingua en` o con
  `lingua` in `~/.config/melchior688/preferenze.toml`; la scelta resta. Tutto è tradotto: interfaccia e stazioni,
  messaggi di bordo e rapporti del sonarista, radio, missioni (originali, libreria, rapide, prove della sandbox),
  briefing e debriefing, carriera, albo e statistiche, museo ed enciclopedia, editor, carte e crediti. In italiano il
  gioco non cambia.
- **Il Classico in inglese coi testi del 1989:** interfaccia, messaggi, briefing ed esiti originali. Il rilievo dà 0
  partite diverse su 110 in tutte e due le lingue.
- **Il manuale in inglese:** i quattro volumi tradotti per intero, con le tabelle generate dai dati, le schermate del
  gioco in inglese e i rimandi cliccabili, nel pacchetto in `manuale/en/`.
- **Correzioni trovate traducendo:** una trentina di errori di fatto e di testo nel manuale, nell'enciclopedia e nei
  dossier (elenco in `docs/31_traduzione_inglese.md`), più la cadenza del BQS-15 nel catalogo delle emissioni.

## Novità della v0.3.0

- **Importatore del gioco originale.** Il gioco ricava da solo i suoi dati da una copia del 1989 del giocatore,
  cartella o zip, con `--importa` o dalla schermata di importazione. Rifà i 41 file e controlla ognuno con lo SHA-256.
- **Sonarista e analizzatore.** Classificazione con la scala NONSUB, POSSUB, PROBSUB e CERTSUB. Su 85 partite i
  PROBSUB giusti passano dal 47% al 74%. LOFAR a raggi e analizzatore che legge senza frange.
- **BQS-8.** Le spazzate udibili contano nell'esposizione e compaiono nelle statistiche.
- **Traffico.** Pescherecci, BMRT e mercantili non finiscono più sopra isole e coste: 0 posizioni a terra su tutte le
  missioni e le scene.
- **Carta.** Le note d'epoca stanno in mare e dentro il foglio.
- **Correzioni e scenari.** Esc nel briefing torna al menu, una missione fallita non dà decorazioni all'unità. Nuova
  scena S9 e variante della I17 con uno Sturgeon sotto il pack.

## Pacchetti e requisiti

I pacchetti della v0.7.0 si scaricano dalla [pagina delle versioni](https://github.com/Indr1d-C0ld/688-Attack-Sub-Enhanced/releases):

| File | Sistema | Dimensione |
|---|---|---|
| `melchior688-anteprima-2026-12-31-linux-x86_64.tar.xz` | Linux x86-64 | 250 MB |
| `melchior688-anteprima-2026-12-31-windows-x86_64.zip` | Windows 10/11, 64 bit | 267 MB |

Non contengono file di Electronic Arts: **serve la propria copia DOS di *688 Attack Sub* (1989)**, in una cartella o in uno
zip. Al primo avvio il gioco la cerca da solo, o la fa scegliere, e ne ricava una volta per tutte font, palette, schermate,
missioni e musica dei titoli. In alternativa si [compila dai sorgenti](#compilare).

*Packages for Linux and Windows are on the [releases page](https://github.com/Indr1d-C0ld/688-Attack-Sub-Enhanced/releases). They contain no Electronic Arts files: you need your own
DOS copy of the 1989 game, which is imported on first start.*

### Linux

Si estrae l'archivio e si avvia `bin/melchior688`. Per giocare in inglese: tasto `L` nel menu, oppure
`bin/melchior688 --lingua en`.

Il pacchetto è autonomo: SDL3 e sndio sono in `lib/` (RPATH `$ORIGIN/../lib`), i dati e le missioni in `data/`, la
musica MT-32 in `data/mt32/`, il manuale in `manuale/`. Il gioco cerca tutto accanto al proprio eseguibile e non
scrive mai nella sua cartella. Le partite, la carriera e i replay vanno in `~/.local/share/melchior688/`, le
preferenze e i tasti in `~/.config/melchior688/`.

Requisiti: glibc 2.38 o più recente e libstdc++ con `GLIBCXX_3.4.31` (GCC 13 o più recente). Vanno bene, per
esempio, Debian 13, Ubuntu 24.04 e Fedora 39 o successive. Servono anche le librerie grafiche e audio del desktop:
X11 o Wayland, PulseAudio o PipeWire, ALSA.

### Windows

- Estrarre tutto lo zip, dove si vuole, anche in una cartella con spazi o lettere accentate. Non c'è niente da
  installare.
- Avviare `688.bat`, o `bin\melchior688.exe` con un doppio clic: si apre il menu. Gli eseguibili non sono firmati, quindi
  la prima volta SmartScreen può fermarli: «Ulteriori informazioni», poi «Esegui comunque».
- Il pacchetto distribuibile, preparato con `BASE=si`, non contiene file di Electronic Arts: al primo avvio il gioco cerca
  la copia DOS di *688 Attack Sub* (cartella utente, `C:\GOG Games`, `C:\Games`, `C:\DOSBox`, gli altri dischi) o la fa scegliere. Ne
  ricava font, palette, missioni e musica in `%APPDATA%\melchior688\originale\`. Da riga di comando:
  `bin\melchior688.exe --importa "C:\Giochi\688 attack sub"`; va bene anche lo zip.
- Lingua: tasto `L` nel menu, o `688.bat --lingua en`. Da `cmd` o PowerShell le opzioni vanno al gioco e i messaggi
  escono nella stessa console.
- Il gioco scrive solo in `%APPDATA%\melchior688\` (partite, carriera, replay, preferenze, tasti) e in
  `%LOCALAPPDATA%\melchior688\` (cache), mai nella cartella del pacchetto, che può stare anche in `C:\Program Files`.

Requisiti: Windows 10 versione 1903 o successiva, o Windows 11, a 64 bit, con i driver grafici aggiornati (Direct3D 11
o OpenGL). SDL3 e il runtime C++ (`libc++.dll`, `libunwind.dll`) sono nel pacchetto. Il resto, cioè la UCRT, è già in
Windows.

## Compilare

Il motore si compila senza installare nulla nel sistema (niente `sudo`):

- **Compilatore C++20**: GCC 14 (Debian 13) è quello usato; GCC 13 o più recente dovrebbe bastare.
- **CMake 3.31 e Ninja** nel venv Python del progetto:
  ```bash
  python3 -m venv tools/venv
  tools/venv/bin/pip install cmake==3.31.6 ninja==1.11.1.4
  ```
- **SDL3 3.2.10** dai pacchetti Debian, estratti in `tools/deps/sysroot` (non sono nel repository):
  ```bash
  mkdir -p tools/deps/deb && cd tools/deps/deb
  apt-get download libsdl3-0=3.2.10+ds-1 libsdl3-dev=3.2.10+ds-1 libsndio7.0
  for p in *.deb; do dpkg -x "$p" ../sysroot; done
  ```
  Con SDL3 3.2 installato nel sistema basta togliere `-DCMAKE_PREFIX_PATH` dalla configurazione.
- **Lua 5.4.7, toml++ 3.4.0, doctest 2.4.11 e ymfm** sono già in `engine/terzi/`.

Poi:

```bash
engine/costruisci.sh            # configura engine/build, compila e lancia le prove
engine/costruisci.sh --pulito   # da una cartella di build vuota
engine/build/melchior688 --menu
```

Le opzioni CMake del progetto:

| Opzione | Predefinita | Effetto |
|---|---|---|
| `M688_FINESTRA` | `ON` | La piattaforma SDL3 e l'eseguibile. Con `OFF` si compilano e si provano nucleo, grafica e missioni senza SDL. |
| `M688_RILASCIO` | `OFF` | Binari per il pacchetto. Niente percorsi del progetto compilati dentro (dati e missioni si cercano in `../data` accanto all'eseguibile), RPATH `$ORIGIN/../lib` come DT_RPATH, che vale anche per libsndio caricata da SDL3. |

### Il pacchetto di rilascio

```bash
cmake -S engine -B engine/build_pacchetto -G Ninja -DCMAKE_BUILD_TYPE=Release -DM688_RILASCIO=ON \
      -DCMAKE_PREFIX_PATH=$PWD/tools/deps/sysroot/usr
cmake --build engine/build_pacchetto -j6 --target melchior688 serie_sandbox serie_ab
tools/rilascio/pacchetto_linux.sh engine/build_pacchetto/melchior688            # data di oggi
tools/rilascio/verifica_pacchetto.sh rilascio/melchior688-anteprima-*.tar.xz      # verifica nell'isola
```

`pacchetto_linux.sh` controlla il RPATH, toglie i simboli di debug e verifica che il codice resti identico. Raccoglie
binari, librerie, dati, i quattro PDF del manuale e la musica MT-32, poi scrive `LICENZE/`
(`tools/pipeline/licenze.py`) e il `LEGGIMI.txt`. Con `BASE=si` fa il pacchetto senza i file dell'originale e senza
MT-32. `verifica_pacchetto.sh` lo estrae e lo fa girare in un namespace con la casa vuota, sotto un tracciatore dei
file aperti, che deve restituire un elenco vuoto.

### Per Windows (da Linux)

La toolchain non sta nel repository (oltre 1 GB). Si scarica in `tools/windows/`:
[llvm-mingw 20261117](https://github.com/mstorsjo/llvm-mingw/releases) (UCRT, per host Linux x86-64) e
[SDL3 3.2.10 per MinGW](https://github.com/libsdl-org/SDL/releases) (`SDL3-devel-3.2.10-mingw.tar.gz`).

```bash
tar -xf llvm-mingw-20261117-ucrt-ubuntu-22.04-x86_64.tar.xz -C tools/windows
mv tools/windows/llvm-mingw-20261117-ucrt-ubuntu-22.04-x86_64 tools/windows/llvm-mingw
mkdir -p tools/windows/sdl3 && tar -xzf SDL3-devel-3.2.10-mingw.tar.gz -C tools/windows/sdl3 --strip-components=1
cmake -S engine -B engine/build_win_rel -G Ninja -DCMAKE_TOOLCHAIN_FILE=$PWD/tools/windows/toolchain-mingw.cmake \
      -DCMAKE_BUILD_TYPE=Release -DM688_RILASCIO=ON
ninja -C engine/build_win_rel melchior688 serie_sandbox serie_ab
BASE=si tools/rilascio/pacchetto_windows.sh engine/build_win_rel/melchior688.exe
```

`pacchetto_windows.sh` è il gemello di quello Linux: stessi dati, stesso manuale, stesse licenze. In più controlla
con `llvm-objdump` che ogni eseguibile e DLL importi solo dal pacchetto o da Windows. Le prove girano sotto Wine
(`tools/windows/wine_688.sh`, `tools/windows/verifica_wine.sh`). I dettagli sono in
[`docs/32_windows.md`](docs/32_windows.md): cosa cambia nel codice, perché le partite restano identiche, cosa resta da
provare su un Windows vero. Le funzioni matematiche di glibc che la build compila sono già nel repository, in
`engine/terzi/glibc_libm/`.

## Avviare dalla build di sviluppo

```bash
engine/build/melchior688 --menu                                    # le schermate: menu, missioni, carriera
engine/build/melchior688 --missione SCENE1A                        # una missione del Classico, subito in mare
engine/build/melchior688 --missione SCENE5A --regola simulazione --briefing   # Enhanced, con la sala briefing
engine/build/melchior688 --sandbox --esperimento data/motore/esperimenti/burrasca.m688v --seme 1
```

I tasti sono in `data/motore/tasti_predefiniti.toml` e si cambiano in `~/.config/melchior688/tasti.toml`. In partita,
F1 apre la scheda del Museo e F11 l'elenco dei comandi; Alt+Invio passa allo schermo intero. Il manuale (volume 1) li spiega tutti.

## Struttura del repository

| Cartella | Contenuto |
|---|---|
| `engine/nucleo/` | Simulazione deterministica a passo fisso (1/30 s): geometria nautica, mondo e cinematica, fondali, acustica, sensori, armi, danni, meteo, IA, carriera. Non dipende né dalla grafica né da SDL. |
| `engine/grafica/` | Tela a 256 colori (640×480, 960×540 per le stazioni nuove), palette, sprite e modelli 3D delle navi, periscopio, carte, effetti. |
| `engine/missioni/` | Esecuzione delle missioni Lua in un ambiente isolato, regole del Classico (la semantica della VM del 1989), stazioni, contatti, radio. |
| `engine/piattaforma/` | Finestra e audio SDL3. |
| `engine/app/` | L'eseguibile `melchior688`: schermate, interfaccia delle stazioni, regia audio e musica. |
| `engine/strumenti/` | `serie_sandbox`, `serie_ab`, il rilievo delle missioni e altri strumenti a riga di comando. |
| `engine/test/` | La suite doctest. |
| `engine/importatore/` | L'importatore del gioco originale: formati MLB, LZW, EXEPACK e zip, SHA-1 e SHA-256, conversione degli scenari. Le ricette sono in `data/motore/importazione/`. |
| `engine/terzi/` | Lua, toml++, doctest, ymfm, geodesic (PROJ); in `glibc_libm/` le funzioni matematiche di glibc 2.41 per la build Windows (LGPL-2.1 o successiva). |
| `data/motore/` | I dati del gioco esportati dalla pipeline: classi, sprite, modelli, teatri, carte, testi, musica, enciclopedia, crediti. |
| `data/motore/lingua/en/` | Il catalogo dei testi inglesi: una riga «italiano, inglese, contesto» per ogni testo del gioco che non ha un campo inglese proprio. |
| `data/missioni/` | Le 22 missioni originali in Lua, la libreria delle nuove, le prove, l'API (`API.md`). |
| `data/teatri/`, `data/basi/`, `data/suoni/` | Batimetrie sorgenti, basi e fari, campioni sonori. |
| `docs/` | Analisi dell'originale, progetto di ogni sottosistema (`00_ROADMAP.md` e i capitoli numerati, fino a `32_windows.md` per la versione Windows), dossier di ricerca, sorgenti del manuale (`manuale_enhanced/`), regole della traduzione, crediti. |
| `tools/pipeline/` | Dai sorgenti ai dati del gioco: `esporta_motore.py`, carte d'epoca, toponimi, crediti e licenze. |
| `tools/navi/` | Il kit delle navi: modelli 3D, sprite, compartimenti. |
| `tools/manuale/`, `tools/pdf/` | Figure del manuale e impaginazione dei PDF (HTML con Node e markdown-it, poi `tools/pipeline/manuale_pdf.py`; caratteri Charis SIL in `tools/pdf/caratteri/`, licenza OFL). |
| `tools/lingua/` | Il catalogo dei testi (`catalogo.py --aggiorna`, `--controlla`) e il Classico in inglese coi testi del 1989 (`classico_en.py`). |
| `docs/traduzione_en/`, `docs/manuale_enhanced_en/` | Convenzioni e termini della traduzione inglese; il manuale inglese. |
| `tools/regressione/` | Casi, rilievo del Classico, suite, partite sandbox, verifica completa. |
| `tools/rilascio/` | Pacchetti Linux e Windows, verifica nell'isola, questa copia del repository (`esporta_repo.sh`). |
| `tools/windows/` | La build Windows: toolchain CMake per llvm-mingw, risorse e manifesto dell'eseguibile, prove sotto Wine. llvm-mingw, SDL3 e il prefisso di Wine non sono nel repository. |
| `tools/mt32/` | Resa dei brani con l'MT-32 emulato (Munt, LGPL), con le ROM dell'utente. Le ROM non sono mai nel repository. |
| `tools/re/` | Gli script dello studio dell'originale (archivi MLB, EXEPACK, VM delle missioni, testi, suoni). |
| `tools/taratura/`, `tools/libreria/`, `tools/lua/`, `tools/ymfm/`, ... | Tarature, prove della libreria, Lua e ymfm per gli strumenti. |

I dati di `data/motore/` si rigenerano con `tools/venv/bin/python -I tools/pipeline/esporta_motore.py .`. Una parte
viene da una copia del gioco originale, che non è nel repository e va messa in `original-game/`
(`docs/02_pipeline_dati.md`).

Restano fuori dal repository anche le trascrizioni dei testi del 1989, cioè manuale, appendici, addendum, briefing e
schede del sonar (`docs/originale/*_EN.txt`), e la traduzione completa dei testi originali (`docs/traduzione/`, di cui
restano il README e il glossario). Alcuni documenti e gli script che li leggono, come `tools/re/manuale_testi.py` e
`tools/re/protezione.py`, li citano: esistono solo nella copia di lavoro di chi ha il gioco originale. I testi tradotti
che il gioco usa sono in `data/`.

## Prove e regressione

- **Suite doctest** (`engine/build*/prove`): unità, dati esportati, missioni, IA, schermate.
- **Casi** (`tools/regressione/casi.sh`): otto partite deterministiche confrontate riga per riga con
  `tools/regressione/riferimento.txt`.
- **Rilievo del Classico** (`tools/regressione/rilievo_classico.sh`): le missioni originali devono restare identiche
  all'originale.
- **Scene della sandbox** (`tools/regressione/sandbox_scene.sh`): ogni scena di prova giocata fino in fondo.
- **Verifica completa** (`tools/regressione/verifica_completa.sh`): build pulita e tutte le prove qui sopra.
- **Verifica in parallelo** (`tools/regressione/verifica_parallela.sh`): le stesse prove nelle due lingue, divise in parti
  indipendenti; con `--riprendi` riparte da dove si era fermata.
- **Verifica in inglese** (`tools/regressione/verifica_lingue.sh`, dopo la completa): casi con le stesse impronte
  dell'italiano, rilievo del Classico, scene della sandbox, prove della lingua e controllo del catalogo dei testi.
- **Windows sotto Wine** (`tools/windows/verifica_wine_parallela.sh`, o `verifica_wine.sh` in fila): la suite, i casi e
  il rilievo con gli eseguibili Windows; le impronte dei casi devono essere le stesse di Linux.
- **Pacchetti** (`tools/rilascio/verifica_pacchetto.sh` per Linux, `verifica_pacchetto_windows.sh` per Windows sotto
  Wine): il pacchetto estratto, isolato, con la casa vuota; importazione, casi, schermate e serie.

Esito della verifica completa sul codice della v0.7.0 (30/12/2026): rilievo del Classico 0 su 110, suite 1514 casi e
3.382.546 controlli, 72 scene sandbox tutte con uscita 0. Una sola verifica, quella del tempo per disegnare un ritratto, ha
superato il limite sulla macchina carica; ripetuta da sola passa. In inglese: stesse impronte dei casi, rilievo 0 su 110, 72
scene con uscita 0, catalogo di 4591 testi senza voci mancanti.

I quattro pacchetti della v0.7.0 (privato e distribuibile, Linux e Windows) sono stati estratti e provati con la casa
vuota. Su Linux, nell'isola: 0 file aperti fuori dal pacchetto, casi identici, 19 schermate, serie S e A. Su Windows,
sotto Wine e con le sole DLL del pacchetto: casi identici a Linux in italiano e in inglese, tracce di replay identiche
byte per byte, nessun file del pacchetto modificato. I due distribuibili non contengono file del 1989 e ricavano 43 file su
43 dalla copia del giocatore. Sempre sotto Wine, la suite passa per intero (1512 casi, 3.382.463 controlli: due casi di rete
ci sono solo su Linux) e il rilievo dà 0 su 110 nelle due lingue.

## Manuale

Quattro volumi in PDF, nel pacchetto (cartella `manuale/`):

1. **Uso**: menu, stazioni, comandi, missioni, carriera, installazione su Linux e Windows (142 pagine).
2. **Riferimento tecnico**: sensori, acustica, armi, danni, IA, formati (438 pagine).
3. **Storia e unità**: la Guerra Fredda sotto il mare, le classi, gli episodi (301 pagine).
4. **Tattiche** (55 pagine).

In inglese, gli stessi quattro volumi in `manuale/en/`: *User* (142 pagine), *Reference* (446), *History* (304),
*Tactics* (55).

I sorgenti sono in `docs/manuale_enhanced/` e, in inglese, in `docs/manuale_enhanced_en/`; i PDF li impagina
`tools/pdf/` (`tools/pipeline/manuale_pdf.py --lingua en` per l'inglese).

## Crediti e licenze

- [`LICENZE/CREDITI.txt`](LICENZE/CREDITI.txt): tutti i crediti, nelle tre categorie: originale, nostro, terzi. Per
  ogni opera di terzi ci sono autore, licenza, fonte e cosa è stato cambiato. I sorgenti sono
  `data/motore/crediti.toml` e [`docs/CREDITI.md`](docs/CREDITI.md).
- [`LICENZE/`](LICENZE/): i testi delle licenze del codice di terzi (Lua, toml++, ymfm, SDL3, sndio) e dei caratteri
  del manuale (Charis, Liberation, JetBrains Mono, DejaVu). Per la versione Windows ci sono in più: le funzioni
  matematiche di glibc 2.41 (LGPL-2.1 o successiva, `engine/terzi/glibc_libm/COPYING.LIB`), LLVM libc++ e libunwind
  (Apache-2.0 con le eccezioni LLVM) e il runtime di mingw-w64.
- [`LICENZE/PROPRIETARI.txt`](LICENZE/PROPRIETARI.txt): i file ricavati dal gioco originale di Electronic Arts (1989).
  Sono per uso personale e non vanno ridistribuiti.
- Suoni e immagini di terzi sono ammessi solo con licenze CC0, pubblico dominio, CC BY o CC BY-SA (questi ultimi come
  file separati), mai NC.
- Le batimetrie vengono da EMODnet Bathymetry ed ETOPO, i toponimi da Natural Earth (pubblico dominio), il clima da ERA5 (Copernicus).
- Il codice del progetto è sotto licenza [GPL-3.0](LICENSE). La licenza non copre i file ricavati dal gioco originale
  (`LICENZE/PROPRIETARI.txt`), né le opere di terzi, che restano sotto le loro licenze.

*688 Attack Sub* è un marchio dei rispettivi proprietari. Questo è un progetto di appassionati, senza scopo di lucro,
non affiliato a Electronic Arts.
