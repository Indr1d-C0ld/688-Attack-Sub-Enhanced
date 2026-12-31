# 2. Il battello e le stazioni

Il comandante non tocca le leve: dà ordini. Ogni tasto, ogni clic su un pulsante della consolle diventa un ordine
all'equipaggio, che risponde («Timone 15 a dritta, Comandante») o spiega perché non può («Troppo veloci per alzare il
periscopio»). Gli ordini restano nello storico della partita: da lì nascono il replay, il debriefing e la ripresa
da un istante qualsiasi (cap. 10).

## 2.1 I due battelli

| | **688** (classe Los Angeles, Flight I) | **Alfa** (Progetto 705 «Lira») |
|---|---|---|
| Marina | US Navy | Marina sovietica (VMF) |
| Lunghezza, larghezza | 110,3 m, 10,1 m | 81,4 m, 9,5 m |
| Velocità massima | 32 nodi | 41 nodi |
| Quota di collaudo | 290 m | 400 m |
| Quota di collasso | 435 m (STIMA) | 600 m (STIMA) |
| Diametro di virata a barra tutta | 5,1 lunghezze (561 m) | 3,3 lunghezze |
| Inizio della cavitazione in superficie | circa 5 nodi | circa 4 nodi |
| Tubi | 4 da 533 mm, più 2 lanciatori di esche | 6 da 533 mm: 5 per le armi, il sesto per le esche |
| Armi in rastrelliera | 21 | 13 |
| Ricarica di un tubo | 300 s, a mano col carrello (STIMA) | 75 s, caricatore automatico (STIMA) |
| Equipaggio | 129 | 31 |
| Unità di misura delle stazioni | piedi e nodi | metri e nodi (uzly) |

**Il 688** è un battello da caccia silenzioso: sotto gli 8 nodi è difficile da sentire, sopra diventa rumoroso in
fretta. Ha la sfera sonar BQQ-5, l'antenna rimorchiata, due periscopi e un equipaggio numeroso che fa a mano molte cose:
la ricarica dei tubi, per esempio, è lenta.

**L'Alfa** è il contrario: scafo in titanio, reattore a metallo liquido, il più veloce e il più agile dei sottomarini
della Guerra Fredda. Bastavano 31 uomini perché quasi tutto era automatico: il governo (Boksit), l'assetto (Tan), il
tiro (Akkord), la ricarica dei tubi. Ad alta velocità però si sente da lontano.

La cavitazione è il limite più importante: quando l'elica gira oltre una certa velocità si formano bolle che
scoppiano, e il battello si sente a grande distanza. Il limite sale con la quota: a 100 m è circa tre volte quello
in superficie, quindi più in profondo si può andare più veloci senza cavitare. Sulla consolle del 688 la spia CAV si accende quando succede.

## 2.2 La Centrale e le altre stazioni

![Centrale del 688](../figure/centrale_688.png)

*La Centrale del 688: in alto a sinistra il quadro degli allagamenti (FLOOD CONTROL), poi il governo (SHIP CONTROL,
BALLAST CONTROL) coi due timonieri e l'ESM; al centro i due periscopi (TYPE 2, TYPE 18) e il tavolo di carteggio; a
destra la direzione del tiro Mk 81 con i suoi radar, il WCP e il ripetitore del sonar.*

