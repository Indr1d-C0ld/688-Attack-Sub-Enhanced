# 31 — Firme acustiche, primo lotto: Victor I, Delta III, Sierra I, Udaloy, Grisha III

Disassemblatore, 29/10/2026. È l'allargamento della libreria delle firme, chiesto dall'utente il 24/10 e messo in
coda dalla principale.

**Il censimento.** Su 114 file di missione (originali, libreria, prove) nessuna nave e nessun sottomarino finisce sulla
firma generica. Le sole classi senza firma sono aerei ed elicotteri, che non vanno al sonar. Allargare la libreria vuol
dire quindi aggiungere classi del 1989 che mancano. Questo primo lotto copre i teatri del nord: l'SSN più numeroso, il
bastione SSBN, il nuovo SSN in titanio e le due navi ASW di superficie.

**Le fonti.**
- Le ho lette solo su pagine aperte, senza scaricare file. Le citazioni sono brevi.
- La confidenza è **alta**, **media** o **bassa**.
- naval-encyclopedia.com è compilativo, quindi **bassa**. Wikipedia e navypedia sono **media**.
- Le scelte di gioco sono **STIMA**: le firme vere sono segrete.

## 0. Il riferimento numerico: Miasnikov

Fonte: E. V. Miasnikov, appendici 1 e 2, https://spp.fas.org/eprint/snf03221.htm e https://spp.fas.org/eprint/snf03222.htm.

- **La riga più forte** dei battelli sovietici è a **50 Hz**, la rete elettrica (60 Hz per quelli USA). Le righe d'elica
  cadono fra 0,1 e 10 Hz. Sugli SSN di prima generazione si contano fino a 5 armoniche.
- **A circa 4 nodi**, la riga discreta più forte in 5-200 Hz e il livello a 1 kHz per Hz valgono:
  - classe rumorosa: 140 e 120 dB;
  - silenziosa: 120 e 100 dB;
  - molto silenziosa: 100 e 80 dB.
- **Delta III: 125-130 dB e 105-110 dB/Hz.** È l'unico numero per classe di questo lotto. Per confronto: Delta I e II
  130-135, Delta IV 120, Akula 110 (media).
- **Con la velocità:** da +5 a +10 dB in pattugliamento (8 nodi), da +15 a +20 dB in trasferimento (15 nodi). Il flusso
  cresce con v⁶.
- **Con l'età:** circa +5 dB nell'arco della vita.

Nel gioco il primo valore di Miasnikov va nel livello a banda larga a 4,5 nodi, come per Akula e Typhoon (dossier 01
§3.2).

## 1. Victor I (progetto 671 «Ёрш»), SSN

- **Scafo:** 93 × 10,6 × 7,2 m; 3.500 t in superficie e 4.700 in immersione (navypedia ru_ss_k38; ru.wikipedia, progetto
  671). Media.
