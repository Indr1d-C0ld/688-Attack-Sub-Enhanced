"""Una volta sola: le pagine del Periscopio a 960x540 nei due manuali (vol. 1 cap. 3 e 4, E9, C9). 24/12/2026, principale."""
import os
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../../docs/")


def cambia(p, *coppie):
    s = open(R + p).read()
    for a, b in coppie:
        assert s.count(a) == 1, (p, a[:80], s.count(a))
        s = s.replace(a, b)
    open(R + p, "w").write(s)


cambia("manuale_enhanced/1_uso/04_periscopi_esm_radio.md", ("""*Il periscopio d'attacco Type 2 alzato a quota periscopica, a 1,5 ingrandimenti. Sotto: lo stato (su, rilevamento,
elevazione, tremolio), la lista della guardata e il contatore dell'esposizione. A destra il libretto di
riconoscimento (Ctrl+Z) aperto sulla Kirov, con l'altezza d'albero per il telemetro; sotto la vista la riga dell'AOB.*
""", """*La testa del periscopio del 688, a 960×540: il Type 2 d'attacco alzato a quota periscopica, a 1,5 ingrandimenti. Sopra
l'oculare il nastro dei rilevamenti, ai lati le due maniglie; a sinistra lo schermo, il cerchio dei rilevamenti polari e il
quadrante dell'elevazione; a destra il cronometro della testa fuori, lo stadimetro e i tasti.*
"""), ("""| F1 | la scheda del periscopio nell'enciclopedia |

Fuori dalla""", """| F1 | la scheda del periscopio nell'enciclopedia |

**La testa del periscopio** (688, Enhanced) è disegnata a **960×540** e si usa anche col mouse. Ogni strumento segna lo stato
vero e, dove si può, lo comanda:
- **l'oculare**, col reticolo; col Type 18 in televisione al suo posto c'è il monitor, 4:3;
- **il nastro dei rilevamenti** sopra l'oculare, nella stessa scala della vista: quello che sta sotto un numero sta a quel
  rilevamento. Nella riga bassa le lettere dei contatti; ai bordi, con la freccia, i due più vicini fuori campo;
- **il cerchio** a sinistra: il battello visto dall'alto con la prua in su, la mira, il campo inquadrato e i contatti
  tutt'intorno. Accanto, il tremolio e l'altezza della testa sull'acqua;
- **i display**: rilevamento, rilevamento dalla prua (D dritta, S sinistra), campo, elevazione e ingrandimento;
- **il cronometro TESTA FUORI**, con trenta luci, una al secondo: verdi, poi ambra, poi rosse. Le quattro lampade sono la
  lista della guardata (§4.2). La spia rossa sulla testa dice che siamo fuori dall'acqua;
- **lo stadimetro**: il disco nero è la distanza, quello d'avorio l'altezza; i tre display danno altezza, angolo e distanza, e
  tre lampade dicono da dove viene l'altezza: PRESUNTA, A MANO o dalla TAVOLA;
- **lo schermo**, con quattro fogli (Tab): ALBERI, la vela in scala col mare vero, i periscopi e l'antenna; CONTATTI; ESM, coi
  radar in aria; GUARDATE, quante e quanto lunghe.

| Dove | Clic | Rotella |
|---|---|---|
| vista | trascinando la si porta con la mano, anche in alto | ingrandisce o riduce |
| nastro | sulla lettera di un contatto lo designa; altrove porta lì la mira | ruota di poco |
| cerchio | porta la mira a quel rilevamento; su una lettera, a quel contatto | ruota di 5° |
| quadrante dell'elevazione | porta la mira a quell'altezza | alza e abbassa di 1° |
| maniglia sinistra | tenendo premuto: metà alta alza la mira, metà bassa l'abbassa | alza e abbassa di 1° |
| maniglia destra | verso il pomo ingrandisce, dall'altra parte riduce | ingrandisce o riduce |
| manopole FILTRO e VISTA | a destra la posizione dopo, a sinistra quella prima | gira la manopola |
| stadimetro | col telemetro aperto si gira il volantino; il tasto lo apre e poi misura | il disco nero sposta la copia fantasma, quello d'avorio cambia l'altezza |
| spie TYPE 2 e TYPE 18 | sceglie quel periscopio; su quello già scelto, lo alza o lo abbassa | |
| una riga dello schermo | porta la mira su quel contatto o su quel radar | cambia foglio |

Col puntatore sulla vista o sul nastro la striscia in basso dice a che rilevamento e a che altezza punta. Il libretto si apre a
sinistra, davanti allo schermo e al cerchio. Di notte la testa è illuminata di rosso, come il resto della centrale, e i
colori della vista non cambiano. La terraferma ha i pendii, i boschi, la roccia e la neve; dove finisce la terra e comincia
il mare lo dice sempre il fondale vero, lo stesso della carta.

Il periscopio dell'Alfa, la pagina dell'intercettazione e il classico restano a 640×480.

Fuori dalla"""), ("""| frecce su e giù | elevazione della linea di mira, per cercare gli aerei; si ferma ai fermi a molla |""",
"""| frecce su e giù | elevazione della linea di mira: su per cercare gli aerei, giù per l'acqua vicina; si ferma ai fermi a molla |
| Tab | 688: il foglio successivo dello schermo |"""),
("""**Il libretto** (Enhanced, Ctrl+Z da ogni stazione: porta al Periscopio; Esc lo chiude) si apre nel terzo destro,
accanto all'oculare.""", """**Il libretto** (Enhanced, Ctrl+Z da ogni stazione: porta al Periscopio; Esc lo chiude) si apre accanto
all'oculare: a sinistra sul 688, nel terzo destro sull'Alfa."""),
("""- a stadimetro chiuso, col libretto aperto, `[` e `]` la cambiano a mano di 1 m (Maiusc 5 m), entro i limiti del
  quadrante (4,6-39,6 m); da lì non è più quella della tavola;""", """- a stadimetro chiuso `[` e `]` la cambiano a mano di 1 m (Maiusc 5 m), entro i limiti del quadrante (4,6-39,6 m); da lì
  non è più quella della tavola. Sull'Alfa serve il libretto aperto;"""))

