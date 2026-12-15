# Termini nuovi della sessione C (enciclopedia e museo)

Italiano → inglese, una riga per termine. Vale per i testi del Museo e delle schede F1
(`tools/pipeline/enciclopedia_testi_en/`, `tools/pipeline/enciclopedia_reali_en.yaml`). Per i termini del 1989 vince
`docs/traduzione/glossario.md`; dove possibile i termini seguono `termini_B2a.md`, `termini_B2b.md` e le convenzioni
(`convenzioni.md` §5).

## Forme e convenzioni

| Italiano | Inglese | Note |
|---|---|---|
| STIMA (nei testi) | ESTIMATE, ESTIMATES | sempre maiuscolo, come nel manuale; il campo `conf` resta l'id `STIMA` |
| confidenza alta / media / bassa | high / medium / low | solo come testo; `conf` resta un id |
| «…» | “…” | virgolette curve (il font del gioco le rende come `"`) |
| 22 giugno 1989 | June 22, 1989 | date all'americana; nelle didascalie brevi 8/26/1988 |
| 13.700; 2,5 | 13,700; 2.5 | migliaia con la virgola, punto decimale |
| anni '80 | 1980s | |
| Progetto 671RTM «Shchuka», Victor III per la NATO | Project 671RTM “Shchuka” (Victor III to NATO) | il progetto sovietico dove l'italiano lo cita |
| tonnellate | tons | dislocamento |
| metri, chilometri | meters, kilometers | grafia americana; unità come nell'italiano |
| teatro (operativo) | theater | |
| pescaggio | draft | non «draught» |
| difesa | defense | |
| tubi da 533 mm; 2 × 4 tubi da 533 mm | 533 mm tubes; 2 quadruple 533 mm tube mounts | armi tipiche |
| binato da 57 mm | twin 57 mm | |
| tipi non precisati nei dossier | types not specified in the dossiers | armi tipiche |
| a testata nucleare | nuclear-tipped | |
| razzo / missile antisom | ASW rocket / ASW missile | |
| dotazione (della Oslo) | (Oslo) fit | fonti |
| tabella, punto, nota (nei rimandi alle fonti) | table, item, note | fonti; «dossier 05 §0.1 item 7» |
| appunti 26_note/… | notes 26_note/… | fonti |
| manuale C6 §2.9 | manual C6 §2.9 | fonti |
| (collaudo) | (test depth) | fonti di `scafi/*.toml` |
| lotti (di lavoro) 1 e 2 | work lots 1 and 2 | per non confonderli con Batch 1/2 delle Type 22 |
| nel gioco: … (valori reali) | in the game: … | `gioco_en` di `enciclopedia_reali_en.yaml` |
| carico (dell'Enhanced) | loadout | |

## Nomi delle voci (campo `nome`)

| Italiano | Inglese | Note |
|---|---|---|
| Progetto 949A | Project 949A | in tutti i nomi sovietici |
| periscopio d'attacco / di ricerca | attack / search periscope | «Type 2 (attack)», «CK34 (search)» |
| periscopio del comandante | commander's periscope | Lebed-11/21 |
| zenitale e di navigazione | zenithal and navigation | PZNG-8, PZNG-8M, PZNG-10M |
| universale, zenitale | universal, zenithal | PZNS-10 |
| complesso TV | TV system | MT-70 |
| radar di tiro | fire-control radar | |
| testa del Granit | Granit seeker | |
| radar di navigazione civile | civilian navigation radar | |
| intercettatore acustico | acoustic intercept receiver | WLR-9 |
| sorgente esplosiva | explosive source | MGAB |
| boa attiva / infrasonora / tarata / batitermografo / attiva, distanza | active / infrasonic / calibrated / bathythermograph / active ranging | boe |
| fumogeno e fiamma; due candele; segnalatore acustico | smoke and flame; two candles; sound signal | marcatori Mk 25, Mk 58, Mk 84 SUS |
| bersaglio (BQM-74C) | target drone | |
| AGI classe Okean | Okean-class AGI | |
| grande peschereccio sovietico (BMRT) | Soviet large freezer trawler (BMRT) | |
| portacontainer; portarinfuse; petroliera costiera e chimichiera | container ship; bulk carrier; coastal tanker and chemical tanker | |
| peschereccio d'altura; peschereccio costiero (palangaro, reti da posta); cianciolo | distant-water trawler; coastal fishing boat (longliner, gillnetter); purse seiner | |
| rimorchiatore d'altura; rompighiaccio diesel-elettrico; traghetto ro-ro e passeggeri | ocean-going tug; diesel-electric icebreaker; ro-ro passenger ferry | |
| nave oceanografica | oceanographic research ship | |
| mercantile (tipo Leninskiy Komsomol) | merchant ship (Leninskiy Komsomol type) | |
| motocannoniera norvegese (Hauk) | Norwegian fast attack craft | |
| ancoraggio di Alborán | Alborán anchorage | |
| Baltijsk, Gadžievo, Gremicha, Poljarnyj, Rybačij (Kamčatka), Zapadnaja Lica | Baltiysk, Gadzhiyevo, Gremikha, Polyarny, Rybachiy (Kamchatka), Zapadnaya Litsa | traslitterazione inglese corrente |
| Gibilterra; Tivat (Bocche di Cattaro); Pasha Liman (Valona) | Gibraltar; Tivat (Bay of Kotor); Pasha Liman (Vlorë) | |
| antenne e alberi radio; aria ad alta pressione; boa radio a perdere | antennas and radio masts; high-pressure air; expendable radio buoy | sistemi di bordo |
| calcolatore del sonar; centrale; direzione del tiro | sonar computer; control room; fire control | |
| antenna a filo galleggiante; timoni orizzontali (idroplani); motori | floating wire antenna; diving planes; main engines | |
| pompe di esaurimento e d'assetto; apparato propulsore; reattore | drain and trim pumps; propulsion plant; reactor | |
| schiera rimorchiata; sonar di prua; sonar di tiro; timone | towed array; bow sonar; targeting sonar; rudder | «targeting sonar» dal glossario del 1989 |
| Mar Baltico sud-occidentale; Mare di Barents (approcci a Kola) | Southwestern Baltic Sea; Barents Sea (Kola approaches) | teatri |
| Margine della Piattaforma Celtica; Isole Faroe – Mar di Norvegia | Celtic Shelf margin; Faroe Islands – Norwegian Sea | |
| Stretto di Gibilterra; Passo di Kunashir – Mare di Okhotsk | Strait of Gibraltar; Kunashir Passage – Sea of Okhotsk | |
| Imboccatura dell'Adriatico (Canale d'Otranto) | Mouth of the Adriatic (Strait of Otranto) | |