- **Propulsione:** due VM-4 da 72 MW, una turbina OK-300 da circa 31.000 hp, **un asse** (alta).
  - **Elica a 5 pale** (media-bassa) e **due eliche ausiliarie** bipala sui motori elettrici PG-137 (bassa).
  - 32 nodi in immersione (media).
  - **Rete in alternata a 50 Hz**, la prima su un sottomarino sovietico (naval-encyclopedia: bassa; ru.wikipedia conferma
    l'alternata).
- **Rumore:**
  - Conway, citato da naval-encyclopedia, lo dice il sottomarino d'attacco più rumoroso, Han a parte (bassa);
  - molto più rumoroso dei Los Angeles; nessun rafting; rivestimento solo sulle unità successive (bassa).
- **Sonar:** MGK-300 «Рубин» (Rubin), portata 50-60 km. MG-509 «Радиан» poi MG-519 «Арфа» per le mine; Rubikon su due
  battelli dal 1984-86. Nessuna antenna rimorchiata (media).
- **Nel gioco (STIMA):**
  - prima generazione, sopra il Charlie II: 135 dB a 4,5 nodi, 160 a 32;
  - cavitazione a 3 nodi in superficie;
  - tonale forte a 250 Hz con le armoniche della rete;
  - pompe del primario, turbina e riduttore;
  - righe d'asse come il Victor III ma più forti;
  - elica 5 pale, un asse, 8,5 giri al minuto per nodo;
  - sensori sovietici di 2a generazione e l'intercettatore «Rubin»;
  - sonar del fondo come l'MG-70, cioè l'«Арфа».

## 2. Delta III (progetto 667BDR «Кальмар»), SSBN

- **Scafo:** 155-157 × 11,7-11,9 × 8,7 m; 10.600 / 13.700 t (dewiki Projekt_667BDR; navypedia ru_ss_k424). Media.
  Wikipedia EN dà 166 m e 18.200 t, probabilmente valori del Delta IV.
- **Propulsione:** due VM-4S da 90 MW. **Due assi con eliche a 5 pale**, «a caratteristiche idroacustiche migliorate»
  (media). 24 nodi in immersione (alta). Frequenza della rete non trovata: 50 Hz per analogia.
- **Rumore:** Miasnikov 125-130 dB (media-alta); riduttori sospesi e rivestimento fonoassorbente (bassa).
- **Sonar:** MGK-400 «Рубикон» (Rubikon), su un battello il vecchio MGK-100 «Kerch». «Параван» (Paravan) è un'antenna rimorchiata per le
  comunicazioni, quasi certamente VLF (per l'ELF c'è un'antenna a parte); non è un sonar (media; corretto il 14/12/2026).
- **Nel gioco (STIMA):**
  - 127,5 dB a 4,5 nodi, 152 a 24;
  - cavitazione a 3,5 nodi (due eliche, generazione intermedia);
  - pompe lente e veloci, turbina e riduttore;
  - elica 5 pale, 2 assi, 6,5 giri al minuto per nodo;
  - sensori di 3a generazione senza schiera trainata, intercettatore «Rubikon».

## 3. Sierra I (progetto 945 «Барракуда»), SSN

- **Scafo:** 107,2 × 12,3 × 8,8 m, scafo resistente in titanio, quota massima 550 m (ru.wikipedia, progetto 945: alta).
  Dislocamento discorde: 5.940 / 9.600 t (ru) contro 7.200 / 8.300 t (EN).
- **Propulsione:**
  - un OK-650A da 180-190 MW, un turbo-riduttore da 43.000 hp, **un asse** (alta);
  - numero di pale **non trovato**;
  - due propulsori ausiliari da 370 kW;
  - 35 nodi in immersione (media);
  - rete in alternata, frequenza non dichiarata.
- **Rumore:**
  - macchinario su piattaforma antivibrante, rivestimento anecoico (bassa);
  - «paragonabile ai primi Los Angeles» (bassa-media);
  - portata di scoperta più che raddoppiata sulla generazione precedente (ru.wikipedia: media).
  - Nessun dB: si interpola fra il Delta III (127,5) e l'Akula (112,5).
- **Sonar:** MGK-503 «Скат-КС» (Skat-KS), NATO «Shark Gill»; MG-519M «Арфа-М» (media-bassa). Antenna rimorchiata del
  Sierra I non confermata: la si lascia fuori.
- **Nel gioco (STIMA):**
  - 117,5 dB a 4,5 nodi, 148 a 35;
  - cavitazione a 5 nodi;
  - riflessione bassa per l'anecoico;
  - elica a 7 pale, come l'Akula (le pale sono una STIMA);
  - sensori di 3a generazione senza schiera, intercettatore «Skat»;
  - sonar del fondo come l'MG-70.

## 4. Udaloy (progetto 1155 «Фрегат»), grande nave antisommergibile

- **Scafo:** 163,5 m fuori tutto (145 al galleggiamento), larghezza 19 m, immersione 7,8 m alla cupola del sonar; 6.980
  / 7.620 t (ru.wikipedia, progetto 1155). Media.
- **Propulsione:** COGAG su **2 assi**, due gruppi M9 con turbine di crociera D090 da 9.000 hp e di potenza DT59 da 22.500
  hp. Due eliche a passo fisso, pale non trovate. 30 nodi (media). Nessun dato su una cortina d'aria.
- **Sonar:** MGK-355 «Полином» (Polinom): «Horse Jaw» di prua, a bassa frequenza, e «Horse Tail» a profondità variabile
  (media).
- **Nel gioco (STIMA):**
  - come le navi sovietiche a turbina senza cortina d'aria (Kara, Slava): 145 dB a 5 nodi, 172 a 30;
  - righe di turbina e riduttore;
  - elica 5 pale, 2 assi;
  - sensori propri (29/10, sera): `polinom` in passivo e `polinom_attivo`. La cupola è di 7 m utili, il passivo arriva fino a
    300 Hz; l'attivo sta nella banda navale dei 3,5 kHz con SL 232. Il VDS è reso alla buona col rumore proprio più basso,
    perché il motore non ha un sensore a profondità variabile. Prova: su un Victor III a 8 nodi, in passivo a 8 km +12,4 dB
    contro +6,5 del sonar navale generico; in attivo a 12 km -3,6 contro -5,4 del Titan-2. Tutto STIMA.

## 5. Grisha III (progetto 1124M «Альбатрос»), corvetta ASW

- **Scafo:** 71,1 × 10,15 × 3,7 m; 990 / 1.120 t (ru.wikipedia, progetto 1124). Media.
- **Propulsione:**
  - CODAG su **3 assi**: due diesel M-507A da 10.000 hp sugli assi laterali, una turbina a gas M-8M da 18.000 hp su
    quello centrale;
  - 32 nodi; con i soli diesel 16 nodi;
  - **rete a 50 Hz**;
  - media.
- **Sonar:** «Платина» (Platina), NATO «Bull Nose», circa 15 km; sonar calabile «Шелонь» (Shelon), «Elk Tail», a nave
  ferma (media-bassa).
- **Nel gioco (STIMA):**
  - come il Koni (piccola, diesel e turbina): 143 dB a 5 nodi, 171 a 32;
  - righe dei diesel e della turbina;
  - eliche a 4 pale su 3 assi;
  - sensori delle navi sovietiche.

## 6. Cosa non si è trovato

- **Elica:** le pale di Sierra I, Udaloy e Grisha III, e le velocità di cavitazione di tutte e cinque le classi.
- **Rumore:** cifre in dB di Victor I, Sierra I, Udaloy e Grisha III, e le graduatorie ufficiali USA (ONI).
- **Rete elettrica:** la frequenza di Delta III, Sierra e Udaloy.
- **Sonar:** le frequenze dei sonar sovietici, e l'antenna trainata del Sierra I.
- **Solo in PDF**, quindi saltati:
  - Tyler 1992, JHU APL Technical Digest 13-1;
  - Miasnikov, Science & Global Security;
  - le schede NTI;
  - Cote, *The Third Battle*.
- **Da riprovare** (errori di rete): la versione HTML di Cote su man.fas.org, USNI Proceedings 1986 e 1995, deepstorm.ru.
