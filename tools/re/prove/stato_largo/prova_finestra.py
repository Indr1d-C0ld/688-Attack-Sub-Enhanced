"""Il quadro del controllo danni a 960x540 nella finestra vera, col mouse: spaccato, lente, porte, sistemi, tasti, fogli.

Ogni passo fotografa la finestra e controlla che la zona giusta sia cambiata. rc 0 se tutti i passi vanno.
Uso: prova_finestra.py BINARIO USCITA [argomenti del gioco...]                      Scritto il 25/12/2026 (principale).
"""
import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sonar_largo"))
from gioco_largo import GiocoLargo, diff  # noqa: E402

# le zone di app/stato_largo_posti.hpp
VETRO, LENTE, SISTEMI, SCHERMO = (16, 46, 928, 196), (18, 264, 292, 136), (336, 274, 288, 127), (650, 385, 292, 104)


def tasto(n):   # tre file da cinque
    return 332 + 60 * (n % 5), 415 + 31 * (n // 5), 56, 27


def porta(c):
    return 645 + 103 * c, 353, 96, 13


def riga(k):
    return 336, 283 + 9 * k, 288, 9


def al_centro(z):
    return z[0] + z[2] // 2, z[1] + z[3] // 2


def main():
    binario, uscita, *resto = sys.argv[1:]
    os.makedirs(uscita, exist_ok=True)
    g = GiocoLargo(os.path.abspath(binario), *(resto or ["--missione", "SCENE1A", "--seme", "7", "--regola", "simulazione", "--stazione", "3", "--urto-giocatore", "200,20,90"]),
                   casa=os.path.abspath(uscita) + "/casa")
    rossi = []
    try:
        fino = time.time() + 90
        while time.time() < fino and not g.e_larga(g.foto()):
            time.sleep(0.5)
        time.sleep(4)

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

        passo("01_spaccato_macchine", lambda: g.premi(280, 180), LENTE, 10.0)
        passo("02_spaccato_reattore", lambda: g.premi(420, 180), LENTE, 10.0)
        passo("03_tab", lambda: g.tasto("Tab", dopo=1.0), LENTE, 10.0)
        passo("04_lente_rotella", lambda: g.rotella(160, 330, False, 1), LENTE, 10.0)
        passo("05_sistema", lambda: g.premi(*al_centro(riga(8))), riga(8), 10.0)
        passo("06_sistema_in_cima", lambda: g.premi(*al_centro(riga(8))), SISTEMI, 1.0)
        passo("07_sistemi_rotella", lambda: g.rotella(480, 340, False, 3), SISTEMI, 1.0)
        passo("08_tasto_in_cima", lambda: g.premi(*al_centro(tasto(3))), SISTEMI, 1.0)
        for k, nome in enumerate(("squadre", "scafo", "impianti", "storico")):
            passo(f"{9 + k:02d}_foglio_{nome}", lambda: g.tasto("5", dopo=1.0), SCHERMO)
        passo("13_linguetta", lambda: g.premi(680, 393), SCHERMO)
        passo("14_porta_sgombero", lambda: g.premi(*al_centro(porta(2)), dopo=1.5), VETRO, 0.3)
        passo("15_porta_chiusa", lambda: g.premi(*al_centro(porta(2)), dopo=1.5), porta(2), 20.0)
        passo("16_porta_riaperta", lambda: g.premi(*al_centro(porta(2)), dopo=1.5), porta(2), 20.0)
        passo("17_emersione_conferma", lambda: g.premi(*al_centro(tasto(6)), dopo=1.0), tasto(6), 20.0)
        passo("18_emersione_scade", lambda: time.sleep(5), tasto(6), 20.0)
        passo("19_registro", lambda: g.premi(*al_centro(tasto(14))), (300, 120, 360, 280), 5.0)
        passo("20_registro_via", lambda: g.premi(*al_centro(tasto(14))), (300, 120, 360, 280), 5.0)
        passo("21_manovra", lambda: g.premi(*al_centro(tasto(13)), dopo=2.5), VETRO, 10.0)
        passo("22_stato", lambda: g.tasto("F3", dopo=2.5), VETRO, 10.0)
        passo("23_armi", lambda: g.tasto("F7", dopo=2.5), VETRO, 10.0, larga=False)
        if not g.vivo():
            rossi.append("il gioco e' uscito")
    finally:
        g.chiudi()
    print("rossi:", ", ".join(rossi) if rossi else "nessuno")
    return 1 if rossi else 0


sys.exit(main())