![Centrale dell'Alfa](../figure/centrale_alfa.png)

*La Centrale dell'Alfa: i posti a ferro di cavallo attorno al periscopio Signal, con Boksit, Ritm, Molnija, il
televisore TV-1, Sozh, Okean, Sargan e Akkord.*

La **Centrale** (F9) è la vista d'insieme. Sotto l'illustrazione della sala c'è lo stato rapido: quota, rotta,
velocità, contatti (e quanti hanno una posizione), armi in acqua, sistemi guasti, integrità dello scafo, bersaglio. Un
clic su un posto della sala (una consolle, un periscopio, il tavolo di carteggio) apre la stazione corrispondente.
L'illustrazione è generata con PixelLab; le targhette, le spie che lampeggiano, i pennelli dei radar e gli schermi li
disegna il gioco. Di notte la sala del 688 prende la luce rossa e quella dell'Alfa si attenua, più scura e fredda;
spie e schermi restano accesi.

![Centrale del 688 di notte](../figure/centrale_688_notte.png)

*La Centrale del 688 di notte, con la luce rossa.*

La sala disegnata dal codice delle versioni precedenti resta disponibile con `--grafica-procedurale`, o con
`grafica = "procedurale"` nelle preferenze (sotto); vale anche per i ritratti dei comandanti (cap. 10).

Nel classico la Centrale ferma il tempo, come il CONN dell'originale. Nell'Enhanced no: per fermare il tempo c'è la
pausa (§2.7).

Le stazioni si raggiungono da qualunque punto con i tasti funzione:

| Tasto | Stazione | Cosa si fa | Capitolo |
|---|---|---|---|
| F2 | Radio | messaggi, telescrivente, antenne, ESM | 4 |
| F3 | Stato | quadro danni, spaccato del battello | 7 |
| F4 | Manovra | timone, telegrafo, quota, casse | 2 |
| F5 | Periscopio | i periscopi, lo stadimetro | 4 |
| F6 | Navigazione | la carta, i punti di rotta, la TMA | 5 |
| F7 | Armi | tubi, impostazioni, lancio, guida via filo | 6 |
| F8 | Sonar | cascate, LOFAR, tracker, cuffia | 3 |
| F9 | Centrale | vista d'insieme | 2 |

Nell'Enhanced ogni stazione ha la sua consolle nella parte bassa dello schermo e la vista esterna sopra; la barra dei
messaggi è sempre in fondo. Sonar, Carta, Periscopio, Manovra, Radio e Stato sono a 960×540 su tutti e due i battelli, e lì la
consolle prende tutto lo schermo.

**Le consolle dell'Alfa** non sono quelle del 688 ridipinte. Hanno smalto crema e verde chiaro, targhette rosse, quadranti bianchi
con la lancetta nera, lampade a scarica arancioni per le cifre e tasti che si accendono: verde quando la funzione è attiva,
ambra per un avviso, rosso per un pericolo. Ogni posto porta il nome del suo sistema: Okean il sonar, Sozh la carta, Signal il
periscopio, Boksit la manovra, Molnija e Bukhta la radio, Ritm lo stato. I nomi dei sistemi sono veri; la disposizione degli
strumenti è una nostra ricostruzione (**STIMA**), perché fotografie complete di quei posti non ne abbiamo trovate.

Le scritte dell'Alfa sono nella lingua del gioco, in caratteri latini a stampino nello stile delle targhette sovietiche.
Restano in russo traslitterato alle Armi: ORUZHIE V VODE e TORPEDNYE APPARATY. `--consolle no` riporta alle consolle di
prima, a 640×480.

## 2.3 Le luci di bordo

La luce della sala cambia i colori delle consolle, come a bordo:

- **bianca** di giorno;
- **rossa** di notte sul 688, per non perdere l'adattamento al buio prima di andare al periscopio. Si accende da sola
  quando fuori è notte;
- **blu** in sala sonar sul 688, sempre: gli operatori guardano gli schermi in penombra.

Sull'Alfa la luce resta bianca. Lampade, spie e schermi a fosforo restano accesi nei loro colori sotto qualunque luce.

![Pannelli del 688 in luce rossa](../figure/pannelli_688_rossa.png)

*I pannelli del 688 in luce rossa notturna (tavola del kit grafico).*

## 2.4 Manovra (F4)

![Manovra del 688](../figure/manovra_688.png)

*La stazione Manovra del 688, a 960×540: a sinistra il quadro delle casse, al centro il governo coi quadranti e le due
cloche, a destra lo schermo e il telegrafo di macchina. Si scende accostando a dritta con 15° di barra.*

I comandi di manovra valgono **da qualunque stazione**, così si può governare mentre si guarda il sonar o la carta.

**Timone** (tastierino 4 e 6, 5 al centro). Nell'Enhanced ogni pressione sposta la barra di 5°, fino a 35°. Il
battello accosta secondo la sua dinamica: con la barra tutta il 688 descrive un cerchio di circa 560 m e perde un
terzo della velocità. Toccare il timone disinserisce il pilota automatico.

**Telegrafo** (`+` e `-`). Nove posizioni: indietro tutta, indietro 2/3, indietro 1/3, stop, avanti 1/3, avanti 2/3,
avanti standard, avanti tutta, massima forza. La turbina insegue i giri ordinati in una ventina di secondi; il 688 passa da
fermo a 20 nodi in poco meno di due minuti.

**Quota** (tastierino 8 e 2, 0 per tenerla). Ogni pressione cambia la quota ordinata di 15 m. Il timoniere ci arriva
con un angolo di immersione fino a 15°, come prescrive la dottrina. Attenzione: i timoni orizzontali governano solo se il
battello si muove. A battello fermo non tengono la quota, e un battello appesantito dall'acqua affonda.

**Quote rapide:**
- Ctrl+P quota periscopica;
- Ctrl+1 150 piedi (45,7 m), la quota di sicurezza sotto le chiglie delle navi.

**Da fermo non si sale.** Sotto i 3 nodi i piani non portano su, e il timoniere lo dice quando si dà Ctrl+P. Il telegrafo
va prima avanti, e il battello accelera piano: da fermo, dopo 4 minuti, una pressione di `+` dà 1,4 nodi e due ne danno
5,1. Quando la quota è raggiunta si accende la spia PERISC. I passi per alzare il periscopio sono al §4.1.

**La quota** (Enhanced) è quella della chiglia, come sul 688 vero: a quota periscopica si legge circa
60 piedi (18,3 m), perché la chiglia sta una dozzina di metri sotto le teste dei periscopi. Risalendo da 60 m il numero
scende senza scalini fino a lì. Più su, verso la superficie, scende col pescaggio.

**Pilota automatico** (`.`): segue i punti di rotta della carta (cap. 5) uno dopo l'altro.

**La consolle della Manovra** (688, Enhanced) è disegnata a **960×540** e si governa anche col mouse. Ogni strumento segna lo
stato vero del battello e, dove si può, lo comanda:
- **il soffiaggio d'emergenza**: le due leve rosse e il manometro dell'aria nelle bombole;
- **il sinottico delle casse**: l'acqua nelle casse principali di prua e di poppa, gli sfoghi (verdi chiusi, rossi aperti),
  l'acqua e il fuoco nei tre compartimenti, le pompe. Sotto, l'assetto: quante tonnellate il battello pesa oltre il neutro;
- **le aperture dello scafo**: una spia per portello, verde chiusa e rossa aperta. SCAFO CHIUSO in verde vuol dire che ci si può
  immergere. I tubi si aprono quando l'arma è armata, gli alberi quando escono;
- **gli avvisi**: allagamento, incendio, timone, piani, aria, pompe, propulsione, e SCHIERA quando l'antenna rimorchiata tocca il
  fondo, è danneggiata o è persa. In alto, tre spie: il pilota automatico, la quota periscopica, l'elica che cavita;
- **la velocità**: il cuneo arancione è quella ordinata, il settore rosso quella da cui l'elica cavita a questa quota;
- **la girobussola**: la rosa gira attorno al battello, la prua è in alto. Il cuneo arancione è la rotta ordinata, l'arco azzurro
  dice dove sarà la prua fra 30 secondi;
- **la quota**, in metri e in piedi: il cuneo è quella ordinata, il rosso comincia alla quota di collaudo, il marrone è il fondo
  dell'ultimo sondaggio, il segno azzurro lo strato;
- **l'assetto, i piani e il timone**, lo sbandamento e la velocità verticale. Il cuneo arancione è la barra ordinata;
- **le cloche**: la destra gira col timone, la sinistra va avanti e indietro coi piani;
- **il telegrafo**: la leva è l'ordine, il cuneo rosso la risposta delle macchine. La luce della campana lampeggia finché i giri non
  ci arrivano. Se le macchine in avaria rifiutano l'ordine, la leva torna dov'era;
- **lo schermo**, con cinque fogli (Tab): PROFILO, la quota degli ultimi minuti col fondo e lo strato; ORDINI, l'ordinato e
  l'effettivo; CASSE; ELICA, quanto si può correre a ogni quota senza cavitare; DIARIO, gli ultimi ordini di governo.

| Dove | Clic | Rotella |
|---|---|---|
| bussola | accosta per quella rotta | la rotta ordinata, 1° (Maiusc 10°) |
| quadrante della velocità | i giri per quei nodi | 1 nodo (Maiusc 5) |
| quadrante della quota | va a quella quota, a passi di 5 m | 5 m (Maiusc 25) |
| indicatore del timone | quei gradi di barra, a passi di 5° | 5° di barra |
| telegrafo | quella campana; anche i tasti da 1 (indietro tutta) a 9 (massima), 4 è lo stop | una campana |
| manopole ROTTA, QUOTA, ANGOLO MAX | a destra 5 in più, a sinistra 5 in meno | girano la manopola |
| cloche destra | trascinata in tondo dà la barra; un tocco a destra o a sinistra dà 5°, sul mozzo la rimette al centro | 5° di barra |
| cloche sinistra | trascinata in su abbassa la prua, in giù la alza; lasciandola il battello tiene la quota dov'è | 15 m |
| leve rosse | **tirate in giù** soffiano tutte le casse; un clic solo non fa niente | |
| scala dell'assetto | ordina quelle tonnellate | |
| schermo | le linguette | cambia foglio |

L'ordine di una manopola o della rotella parte quando la mano si ferma. L'**angolo massimo** (`[` e `]`, da 5° a 30°) vale per
l'ordine di quota in corso e per quelli dopo: 15° è la dottrina, 5° è una discesa silenziosa, 30° un'emergenza. Il tasto SCANDAGLIO dà
un colpo solo di ecoscandaglio, che si sente anche fuori (§5.5).

![Gli ordini](../figure/manovra_688_ordini.png)

*Una rotta toccata sulla bussola e il foglio degli ordini. Col puntatore su uno strumento la striscia in basso, a destra, dice che cosa
ordinerebbe un clic.*

![La Manovra di notte](../figure/manovra_688_notte.png)

*Di notte la consolle è in luce rossa. Le macchine accelerano da avanti 2/3 a tutta: l'elica gira già per 20 nodi mentre il battello
ne fa 5, e cavita.*

Nel classico la stazione resta a 640×480, com'era. Quella dell'Alfa è al §2.6.

## 2.5 Le emergenze

**Emersione d'emergenza** (Ctrl+E, o le leve rosse della Manovra tirate in giù; EMER BLOW sul pannello a 640×480). L'aria ad alta pressione svuota le casse principali
e il battello sale in modo incontrollabile fino alla superficie, con la prua alzata al massimo (30° nell'Enhanced).
È rumorosissima e difficile da fermare. Serve quando l'acqua entra più in fretta di quanto le pompe la tolgano.

![Il soffiaggio d'emergenza](../figure/manovra_688_emergenza.png)

*Le leve tirate a 200 m, mezzo minuto dopo: l'aria delle bombole è già a metà, le casse cominciano a vuotarsi e si sale oltre il fondo
scala, con la prua a 30° in su. SFOGHI è acceso: c'è aria nelle casse.*

**Tornare sotto** (Ctrl+G, solo Enhanced). Dopo un soffiaggio le casse sono piene d'aria e il battello resta in superficie qualunque
quota gli si ordini. Ctrl+G, o il tasto SFOGHI, apre gli sfoghi: in una quindicina di secondi l'aria esce, rientra l'acqua e ci si può
immergere. Aperti durante la risalita, la fermano.

**L'assetto a mano** (Ctrl+K e Ctrl+J, solo Enhanced). Imbarcano o espellono mezzo metro cubo d'acqua nelle casse d'assetto: più
pesanti si tiene la quota da fermi quando qualcosa spinge su, più leggeri si compensa l'acqua entrata da una falla piccola. Più si è
profondi, più le pompe espellono piano: a 100 m a metà portata, oltre i 200 m mezzo metro cubo in quattro minuti.

**Immersione d'emergenza** (Ctrl+D, solo Enhanced). Avanti tutta e piani a scendere, verso una quota di sicurezza
calcolata dall'equipaggio:
- almeno 45,7 m (150 piedi);
- più in basso se ci sono navi entro 5 km: la cima della vela deve passare sotto la chiglia più profonda, con 10 m di
  margine;
- mai oltre la quota massima del battello meno 10 m, né a meno di 15 m dal fondo.
Serve quando si è sorpresi in superficie o a quota periscopica da una nave che si avvicina.

**Posarsi sul fondo** (Ctrl+F, solo Enhanced). Il battello rallenta a circa 3 nodi, scende piano verso il fondo, ferma
le macchine 3 m prima della quota d'arrivo (il fondo meno 1 m), quindi a circa 4 m dal fondo, e si adagia, un po'
appesantito per restare giù. Fermo e senza elica fa pochissimo rumore, e il
sonar attivo nemico fatica a separarne l'eco da quella del fondo. Il MAD degli aerei però lo trova ancora.
L'equipaggio rifiuta l'ordine, e spiega perché, in questi casi:
- con l'antenna rimorchiata filata (la «schiera»);
- se il fondo è oltre la quota di collaudo;
- se il fondo ha una pendenza oltre 5°.
Un ordine di macchina o di quota fa ripartire il battello: le casse si scaricano e si torna su.
**Il fondo non è uguale dappertutto** (solo Enhanced). Il tipo dipende dal teatro e dalla profondità:
- **fango:** dopo un minuto posato comincia a trattenere lo scafo, del tutto in 10 minuti. Ripartendo da fermi si resta
  attaccati fino a 3 minuti; le macchine avanti accorciano l'attesa («Il fango ci trattiene sul fondo»);
- **roccia:** strisciare posati oltre mezzo nodo rischia il timone o la cupola del sonar, e graffia lo scafo («Lo scafo
  striscia sulle rocce»);
- **le prese a mare:** dopo mezz'ora sul fango possono intasarsi. Il raffreddamento va in avaria e la propulsione
  scende a metà («Prese a mare intasate dal fango»). È il motivo per cui i nucleari evitano di posarsi.

Le stesse regole valgono per l'IA. I dettagli sono nel volume 2, capitolo B2.

**Silenzio a bordo** (Ctrl+S, solo Enhanced). L'equipaggio lavora piano: per ora riguarda le ricariche dei tubi, che
durano il doppio ma non fanno rumore (cap. 6).

## 2.6 Il governo dell'Alfa

![Manovra dell'Alfa](../figure/manovra_alfa.png)

*La Manovra dell'Alfa, a 960×540, col programma inserito: a sinistra la velocità e il telegrafo, al centro i due canali di
Boksit, ROTTA e PROFONDITÀ, con la leva unica, a destra il pannello ПОКС col battello e le sue aperture.*

Sull'Alfa il governo è automatico, come era davvero: un uomo solo, una leva sola. I comandi di §2.4 valgono anche qui; in
più ci sono questi sistemi (solo nell'Enhanced).

**Boksit**, il sistema di governo. Rotta e profondità sono due canali gemelli: ognuno ha il quadrante bianco, il contatore a
rulli ORDINATA con la sua manopola e tre tasti per il modo:
- **MANUALE**: governi tu con la leva. Passando a manuale il timone va al centro, o i piani in piano;
- **AUTOMATICO**: Boksit tiene la rotta o la quota ordinata. Passando ad automatico tiene quelle di adesso;
- **PROGRAMMA**: una sequenza di tappe, i punti di rotta della carta. A ogni tappa Boksit accosta, cambia quota e
  regola la velocità da solo. Le lampade TAPPE, da 1 a 9, dicono a che punto è.

Il modo segue la mano: dare barra o angolo passa a manuale, chiedere una rotta o una quota passa ad automatico. Ctrl+B cambia
il modo della rotta, Ctrl+U quello della profondità. Ctrl+T carica nel programma i punti di rotta della carta, fino a nove, con
la quota e la velocità di quel momento. Toccare il timone lascia il programma.

**La leva unica** governa tutti e due gli assi: in avanti si scende, indietro si sale, di lato si accosta. Una molla la
riporta al centro: lasciandola, il timone torna a zero e il battello tiene la quota dov'è. Un tocco vale un passo, 5° di
barra o 15 m; un tocco sul mozzo mette il timone al centro.

**Gli altri strumenti:**
- **la velocità**: il quadrante è rosso dalla velocità a cui l'elica cavita, il cuneo arancione è l'ordine. Sotto, i nove tasti
  del telegrafo, la scala MACCHINE e le cifre dell'ordine in nodi, dei giri e di CAVITA DA, i nodi da cui a questa quota si fa
  rumore;
- **la profondità**: collaudo a 400 m, scala fino a 600;
- **il governo**: piani di prua e di poppa, timone, i pendoli SBANDAMENTO e ASSETTO, VIRATA in gradi al minuto e RATEO in metri
  al minuto. La manopola ANGOLO è l'angolo massimo di §2.4;
- **le lampade** PROGRAMMA, PERISC. (si è a quota periscopica) e CAVITA, e le cifre con la forza del mare e il fondo;
- **il ripetitore di manovra**, coi cinque fogli del 688: PROFILO, ORDINI, CASSE, ELICA, DIARIO.

| Dove | Clic | Rotella |
|---|---|---|
| quadrante della velocità, ROTTA, PROFONDITÀ | ordina quel valore | un passo |
| contatori ORDINATA, manopola ANGOLO | a destra di più, a sinistra di meno | girano la manopola |
| telegrafo | quella campana, da 1 a 9 | una campana |
| leva unica | si trascina; un tocco vale un passo | |
| BARRA SX, CENTRO, BARRA DR, SALI, SCENDI, TIENI QUI | l'ordine scritto sul tasto | |
| Q. PERISC., Q. MEDIA | quota periscopica; 46 m, la quota di sicurezza | |
| scala dell'assetto | ordina quelle tonnellate | |
| ripetitore | le linguette | cambia foglio |

**ПОКС (POKS)**, il pannello delle casse:
- **SOFFIA**, l'esaurimento d'emergenza, come Ctrl+E. Il pulsante sta sotto un coperchio a strisce: il primo clic lo alza per
  quattro secondi, il secondo soffia tutte le casse;
- **SFOGHI** (Ctrl+G): apre gli sfoghi, l'aria esce dalle casse e rientra l'acqua. Ferma una risalita dopo un soffiaggio;
- **IMBARCA ed ESPELLI** (Ctrl+K e Ctrl+J, §2.5): mezzo metro cubo nelle casse d'assetto. Col Tan acceso non rispondono, e sul
  tasto c'è scritto FA IL TAN;
- **il battello in sezione**, coi sei compartimenti, e dodici lampade per le aperture: i sei tubi, gli sfoghi di prua e di poppa,
  il Signal, l'antenna, il radar, la capsula. Verde chiusa, rossa aperta;
- **gli strumenti** FALLE T, l'acqua entrata; ASSETTO T, le tonnellate oltre il neutro; ARIA BAR, la pressione delle bombole;
- **le otto finestrelle rosse**: ALLAGAM., INCENDIO, TIMONE, PIANI, ARIA, POMPE, PROPULS., CASSE;
- **gli altri tasti**: POSATI, SCANDAGLIO, SIGNAL, ANTENNA, RADAR, SILENZIO, IMMERSIONE, REGISTRO.

**Tan**, l'assetto automatico (Ctrl+N, tasto TAN). Acceso, tiene il battello neutro: compensa il peso delle armi
lanciate e delle mine posate, la compressione dello scafo con la quota e l'acqua delle falle piccole, finché le casse
d'assetto ce la fanno. Si spegne da solo se le pompe scendono sotto metà efficienza. Spento, l'assetto si regola a
mano.

![Il soffiaggio sull'Alfa](../figure/manovra_alfa_casse.png)

*Dopo l'emersione d'emergenza, col foglio CASSE sul ripetitore.*

**Akkord**, la direzione del tiro (alla stazione Armi):

![Armi dell'Alfa](../figure/armi_alfa.png)

*Le Armi dell'Alfa: Akkord con i tre bersagli (CEL 1-3) e il pulsante ЦУ (TSU, designazione), Sargan coi sei tubi.
Sopra, i ripetitori: le armi in acqua e i tubi col carico.*

- tiene fino a **tre bersagli**. Ctrl+A (o ЦУ) mette il bersaglio corrente nel primo posto libero, altrimenti al
  posto di quello designato da più tempo. Ctrl+5, Ctrl+6 e Ctrl+7 (o i pulsanti CEL) scelgono quale va al lancio. Un
  contatto perso libera il suo posto;
- **l'avaria di Akkord blocca tutte le armi**, com'era davvero: se la direzione del tiro scende sotto metà efficienza
  per i danni, non si arma, non si lancia e non si cambiano le impostazioni. Restano la guida via filo dei siluri già
  in acqua (Z, X, 8, 9, C, D, Y e DIRECT) e la ricarica dei tubi, che è meccanica. Quando le riparazioni la riportano
  su, le armi tornano.

## 2.7 Il tempo

- **Pausa** (P): ferma tutto. Nell'Enhanced la Centrale non ferma il tempo, la pausa sì.
- **Compressione** (Pag Su e Pag Giù): raddoppia o dimezza la velocità del tempo, da 1× a 64×. Oltre 8× l'audio di
  bordo tace, e riprende quando si rallenta.
- **La compressione torna a 1× da sola** (Enhanced) a ogni evento che chiede l'attenzione del comandante: una
  scoperta, un lancio nemico, un colpo, un avvistamento, un danno, un ping subito, un aereo in sorvolo, una salva
  d'artiglieria, e ogni messaggio critico.
- In missione F1 apre la scheda dell'enciclopedia pertinente (l'arma del tubo scelto, il periscopio, il bersaglio o
  il proprio battello) a tempo fermo.

## 2.8 I messaggi di bordo

Nell'originale i messaggi dell'equipaggio scorrevano nella barra in basso e si perdevano. Nell'Enhanced:

- i messaggi entrano in una coda e ognuno resta sullo schermo da 2,5 a 7 secondi, secondo la lunghezza. La coda
  tiene al più sei messaggi: oltre, i normali più vecchi saltano (restano nel registro), e un messaggio ripetuto di
  fila si scarta;
- gli avvisi critici passano davanti agli altri e interrompono un messaggio normale già letto;
- i messaggi lunghi vanno a capo su due righe invece di tagliarsi;
- **Ctrl+L** apre da qualunque stazione il registro di tutti i messaggi della missione, con l'ora di missione e i
  critici in giallo.

Nel classico resta l'ultimo messaggio, come nell'originale.

## 2.9 I tasti

Tabella dei tasti predefiniti, raggruppati per uso. Il riferimento completo, comando per comando, schermata per
schermata e stazione per stazione, è nell'appendice A.

| Uso | Tasti |
|---|---|
| Stazioni | F2 Radio, F3 Stato, F4 Manovra, F5 Periscopio, F6 Navigazione, F7 Armi, F8 Sonar, F9 Centrale |
| Timone | tastierino 4 e 6 (scatto di 5°), 5 al centro |
| Quota | tastierino 8 e 2 (15 m), 0 tiene la quota; Ctrl+P periscopica, Ctrl+1 150 piedi |
| Telegrafo | `+` e `-` |
| Pilota automatico | `.` |
| Emergenze | Ctrl+E emersione, Ctrl+D immersione, Ctrl+F posarsi, Ctrl+S silenzio a bordo |
| Periscopio, antenna e radar | U periscopio, N antenna, H stadimetro, Ctrl+R radar, Ctrl+M BQS-15 (688) |
| Armi | R, A, M tubi 1, 5, 7; L lancio; G bersaglio; S siluro successivo; Z X Y guida via filo |
| Alfa | Ctrl+B, Ctrl+U, Ctrl+T Boksit; Ctrl+N Tan; Ctrl+G sfoga; Ctrl+K, Ctrl+J compensa; Ctrl+A, Ctrl+5-7 Akkord |
| Carta | Ctrl+O punti nave (navigazione realistica), Ctrl+H quadro del fondale, Ctrl+I DIRECT, Ctrl+X pulisce il lucido |
| Tempo | P pausa, Pag Su e Pag Giù compressione |
| Suoni del classico | Ctrl+Q muto, Ctrl+N senza campioni (come nel 1989) |
| Varie | Ctrl+L registro dei messaggi, Ctrl+W intercettazione (allarme siluro), F1 enciclopedia, F10 uscita a schermo (nitida, sharp, sharp col CRT), Alt+Invio schermo intero o finestra, F12 istantanea, Esc esce |

**Tasti personalizzati.** Tutti i comandi si possono spostare su altri tasti:

1. `melchior688 --scrivi-tasti tasti.toml` scrive il file con tutti i comandi, i tasti predefiniti e una riga di
   spiegazione per ciascuno;
2. si modifica il file: un tasto o un elenco di tasti per comando, `""` per toglierlo; i nomi sono lettere e cifre,
   F1-F12, `Tastierino 0`-`9`, Su, Giu, Pag Su, Invio, Esc, Tab, Spazio, con `Ctrl+` davanti; `Alt+` vale solo con Invio; `Maiusc+` vale per i
   tasti che non sono lettere (le lettere con Maiusc arrivano come lettere semplici);
3. lo si copia in `~/.config/melchior688/tasti.toml`, oppure lo si passa con `--tasti tasti.toml`.

**Preferenze.** Accanto ai tasti, `~/.config/melchior688/preferenze.toml` tiene le scelte che restano fra una partita e
l'altra. Il gioco lo scrive da solo quando una cambia. Fra le altre, la persistenza del fosforo del sonar 1989 (§3.10)
e la grafica dello schermo:

```toml
[sonar]
persistenza = 1   # 0 breve, 1 normale, 2 lunga
[schermo]
uscita = "nitida"     # nitida o sharp_bilinear (F10)
crt = false
intero = false        # schermo intero (Alt+Invio)
grafica = "pixellab"  # Enhanced: centrali e ritratti pixellab, o procedurale (disegnati dal codice)
```

`grafica` si cambia a mano nel file, oppure per una partita con `--grafica-procedurale`. Il classico non ne è toccato.