## Termini dei testi (rilettura voce per voce)

| Italiano | Inglese | Note |
|---|---|---|
| 22 giugno 1989 | June 22, 1989 | date all'americana |
| a basso ingrandimento | in low power | Type 2 |
| a due assi | twin-shafted | Oscar II, uso |
| a snorkel | when snorkeling |  |
| a snorkel / in batteria | on snorkel / on battery |  |
| a terra (scelta della quota) | on the ground | prima del volo |
| a tutta forza | at full speed; at flank speed (688) |  |
| abilitare la testa | enable (the seeker) | come termini_b10 |
| affioramento (capsula) | broaching |  |
| al comando dell'Alfa | when you command the Alfa | formula fissa negli uso_en |
| all'ora dell'orario | at the times on the schedule |  |
| allarme «siluro in acqua» | "torpedo in the water" warning | B2a: allarme siluro = torpedo warning |
| alocline | halocline |  |
| altezza media delle onde | mean wave height |  |
| alzata (del periscopio) | exposure | "raise the periscope seldom and briefly" |
| alzata (di albero o periscopio) | exposure |  |
| alzata, esposizione (del periscopio) | exposure | "keep exposures short" |
| amplificatori dell'eco radar | augmenters for its radar echo | radar echo augmenters |
| andare indietro | back down |  |
| antenna a filo galleggiante | floating wire antenna |  |
| anticircolare | anti-circular run | come termini_b10 |
| antisiluro (Udav-1) | anti-torpedo system |  |
| antisommergibile (aggettivo) | ASW | «anti-submarine» resta solo dove serve chiarezza |
| appontaggio | deck landing |  |
| attacco a probabilità | probability-based attack | attacco generico del gioco originale |
| attenzione / contro-scoperta probabile (rischio ESM) | caution / probable counter-detection | in gioco le etichette restano in italiano (elettronica.cpp) |
| avanti tutta | ahead flank | glossario 1989: flank speed = massima forza |
| aviolanciato | air-dropped |  |
| avvisatore radar (antenna) | radar warning antenna |  |
| baia di Kola | Kola Inlet | uso US Navy/NATO; al posto di «Kola Gulf» della prima versione |
| banda I, banda I/J, banda X | I band, I/J band, X band | come aggettivo: I-band, X-band ("an I-band helicopter radar") |
| barra d'emergenza (timone) | emergency tiller |  |
| barra in salita | full rise on the planes |  |
| barriera (di boe) | barrier |  |
| basamento elastico | resilient mounting | "were not resiliently mounted" |
| base aeronavale | naval air station |  |
| base della RAF | RAF station |  |
| basi galleggianti | floating bases | Ugra |
| bastioni | bastions | tra virgolette dove l'italiano le usa |
| Batch 1 / Batch 2 (Type 22) | Batch 1 / Batch 2 | senza articolo davanti |
| bersaglio radiocomandato | radio-controlled target drone | BQM-74 |
| boa (aerea) | sonobuoy, buoy | sonobuoy alla prima menzione, poi buoy |
| boa a perdere | expendable buoy | SLOT |
| boa attiva direzionale a comando | command-activated directional active buoy | DICASS |
| boa batitermografica | bathythermograph buoy |  |
| boa radar-faro | radar-beacon buoy | Ka-25 |
| boa sonora passiva omnidirezionale | omnidirectional passive sonobuoy |  |
| bombe di profondità | depth charges |  |
| bombole d'aria ad alta pressione | high-pressure air flasks |  |
| bonificare (una fascia) | sanitize (a belt) | SH-60B |
| bulbo sul timone | pod on the rudder | antenna rimorchiata assente |
| caccia a scatti | sprint and drift | Grisha III |
| calata / calare il sonar | dip / to dip |  |
| campo (di boe) | buoy field |  |
| campo (di boe), a maglie di 10-20 km | field, with a 10-20 km mesh | RGB-75 |
| canale (d'Otranto) | strait | il nome inglese è Strait of Otranto, anche quando l'italiano dice «il canale» |
| canale sonoro | sound channel |  |
| capo della guardia | Chief of the Watch |  |
| capoclasse | lead boat (sottomarini); lead ship (navi) |  |
| capsula / contenitore (missile) | capsule / canister | Harpoon capsule, TASM canister, Granit canisters |
| carica cava | shaped charge | Stingray |
| cariche esplosive per la ricerca a eco | explosive echo-ranging charges | Tu-142 |
| casse di compenso | variable ballast tanks |  |
| cavi della rete (a strascico) | warps |  |
| cavo di rimorchio | tow line |  |
| chimichiera; petroliera prodotti | chemical tanker; product tanker |  |
| cianciolo; pesca a circuizione | purse seiner; fishing by encircling (purse seining) |  |
| cicloni polari | polar lows | Barents |
| coda a X | X rudder | Nacken |
| colonna a cloche | aircraft-style yoke |  |
| compartimento rifugio | refuge compartment | Alfa |
| cono cieco a poppa | baffles |  |
| conteggio delle pale | blade count |  |
| coppie di ricerca e attacco | search-and-attack pairs | anche "search-and-attack groups" |
| correggere la rotta via filo | correct its course (over the wire) |  |
| corsa (MAD) | MAD run |  |
| crisi di Cuba | Cuban Missile Crisis |  |
| crisi di Cuba (1962) | Cuban Missile Crisis |  |
| crociera (velocità) | cruise ("a 125-knot cruise") | Lynx |
| decolla sul vostro rilevamento | launches down your bearing | elicottero |
| deposito (offerta delle armi) | loadout | come il manuale EN («the loadout») |
| diesel lento / medio / veloce | slow-speed / medium-speed / high-speed diesel |  |
| difesa interna (del gruppo portaerei) | inner defense |  |
| direttore di tiro | fire-control director |  |
| distanza d'attivazione (RTE) | run-to-enable distance (RTE) | come D1 EN |
| dotazioni dei lotti 1 e 2 | fits of work lots 1 and 2 | per non confonderli con Batch 1/2 delle Type 22 |
| eiettore interno | internal signal ejector |  |
| elica a passo variabile | controllable-pitch propeller |  |
| elica di manovra a prua | bow thruster |  |
| elica intubata | ducted propeller | Typhoon |
| Enisej (stazione sonar) | "Yenisei" |  |
| esaurire / esaurimento d'emergenza | blow / emergency blow |  |
| ESM (all'ESM) | on the ESM / on ESM |  |
| fermi (di elevazione) | stops | "the 14- and 44-degree stops" |
| filare (l'antenna rimorchiata) | stream |  |
| filoguidato | wire-guided |  |
| fonte divulgativa | popular source |  |
| Fossa Sud-Adriatica | South Adriatic Pit |  |
| giro (dell'antenna) | sweep; rpm per "giri al minuto" | "one sweep every 0.2 seconds" |
| gobba dei silos | missile-tube hump | silos -> missile tubes anche nelle fonti |
| gru a palo | pedestal crane |  |
| HAS.2 convertite in HAS.3 | HAS.2s converted to HAS.3 standard |  |
| idroplani sulla vela | fairwater planes |  |
| imboccatura (della baia di Kola) | mouth (of the Kola Inlet) |  |
| in deriva | drifting |  |
| in linea di fronte | in line abreast |  |
| in rombo (posa delle boe) | in a diamond |  |
| in sintesi (fonti) | summarized | [Jane's, summarized] |
| incrociatori portaerei (Kiev, Minsk) | aircraft-carrying cruisers |  |
| intensificatore d'immagine | image intensifier; night intensifier |  |
| isola di Alborán | Alborán Island |  |
| la marina tedesca (NATO, 1989) | the West German navy | Baltico, per distinguerla dalla Volksmarine |
| lampare | lamps (light fishing) |  |
| lampeggiante | anti-collision beacon |  |
| lanciagranate antisommergibile Elma | Elma anti-submarine grenade launcher | "four nine-tube Elma..." |
| lanciarazzi antisommergibile (RBU, Terne III) | ASW rocket launcher |  |
| Levante, Poniente, Bora, Scirocco | Levante, Poniente, Bora, Sirocco |  |
| libretto (di riconoscimento) | recognition book | decisione della principale (non «booklet») |
| localizzazione finale | final localization |  |
| luce rossa (sala oscurata) | rigged for red |  |
| mantello Kort | Kort nozzle |  |
| marcatore marino (Mk 25) | marine location marker | nome ufficiale US Navy |
| marcatore marino a lunga durata | long-burning marine marker | Mk 58 |
| mare corto | short, steep sea | Baltico |
| margine della piattaforma celtica | edge of the Celtic shelf; shelf edge |  |
| marina sovietica | Soviet Navy | maiuscolo |
| megawatt termici | thermal megawatts |  |
| mina-razzo | rocket rising mine | termini_b10: mine a razzo = rising mines |
| misura istantanea della frequenza | instantaneous frequency measurement | WLR-8 |
| modo della testa | seeker mode |  |
| modo periscopio | periscope mode | APS-116, APS-137 |
| motocannoniera (Hauk) | fast attack craft | unità d'attacco costiera → coastal strike boat |
| motocannoniere | fast attack craft | Seaspray |
| motore ausiliario retrattile | retractable auxiliary propulsion motor |  |
| motore d'emergenza | emergency propulsion motor |  |
| nave raccolta informazioni | intelligence collection ship | AGI; classe Okean |
| Nikolaevka, Kamennyj Ruchej | Nikolayevka, Kamenny Ruchey | traslitterazione inglese corrente |
| nome NATO | NATO reporting name | radar |
| non insegue mai | never gives chase |  |
| Okhotsk (abbreviato) | Sea of Okhotsk | sempre per esteso |
| pack dell'Okhotsk | Okhotsk pack ice |  |
| palangaro | longliner |  |
| pattugliatore (aereo) | maritime patrol aircraft / patrol aircraft |  |
| pedana dei periscopi | periscope stand |  |
| percorso diretto / rimbalzo sul fondo | direct path / bottom bounce |  |
| periscopio del comandante, cioè d'attacco | commander's, that is attack, periscope |  |
| periscopio universale | universal periscope | Signal, PZNS |
| periscopio zenitale e di navigazione | zenithal and navigation periscope | PZNG, PZNS |
| pescare (pescaggio) | to draw | "it draws 11.4 meters" |
| pesce (del VDS) | fish | "lowers the fish 30 meters below the layer" |
| peschereccio a rampa poppiera | stern trawler |  |
| piattaforma celtica | Celtic Shelf | maiuscole come toponimo |
| piuma (del periscopio) | feather |  |
| pompe di sentina e d'assetto | drain and trim pumps |  |
| ponte di riparo | shelter deck |  |
| ponte garage | vehicle deck | traghetti |
| porta (del tubo) | muzzle door |  |
| portaerei atlantica | Atlantic Fleet carrier |  |
| portale (del peschereccio) | gantry |  |
| portale di poppa / portale ad A | stern gantry / A-frame |  |
| portarinfuse con le gru | geared bulk carrier |  |
| portata strumentale | instrumented range | APS-124 |
| portelli (dei tubi) | tube doors |  |
| posarsi in mare (anfibio) | land on the water |  |
| posarsi sul fondo | bottoming |  |
| posto (nel carico) | slot |  |
| posto centrale (sovietico) | central command post |  |
| pozzi verticali | VLS tubes | come B2b |
| prendere la vela; dorso dello scafo | strike the sail; top of the hull | urto a quota periscopica |
| presa diretta | direct drive |  |
| procede a scatti | moves in sprints | sprint and drift: "5 minutes drifting at 6 knots and 10 running" |
| profondità delle boe (DIFAR) | hydrophone depths | campo di 12 DIFAR a 90 e 200 piedi |
| pulto (del comandante) | console |  |
| pulto del moto | ship-control console | Alfa, «Boksit» |
| punto (dove sta il sottomarino) | datum / spot | datum quando è il punto di contatto |
| punto (sulla posizione stimata) | datum |  |
| quadrante (del timone) | indicator |  |
| quota di lavoro | operating depth | distinta da test depth (profondità di collaudo) |
| quota fino a 800 m (siluro) | depth capability down to 800 m |  |
| radar di ricerca di superficie / aerea | surface search radar / air search radar |  |
| radar di tiro e d'illuminazione | fire-control and illumination radars |  |
| radar-faro | radar beacon | Poplavok-1A |
| radente | sea-skimming |  |
| radiato | stricken |  |
| razzo ausiliario | rocket booster |  |
| rete a strascico | trawl |  |
| rete di bordo (a 50/60 Hz) | electrical supply (50/60 Hz) | righe: power-line tonals |
| reti da posta | gillnets |  |
| reticolo (graduato) | (graduated) reticle | sui periscopi sovietici; non "graticule" |
| ricerca attiva a passi | stepped active search |  |
| ricevitore d'intercettazione acustica | acoustic intercept receiver | WLR-9 |
| riduttore | reduction gear |  |
| rifornitrice veloce (AOE) | fast combat support ship | designazione US Navy della classe Sacramento |
| righe basse | low-frequency lines |  |
| righe di asse e pala | shaft and blade lines |  |
| righe di macchina | machinery lines |  |
| righe di rete (50/60 Hz) | power-line tonals |  |
| salto (fra due calate) | jump |  |
| salto (fra due dip) | jump |  |
| salve | salvos | grafia americana |
| satellitare (WSC-3) | satcom set |  |
| scala d'escalation | escalation ladder | caccia agli intrusi nei fiordi |
| scarpata | slope |  |
| scatti e derive | sprinting and drifting |  |
| schermo (della scorta) | screen | escort screen |
| schiera conforme | conformal hull array |  |
| scoppia per influenza | detonates by influence |  |
| segnalatore acustico | acoustic signal (SUS) | Mk 84 |
| segnale di emergere | signal to surface |  |
| segue la scia | wake homing / wake homer | come termini_b10 |
| sfera di prua | bow sphere |  |
| silenzio radar | radar silence |  |
| siluro che segue la scia | wake homer | 53-65K |
| soglia (del fondale) | sill | Camarinal, Darss, Drogden, Otranto |
| sonar a immersione; calare | dipping sonar; dip |  |
| sonar a profondità variabile | variable-depth sonar (VDS) | con il trattino, come aggettivo composto |
| sonar calabile | dipping sonar | Shelon, HS-73 |
| sonar per le mine | mine-avoidance sonar | Type 206A |
| sortita / ciclo del ponte | sortie / deck cycle |  |
| spegnimento d'emergenza (SCRAM) | emergency shutdown (SCRAM) |  |
| spezzare (una nave con un siluro) | break its back |  |
| squadra (riparazioni) | damage control party / damage control |  |
| stadimetro a immagine sdoppiata | split-image stadimeter |  |
| stazione antimine (Luch) | mine-detection set |  |
| stazione NAVFAC del SOSUS | SOSUS Naval Facility (NAVFAC) |  |
| stazioni d'intercettazione | intercept stations |  |
| STIMA | ESTIMATE | maiuscolo, come da brief |
| STIMA (fra parentesi) | (ESTIMATE); radius ESTIMATE; ESTIMATES | sempre in maiuscolo |
| stime aperte | open-source estimates |  |
| stretto di Tarifa | Tarifa narrows |  |
| telefonia subacquea | underwater telephone |  |
| telegrafo | engine order telegraph |  |
| telescrivente | teletype |  |
| tenere sotto (un sottomarino diesel) | hold down |  |
| termoclino violento | very sharp thermocline |  |
| testa (del siluro) | seeker |  |
| testa (del siluro), testa attiva/passiva | seeker, active/passive seeker | come termini_b10 e D1 EN; «homing head» evitato |
| testa acustica (siluro) | seeker |  |
| testa radar attiva (di un missile) | active radar head; seeker | "turns on its seeker" |
| tetto / schema di ricerca | ceiling / search pattern |  |
| timoni orizzontali sulla vela | fairwater planes |  |
| timoni sulla vela | fairwater planes |  |
| tiro pieno (rimorchiatore) | full bollard pull |  |
| tonfo (della boa, del trasduttore) | splash |  |
| tonnellate di portata | tons deadweight |  |
| tubi per le boe (a caduta) | (free-fall) sonobuoy launch tubes | scivoli = sonobuoy chutes |
| turbonave da carico generale | steam-turbine general cargo ship |  |
| tutta forza | flank speed | glossario: flank speed |
| un segnale (radar che non vede il periscopio) | a telltale | SPS-43 |
| varco GIUK | GIUK gap | "the SOSUS in the GIUK gap" |
| verricello (sonar a immersione) | reel |  |
| zona interna / media / esterna | inner / middle / outer zone | difesa ASW del gruppo portaerei |
