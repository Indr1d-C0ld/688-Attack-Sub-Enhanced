"""La Manovra a 960x540 nella finestra vera, col mouse: quadranti, telegrafo, cloche trascinate, manopole, leve, linguette, tasti.

Ogni passo fotografa la finestra e controlla che la zona giusta sia cambiata. rc 0 se tutti i passi vanno.
Uso: prova_finestra.py BINARIO USCITA [argomenti del gioco...]                      Scritto il 24/12/2026 (principale).
"""
import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sonar_largo"))
from gioco_largo import GiocoLargo, diff  # noqa: E402

# le zone di app/manovra_larga_posti.hpp
SCHERMO, TELEGRAFO, TIMONE = (708, 50, 234, 140), (715, 238, 130, 130), (438, 196, 84, 84)
ROTTA_ORD, QUOTA_ORD, ANGOLO, NODI_ORD = (438, 366, 48, 22), (438, 412, 48, 22), (438, 458, 48, 22), (896, 246, 46, 19)
CLOCHE_SX, CLOCHE_DX, LEVA, APERTURE = (285, 340, 130, 100), (545, 340, 130, 100), (20, 50, 40, 70), (12, 268, 250, 104)


def tasto(n):   # otto al quadro delle casse, dodici a destra
    return (12 + 62 * (n % 4), 438 + 35 * (n // 4), 58, 28) if n < 8 else (702 + 62 * ((n - 8) % 4), 402 + 36 * ((n - 8) // 4), 58, 28)


def al_centro(z):
    return z[0] + z[2] // 2, z[1] + z[3] // 2


def main():
    binario, uscita, *resto = sys.argv[1:]
    os.makedirs(uscita, exist_ok=True)
    g = GiocoLargo(os.path.abspath(binario), *(resto or ["--missione", "SCENE5A", "--seme", "7", "--regola", "simulazione", "--stazione", "4", "--ora", "11"]),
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

        passo("01_telegrafo", lambda: (g.premi(832, 309), time.sleep(1)), TELEGRAFO)
        passo("02_quadrante_quota", lambda: (g.premi(619, 65), time.sleep(1)), QUOTA_ORD)
        passo("03_bussola", lambda: (g.premi(520, 110), time.sleep(1)), ROTTA_ORD)
        passo("04_linguetta_ordini", lambda: g.premi(785, 58), SCHERMO)
        passo("05_cloche_destra", lambda: (g.trascina(660, 400, -30, 50), time.sleep(3)), CLOCHE_DX, 5.0)
        passo("06_mozzo", lambda: (g.premi(610, 402), time.sleep(4)), CLOCHE_DX, 5.0)
        passo("07_cloche_sinistra", lambda: (g.trascina(347, 400, 0, -40), time.sleep(2)), QUOTA_ORD)
        passo("08_manopola_rotta", lambda: g.rotella(507, 377, True, 3, dopo=1.5), ROTTA_ORD)
        passo("09_manopola_quota", lambda: g.rotella(507, 423, True, 2, dopo=1.5), QUOTA_ORD)
        passo("10_manopola_angolo", lambda: (g.premi(515, 469), time.sleep(1)), ANGOLO)
        passo("11_velocita", lambda: (g.rotella(341, 110, True, 2, dopo=1.5)), NODI_ORD)
        passo("12_indicatore_timone", lambda: (g.premi(510, 220), time.sleep(3)), TIMONE)
        passo("13_tasto_centro", lambda: (g.premi(*al_centro(tasto(13))), time.sleep(4)), TIMONE)
        passo("14_foglio_rotella", lambda: g.rotella(825, 120, False, 1), SCHERMO)
        passo("15_leva_un_clic", lambda: g.premi(40, 62), LEVA, 0.0)
        passo("16_leva_tirata", lambda: (g.trascina(40, 62, 0, 46), time.sleep(2)), LEVA, 5.0)
        passo("17_sfoghi", lambda: (time.sleep(25), g.premi(*al_centro(tasto(0)))), APERTURE)
        passo("18_registro", lambda: g.premi(*al_centro(tasto(19))), (300, 100, 360, 300), 5.0)
        passo("19_registro_via", lambda: g.premi(*al_centro(tasto(19))), (300, 100, 360, 300), 5.0)
        passo("20_armi", lambda: g.tasto("F7", dopo=2.5), CLOCHE_SX, 10.0, larga=False)
        passo("21_manovra", lambda: g.tasto("F4", dopo=2.5), CLOCHE_SX, 10.0)
        if not g.vivo():
            rossi.append("il gioco e' uscito")
    finally:
        g.chiudi()
    print("rossi:", ", ".join(rossi) if rossi else "nessuno")
    return 1 if rossi else 0


sys.exit(main())
