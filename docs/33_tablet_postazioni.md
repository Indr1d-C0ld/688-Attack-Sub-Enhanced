# 33. Tablet e telefono come postazioni

Studio del 25/12/2026 per il punto 41 della roadmap.

**Scelte dell'utente (25/12/2026):** tablet Honor Pad 10 con MagicOS 10, app in Kotlin, lo Stato per il prototipo e poi il
Sonar. Ok a cominciare dalla tappa 1.

## 1. L'idea

Il gioco gira sul PC. Un tablet da 10" o lo smartphone Oukitel WP56 mostra **un'altra stazione del 688**, viva, e ci si
lavora col dito: il Sonar sul monitor e la Carta sul tablet accanto, oppure lo Stato sempre in vista sul telefono.

## 2. La proposta in breve

- **Il PC disegna, il dispositivo mostra.** Il gioco disegna la stazione due volte: quella dello schermo e quella del
  tablet. Manda i pixel, riceve i tocchi. La grafica è la stessa, punto per punto.
- **Rete di casa**, senza Internet e senza server in mezzo.
- **Il tocco diventa un clic**: passa dagli stessi comandi del mouse, già provati.
- **Si comincia dallo Stato**, che è leggero, e poi il Sonar.

## 3. Perché mandare l'immagine e non i dati

| | Mandare l'immagine | Mandare i dati |
|---|---|---|
| Aspetto | identico al PC | da ridisegnare nell'app |
| Lavoro | un'app sottile, valida per tutte le stazioni | ogni stazione portata su Android |
| Aggiornamenti | cambia il gioco, l'app resta quella | gioco e app sempre da allineare |
| Rete | più traffico, ma poco (§4) | pochissimo traffico |
| File del 1989 | restano sul PC | andrebbero anche sul tablet |

Le stazioni a 960×540 sono fatte di 256 colori con una palette: un byte per punto. Si comprimono molto bene.

## 4. Misure

SCENE5A, seme 7, dal secondo 300: quattro immagini a un secondo di distanza, compresse con zlib. Fra due immagini vicine
cambia di norma meno, quindi per il traffico sono stime prudenti. Il tempo di disegno è il minimo su 14 s, preso a macchina
molto carica (altri progetti in prova) e senza scheda grafica: a macchina libera non può che scendere.

| Stazione | Immagine intera | Solo le differenze | Punti che cambiano | Disegno sul PC |
|---|---|---|---|---|
| Sonar (F8) | 109 KB | 19 KB (massimo 51) | 3,3% | 1,0 ms |
| Carta (F6) | 108 KB | 3 KB | 0,1% | 4,6 ms |
| Periscopio (F5) | 85 KB | 37 KB | 11,7% | 24 ms |
| Manovra (F4) | 130 KB | 2 KB | sotto 0,1% | 3,3 ms |
| Radio (F2) | 100 KB | 3 KB | sotto 0,1% | 2,3 ms |
| Stato (F3) | 56 KB | 2 KB | sotto 0,1% | 6,9 ms |

- **La rete basta.** Il caso peggiore, il Periscopio a 30 immagini al secondo, sta attorno a 9 Mbit/s; il Sonar a 4,5.
- **Il disegno in più è piccolo**, tranne al Periscopio, che ridisegna il mare. Quello va lasciato per ultimo, a 10-15
  immagini al secondo e su un filo suo.
- **Da misurare col prototipo:** il ritardo fra il tocco e la risposta. Obiettivo: sotto 100 ms.

## 5. I dispositivi

| | WP56 | Honor Pad 10 |
|---|---|---|
| Schermo | 6,8", 2460×1080 | 12,1", 2560×1600 |
| Android | 15, secondo le schede in rete | 16, con MagicOS 10 |
| La tela | esattamente 2 volte (1920×1080), bande ai lati | 2 volte esatte, su tre quarti dello schermo, oppure 2,67 volte a tutta larghezza |
| Un punto della tela | 0,13 mm | 0,20 mm a 2 volte, 0,27 mm a tutta larghezza |
| Un tasto di circa 56×28 punti | circa 7 × 4 mm: piccolo | circa 11 × 6 mm, o 15 × 8 a tutta larghezza |