cambia("manuale_enhanced_en/1_uso/04_periscopi_esm_radio.md", ("""*The Type 2 attack periscope raised at periscope depth, at 1.5 power. Below: the status (up, bearing, elevation,
shake), the look checklist and the exposure counter. On the right, the recognition book (Ctrl+Z) open at the Kirov,
with the mast height for the rangefinder; under the view, the AOB line.*
""", """*The 688's periscope head, at 960×540: the Type 2 attack periscope raised at periscope depth, at 1.5 power. Above the
eyepiece the bearing tape, at its sides the two handles; on the left the screen, the relative bearing circle and the elevation
quadrant; on the right the exposure clock, the stadimeter and the keys.*
"""), ("""| F1 | the periscope card in the Encyclopedia |

Away from""", """| F1 | the periscope card in the Encyclopedia |

**The periscope head** (688, Enhanced) is drawn at **960×540** and works with the mouse too. Every instrument shows the real
state and, where it can, controls it:
- **the eyepiece**, with the reticle; with the Type 18 on television the 4:3 monitor takes its place;
- **the bearing tape** above the eyepiece, on the same scale as the view: what lies under a number lies on that bearing. The
  lower row carries the contacts' letters; at the edges, with an arrow, the two nearest ones out of the field;
- **the circle** on the left: the boat from above with the bow up, the line of sight, the field in view and the contacts all
  around. Beside it, the shake and the height of the head above the water;
- **the displays**: bearing, relative bearing (R starboard, L port), field, elevation and power;
- **the EXPOSED clock**, with thirty lights, one per second: green, then amber, then red. The four lamps are the look
  checklist (§4.2). The red lamp on the head says we are out of the water;
- **the stadimeter**: the black disc is the range, the ivory one the height; the three displays give height, angle and range,
  and three lamps tell where the height comes from: ASSUMED, BY HAND or from the PLATE;
- **the screen**, with four pages (Tab): MASTS, the sail to scale with the real sea, the periscopes and the antenna; CONTACTS;
  ESM, with the radars on the air; LOOKS, how many and how long.

| Where | Click | Wheel |
|---|---|---|
| view | drag it by hand, upwards too | zooms in or out |
| tape | on a contact's letter designates it; elsewhere brings the line of sight there | turns a little |
| circle | brings the line of sight to that bearing; on a letter, to that contact | turns by 5° |
| elevation quadrant | brings the line of sight to that elevation | raises and lowers by 1° |
| left handle | hold it down: the upper half raises the line of sight, the lower half lowers it | raises and lowers by 1° |
| right handle | towards the knob it magnifies, on the other side it reduces | zooms in or out |
| FILTER and VIEW knobs | to the right the next position, to the left the one before | turns the knob |
| stadimeter | with the rangefinder open you turn the handwheel; the key opens it and then measures | the black disc moves the ghost image, the ivory one changes the height |
| TYPE 2 and TYPE 18 lamps | selects that periscope; on the one already selected, raises or lowers it | |
| a row on the screen | brings the line of sight to that contact or that radar | changes page |

With the pointer on the view or on the tape, the strip at the bottom gives the bearing and the elevation it points at. The
recognition book opens on the left, in front of the screen and the circle. At night the head is lit in red, like the rest of
the control room, and the colors of the view do not change. The land has its slopes, woods, rock and snow; where land ends and
sea begins is always decided by the real bottom, the same as on the chart.

The Alfa's periscope, the intercept page and the Classic stay at 640×480.

Away from"""), ("""| up and down arrows | line-of-sight elevation, to search for aircraft; stops at the spring detents |""",
"""| up and down arrows | line-of-sight elevation: up to search for aircraft, down for the water nearby; stops at the spring detents |
| Tab | 688: the next page of the screen |"""))
for l, a, b in (("", "Anche la Carta del 688 è a 960×540 (§5.1). Le altre stazioni,", "Anche il Periscopio (§4.1) e la Carta (§5.1) del 688 sono a 960×540. Le altre stazioni,"),
                ("_en", "The 688's Chart is at 960×540 as well (§5.1). The other stations,", "The 688's Periscope (§4.1) and Chart (§5.1) are at 960×540 as well. The other stations,")):
    cambia(f"manuale_enhanced{l}/1_uso/03_sonar.md", (a, b))
