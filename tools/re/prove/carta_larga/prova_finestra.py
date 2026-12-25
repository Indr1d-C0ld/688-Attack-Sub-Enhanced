"""La Carta a 960x540 nella finestra vera, col mouse: tasti, attrezzi, rotella, foglio trascinato, manopole, linguette.

Ogni passo fotografa la finestra e controlla che la zona giusta sia cambiata. rc 0 se tutti i passi vanno.
Uso: prova_finestra.py BINARIO USCITA [argomenti del gioco...]                      Scritto il 24/12/2026 (principale).
"""
import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sonar_largo"))
from gioco_largo import GiocoLargo, diff  # noqa: E402

# le zone di app/carta_larga_posti.hpp
FOGLIO, SCHERMO, VASSOIO = (40, 70, 640, 350), (742, 72, 196, 160), (20, 452, 160, 34)
SCALA, MINUTI, CENTRA, STRISCIA = (862, 456, 34, 18), (910, 456, 34, 18), (863, 480, 82, 20), (560, 516, 380, 16)


def tasto(n):   # i dodici cappucci
    return (731 + 74 * (n % 3), 270 + 31 * (n // 3), 70, 26)


def al_centro(z):
    return z[0] + z[2] // 2, z[1] + z[3] // 2


def main():
    binario, uscita, *resto = sys.argv[1:]
    os.makedirs(uscita, exist_ok=True)
    g = GiocoLargo(os.path.abspath(binario), *(resto or ["--missione", "SCENE1A", "--seme", "7", "--regola", "simulazione", "--stazione", "6"]),
                   casa=os.path.abspath(uscita) + "/casa")
    rossi = []
    try:
        fino = time.time() + 90
        while time.time() < fino and not g.e_larga(g.foto()):
            time.sleep(0.5)
        time.sleep(6)

        def passo(nome, azione, zona, minimo=1.0, larga=True):
            prima = g.larga()
            azione()
            im = g.foto()
            dopo = g.larga(im)
            (dopo if larga else im).save(f"{uscita}/{nome}.png")
            d = diff(prima, dopo, zona)
            ok = d >= minimo and g.e_larga(im) == larga
            print(f"{'ok   ' if ok else 'ROSSO'} {nome}: {d:.1f}% della zona cambiato", flush=True)
            if not ok:
                rossi.append(nome)

        passo("01_tasto_scie", lambda: g.premi(*al_centro(tasto(0))), tasto(0))
        passo("02_rotella_sul_foglio", lambda: g.rotella(500, 150, True, 2), FOGLIO)
        passo("03_foglio_trascinato", lambda: g.trascina(400, 330, 90, -60), FOGLIO)
        passo("04_centra", lambda: g.premi(*al_centro(CENTRA)), CENTRA)
        passo("05_manopola_scala", lambda: g.premi(888, 421), SCALA)
        passo("06_rotella_sui_minuti", lambda: g.rotella(928, 421, True, 3), MINUTI)
        passo("07_linguetta_rotta", lambda: g.premi(826, 61), SCHERMO)
        passo("08_linguetta_meteo", lambda: g.premi(916, 61), SCHERMO)
        passo("09_righello", lambda: g.premi(102, 468), VASSOIO)
        passo("10_estremo", lambda: g.premi(560, 160), SCHERMO, 0.3)
        passo("11_righello_posato", lambda: g.premi(102, 468), VASSOIO)
        passo("12_punto_di_rotta", lambda: (g.premi(*al_centro(tasto(7))), g.premi(520, 150)), FOGLIO, 0.1)
        passo("13_matita_sul_foglio", lambda: g.trascina(300, 380, 1, 1), STRISCIA)
        passo("14_fondale", lambda: g.premi(*al_centro(tasto(10))), FOGLIO, 20.0)
        passo("15_fondale_chiuso", lambda: g.premi(*al_centro(tasto(10))), FOGLIO, 20.0)
        passo("16_armi", lambda: g.tasto("F7", dopo=2.5), FOGLIO, 10.0, larga=False)
        passo("17_carta", lambda: g.tasto("F6", dopo=2.5), FOGLIO, 10.0)
        if not g.vivo():
            rossi.append("il gioco e' uscito")
    finally:
        g.chiudi()
    print("rossi:", ", ".join(rossi) if rossi else "nessuno")
    return 1 if rossi else 0


sys.exit(main())
