"""Il Periscopio a 960x540 nella finestra vera, col mouse: tasti, vista trascinata, rotella, maniglie, nastro, cerchio, stadimetro.

Ogni passo fotografa la finestra e controlla che la zona giusta sia cambiata. rc 0 se tutti i passi vanno.
Uso: prova_finestra.py BINARIO USCITA [argomenti del gioco...]                      Scritto il 24/12/2026 (principale).
"""
import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sonar_largo"))
from gioco_largo import GiocoLargo, diff  # noqa: E402

# le zone di app/periscopio_largo_posti.hpp
VISTA, NASTRO, SCHERMO = (340, 150, 280, 270), (262, 40, 436, 30), (17, 51, 200, 120)
RILEVAMENTO, ELEVAZIONE, INGRANDIMENTO = (14, 412, 88, 32), (66, 365, 44, 19), (850, 365, 44, 19)
ALTEZZA, ANGOLO, LIBRETTO = (900, 162, 46, 19), (900, 204, 46, 19), (12, 60, 210, 300)


def tasto(n):   # i dodici cappucci
    return (738 + 54 * (n % 4), 402 + 36 * (n // 4), 48, 28)


def al_centro(z):
    return z[0] + z[2] // 2, z[1] + z[3] // 2


def main():
    binario, uscita, *resto = sys.argv[1:]
    os.makedirs(uscita, exist_ok=True)
    tasti = os.path.abspath(uscita) + "/tasti.toml"   # la guida non manda le combinazioni: la quota periscopica su F12
    with open(tasti, "w") as f:
        f.write('[tasti]\nquota_periscopica = "F12"\n')
    g = GiocoLargo(os.path.abspath(binario), *(resto or ["--missione", "SCENE1A", "--seme", "7", "--regola", "simulazione", "--stazione", "5", "--tasti", tasti]),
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

        passo("01_quota_periscopica", lambda: (g.tasto("F12", dopo=70.0)), SCHERMO)
        passo("02_su", lambda: (g.premi(*al_centro(tasto(1))), time.sleep(9)), VISTA, 20.0)
        passo("03_trascina", lambda: g.trascina(480, 300, 90, 20), RILEVAMENTO)
        passo("04_rotella", lambda: g.rotella(480, 300, True, 1), INGRANDIMENTO)
        passo("05_maniglia", lambda: g.premi(746, 374), INGRANDIMENTO)
        passo("06_nastro", lambda: (g.premi(640, 46), time.sleep(1)), RILEVAMENTO)
        passo("07_cerchio", lambda: (g.premi(120, 250), time.sleep(4)), RILEVAMENTO)
        passo("08_quadrante", lambda: (g.premi(175, 440), time.sleep(1)), ELEVAZIONE)
        passo("09_quadrante_zero", lambda: (g.premi(190, 485), time.sleep(1)), ELEVAZIONE)
        passo("10_linguetta_contatti", lambda: g.premi(95, 59), SCHERMO)
        passo("11_altezza", lambda: g.rotella(850, 223, True, 3), ALTEZZA)
        passo("12_stadimetro", lambda: g.premi(780, 329), ANGOLO)
        passo("13_volantino", lambda: g.rotella(814, 223, True, 3), ANGOLO)
        passo("14_misura", lambda: g.premi(780, 329), ANGOLO)
        passo("15_filtro", lambda: g.premi(278, 473), VISTA, 5.0)
        passo("16_type18", lambda: (g.premi(210, 17), time.sleep(16)), NASTRO, 0.0)
        passo("17_tv", lambda: (g.premi(698, 473), g.premi(698, 473)), VISTA, 20.0)
        passo("18_libretto", lambda: g.premi(*al_centro(tasto(7))), LIBRETTO, 20.0)
        passo("19_libretto_via", lambda: g.premi(*al_centro(tasto(7))), LIBRETTO, 20.0)
        passo("20_armi", lambda: g.tasto("F7", dopo=2.5), VISTA, 10.0, larga=False)
        passo("21_periscopio", lambda: g.tasto("F5", dopo=2.5), VISTA, 10.0)
        if not g.vivo():
            rossi.append("il gioco e' uscito")
    finally:
        g.chiudi()
    print("rossi:", ", ".join(rossi) if rossi else "nessuno")
    return 1 if rossi else 0


sys.exit(main())