cambia("manuale_enhanced_en/1_uso/04_periscopi_esm_radio.md",
       ("""it takes you to the Periscope; Esc closes it) opens in the right
third of the screen, next to the eyepiece. It has""", """it takes you to the Periscope; Esc closes it) opens beside the
eyepiece: on the left on the 688, in the right third of the screen on the Alfa. It has"""),
       ("""- with the stadimeter closed and the book open, `[` and `]` change it by hand in 1 m steps (Shift 5 m), within the
  dial's limits (4.6-39.6 m); from then on it is no longer the plate's;""", """- with the stadimeter closed, `[` and `]` change it by hand in 1 m steps (Shift 5 m), within the dial's limits (4.6-39.6 m);
  from then on it is no longer the plate's. On the Alfa the book has to be open;"""))
cambia("manuale_enhanced/1_uso/appendici.md", ("| `Su`, `Giu` | Enhanced: l'elevazione, per cercare gli aerei; si ferma ai fermi a molla |", "| `Su`, `Giu` | Enhanced: alzano e abbassano la linea di mira, per cercare gli aerei; si ferma ai fermi a molla |\n| `Tab`, `Maiusc+Tab` | 688, a libretto chiuso: il foglio dello schermo (alberi, contatti, ESM, guardate) |"),
       ("| `[`, `]` | stadimetro sdoppiato: sposta l'immagine fantasma del 2% (Maiusc del 10%) |", "| `[`, `]` | stadimetro sdoppiato: sposta l'immagine fantasma del 2% (Maiusc del 10%); 688, a stadimetro chiuso: l'altezza sul quadrante di 1 m (Maiusc 5 m) |"))
print("fatto")