Sull'Honor Pad 10 la tela non sta un numero intero di volte nella larghezza. Le due viste si confrontano col prototipo: 2
volte esatte, oppure tutta larghezza, ingrandendo prima 3 volte esatte e poi riducendo, così i punti restano regolari.

Sul tablet si usa la stazione intera. Sul telefono i tasti sono piccoli per un dito, quindi serve una **lente**: due dita
ingrandiscono una parte della stazione a multipli interi, e un doppio tocco torna all'insieme.

## 6. Che cosa si tocca

| Stazione | Sul dispositivo |
|---|---|
| Stato | lente sui compartimenti, porte, squadre di riparazione, fogli; l'emersione resta in due tocchi |
| Sonar | rilevamento col dito sulla cascata, sfera e manopole trascinate, tasti |
| Carta | trascinare e ingrandire con due dita, righello, punti di rotta |
| Radio | traffico, antenne, scelta dell'emettitore; la guardia del trasmettitore resta in due tocchi |
| Manovra | cloche e telegrafo trascinati, manopole degli ordini |
| Periscopio | brandeggio col dito, ingrandimento, stadimetro |

Pausa, velocità del tempo e uscita restano solo al PC. La stazione Armi, l'Alfa e il Classico restano fuori: sono a 640×480.

## 7. Collegamento

1. Nelle preferenze del gioco si accende «Postazioni in rete», **spenta di partenza**.
2. L'app trova il PC da sola sulla rete locale; se non ci riesce, si scrive l'indirizzo.
3. Il PC mostra un codice di sei cifre, da scrivere una volta sull'app. Da lì il dispositivo è riconosciuto, e si può
   dimenticare dalle preferenze.
4. Sull'app si sceglie la stazione.

**Regole di sicurezza:** si accettano solo indirizzi della rete locale, pochi tentativi per codice, messaggi di misura
limitata e controllati uno per uno. Dal dispositivo arrivano solo tocchi e scelta della stazione, mai file o comandi del
sistema. Su Windows il firewall chiederà il permesso la prima volta.

**Se il dispositivo si stacca**, il gioco continua: la stazione resta al PC, un comando trascinato si lascia, e un avviso
compare fra i messaggi. L'app riprova da sola.

**Se PC e tablet mostrano la stessa stazione**, comandano entrambi e vale l'ultimo ordine.

## 8. Che cosa cambia nel gioco

- **Il punto difficile:** `InterfacciaMissione` conosce una sola stazione aperta (`stazione_`, un centinaio di
  confronti), con un solo mouse e un solo elenco di aree da toccare. Serve un «posto» per ogni schermo, con stazione,
  mouse, aree e trascinamenti suoi. È il lavoro più grande, e va fatto prima della rete.
- **I comandi remoti** entrano nel giro del gioco nello stesso punto di tastiera e mouse, mai da un altro filo: la
  simulazione resta deterministica e i replay validi.
- **La rete** sta su un filo a parte: se il dispositivo è lento si saltano immagini, il gioco non aspetta mai.
- **Senza dispositivi collegati** il gioco deve dare le stesse impronte di oggi, e il Classico 0 differenze su 110.

## 9. L'app: due strade

| | Kotlin, senza motore | C++20 e SDL3 |
|---|---|---|
| Direttiva dei progetti | eccezione, da approvare | rispettata |
| Strumenti | già installati | da scaricare NDK di Android e sorgenti di SDL3 |
| Quanto codice fa l'app | poco: mostra pixel, manda tocchi | lo stesso, più la parte nativa |

**Consiglio Kotlin**: la grafica la disegna comunque il gioco in C++20. Le poche schermate dell'app (ricerca del PC, codice,
scelta della stazione) seguono la stessa direttiva: 960×540, 256 colori, pixel art curata.

## 10. Le tappe

