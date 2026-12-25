"""Il Sonar a 960x540 nella finestra vera, col mouse: clic, rotella e sfera, mandati alla sola finestra del gioco.

Ogni passo fotografa la finestra e controlla che la zona giusta sia cambiata (e che le altre stazioni restino 640x480).
Uso: prova_finestra.py BINARIO USCITA [argomenti del gioco...]   rc 0 se tutti i passi vanno. Scritto il 24/12/2026 (principale).
"""
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gioco_largo import GiocoLargo, diff  # noqa: E402

CASCATA, LOFAR, FASCIO = (62, 106, 360, 206), (519, 150, 402, 92), (30, 316, 80, 16)
CAMPI, TASTO6 = (150, 316, 300, 16), (14, 421, 62, 36)


def main():
    binario, uscita, *resto = sys.argv[1:]
    os.makedirs(uscita, exist_ok=True)
    g = GiocoLargo(os.path.abspath(binario), *(resto or ["--missione", "SCENE5A", "--seme", "3", "--regola", "simulazione", "--stazione", "8"]),
                   casa=os.path.abspath(uscita) + "/casa")
    rossi = []
    try:
        fino = time.time() + 60
        while time.time() < fino and not g.e_larga(g.foto()):
            time.sleep(0.5)
        time.sleep(12)   # qualche riga di cascata

        def passo(nome, azione, zona, minimo=1.0):
            prima = g.larga()
            azione()
            im = g.foto()
            dopo = g.larga(im)
            dopo.save(f"{uscita}/{nome}.png")
            d = diff(prima, dopo, zona)
            ok = d >= minimo and g.e_larga(im)
            print(f"{'ok   ' if ok else 'ROSSO'} {nome}: {d:.1f}% della zona cambiato", flush=True)
            if not ok:
                rossi.append(nome)

        passo("01_fascio_dal_clic", lambda: g.premi(62 + 200, 200), FASCIO)
        passo("02_rotella_sui_rilevamenti", lambda: g.rotella(62 + 200, 200, True, 3), FASCIO)
        passo("03_rotella_sul_lofar", lambda: g.rotella(720, 200, True, 2), LOFAR)
        passo("04_clic_sul_lofar", lambda: g.premi(650, 200), LOFAR, 0.2)
        passo("05_sfera_trascinata", lambda: g.trascina(732, 432, 30, -14), LOFAR, 0.2)
        passo("06_sfera_un_colpo", lambda: g.premi(732, 432), (218, 421, 62, 36))
        passo("07_tasto_del_fascio", lambda: g.premi(45, 440), TASTO6)
        passo("08_campo_tetto", lambda: g.premi(226, 324), CAMPI)
        passo("09_spia_tb16", lambda: g.premi(217, 17), (190, 6, 56, 22))
        passo("10_libreria", lambda: g.premi(45, 482), CASCATA, 3.0)
        passo("11_libreria_chiusa", lambda: g.premi(45, 482), CASCATA, 3.0)
        g.tasto("F7", dopo=1.5)
        im = g.foto()
        im.save(f"{uscita}/12_armi.png")
        ok = not g.e_larga(im)
        print(f"{'ok   ' if ok else 'ROSSO'} 12_armi: la tela torna 640x480", flush=True)
        if not ok:
            rossi.append("12_armi")
        g.tasto("F8", dopo=1.5)
        im = g.foto()
        im.save(f"{uscita}/13_sonar.png")
        ok = g.e_larga(im)
        print(f"{'ok   ' if ok else 'ROSSO'} 13_sonar: la tela torna larga", flush=True)
        if not ok:
            rossi.append("13_sonar")
        if not g.vivo():
            rossi.append("il gioco e' uscito")
    finally:
        g.chiudi()
    print("rossi:", ", ".join(rossi) if rossi else "nessuno")
    return 1 if rossi else 0


sys.exit(main())