1. **I posti nel gioco.** Due stazioni vive insieme, provate senza rete. Verifica: impronte e Classico identici.
2. **Prototipo.** Lo Stato sull'emulatore Android, poi sul dispositivo vero: si misura il ritardo e si decide se
   continuare.
3. **Collegamento completo.** Ricerca, codice, riconnessione, preferenze, versione Windows.
4. **Le altre stazioni.** Sonar, Carta, Radio, Manovra; il Periscopio per ultimo.
5. **Rifiniture.** Lente per il telefono, vibrazione sugli allarmi, luce rossa di notte; APK firmato, manuale in due lingue.

Idee per dopo: la cuffia del sonar sul tablet, due dispositivi insieme, una seconda persona come operatore.

### Stato dei lavori

**Tappa 1, 26/12/2026: fatta e verificata** (1465 prove, Classico 0/110 e 144 partite sandbox con le stesse impronte). `AltroPosto` (`app/interfaccia_posti.cpp`) tiene ciò che è dello schermo:
stazione aperta, aree da toccare, puntatore, registro. Il foglio aperto, il sistema scelto e la lente sono della stazione, e
si vedono uguali su ogni schermo. Vale per lo Stato; il tasto F4 verso la Manovra, sull'altro schermo, per ora non fa niente.

Si prova senza finestra con `--altro-posto 3`, che accanto a `FILE.bmp` salva `FILE_posto.bmp`; nei tasti a tempo la riga
`secondi posto comando...` è per l'altro schermo. Prove: `test/prove_altro_posto.cpp`. Immagine:
`docs/bozze_960/posti/sonar_al_pc_stato_accanto.png`.

**Tappa 2, 26/12/2026: il prototipo funziona sull'emulatore; manca la prova sul tablet vero.**

- **Nel gioco**, `--postazioni` (spenta di partenza) apre la porta 6880 (`app/rete_postazioni`, un filo suo). Indirizzo e codice
  stanno nel titolo della finestra. `tools/gioca_con_tablet.sh` avvia la versione in prova.
- **L'app** è in `android/` (Kotlin, nessuna libreria): pagina con tastiera propria, stazione a tutto schermo o a multipli
  esatti, menu col gesto «indietro», misure a vista, ripresa da sola se la rete cade.
- **Regole di sicurezza già dentro:** solo indirizzi privati, codice di sei cifre nuovo a ogni partenza, cinque sbagli e il codice
  cambia con mezzo minuto d'attesa, messaggi di 64 byte al massimo e controllati. Il traffico non è cifrato: va bene in casa.
- **Misure**, col PC a carico 65 su 24 processori (altri progetti in lavoro): gioco e rete interna 80 ms di mediana dal tocco
  all'immagine; con l'emulatore, che disegna senza scheda grafica, 245 ms. Non sono i numeri del tablet: l'obiettivo dei
  100 ms si giudica lì, a macchina libera. Traffico dello Stato: 10-60 KB/s.
- **Prove:** `test/prove_rete_postazioni.cpp`, le prove JVM dell'app, `android/prove/collega.py` (il giro intero).
- **Resta per la tappa 3:** la voce nelle preferenze, la ricerca del PC, il codice da scrivere una volta sola, Windows (il codice
  c'è, non è compilato né provato). Alla prima pubblicazione `android/` va aggiunta all'esportazione del repo.

## 11. Decisioni

1. **App:** Kotlin (deciso).
2. **Stazioni:** lo Stato per il prototipo, poi il Sonar (deciso).
3. **Dispositivi insieme:** il gioco non mette un limite al numero dei posti; si prova con uno.
4. **Da confermare:** la versione di Android del WP56 (Impostazioni → Informazioni sul telefono).

Fonti: [GSMArena](https://m.gsmarena.com/oukitel_wp56_5g-14187.php),
[Oukitel](https://oukitel.com/pages/oukitel-wp56-specs),
[Honor Pad 10](https://nanoreview.net/en/tablet/honor-pad-10). Le misure in millimetri sono calcolate da diagonale e punti.
