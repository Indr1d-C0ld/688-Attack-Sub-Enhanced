"""La sala radio a 960x540 nella finestra vera, col mouse: tasti, leve, linguette, selettore, guardia, carta, ESM, ritardo.

Ogni passo fotografa la finestra e controlla che la zona giusta sia cambiata. rc 0 se tutti i passi vanno.
Uso: prova_finestra.py BINARIO USCITA [argomenti del gioco...]                      Scritto il 24/12/2026 (principale).
"""
import math
import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sonar_largo"))
from gioco_largo import GiocoLargo, diff  # noqa: E402

# le zone di app/radio_larga_posti.hpp
SCHERMO_ESM, LISTA, ANTENNE, LEVE = (24, 70, 172, 110), (18, 224, 276, 72), (12, 326, 196, 92), (218, 384, 78, 30)
CARTA, SCHERMO, TIPI, GUARDIA = (334, 44, 292, 252), (666, 50, 276, 140), (714, 358, 129, 51), (902, 356, 44, 78)
RITARDO, DURATA, SELETTORE = (874, 471, 34, 19), (728, 415, 40, 19), (660, 366, 48, 50)


def tasto(n):   # quattro file da cinque
    return 318 + 65 * (n % 5), 374 + 33 * (n // 5), 61, 28


def al_centro(z):
    return z[0] + z[2] // 2, z[1] + z[3] // 2


def tipo(k):   # il numero attorno al selettore
    a = math.radians(-60 + 24 * k)
    return round(684 + math.sin(a) * 26), round(392 - math.cos(a) * 26)


def main():
    binario, uscita, *resto = sys.argv[1:]
    os.makedirs(uscita, exist_ok=True)
    g = GiocoLargo(os.path.abspath(binario), *(resto or ["--missione", "SCENE1A", "--seme", "7", "--regola", "simulazione", "--stazione", "2"]),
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

        passo("01_tasto_giu", lambda: g.premi(*al_centro(tasto(11)), dopo=0.1), tasto(11), 0.0)   # SCENE1A comincia a quota periscopica
        passo("02_leva_antenna", lambda: (g.premi(236, 399), time.sleep(3)), LEVE)
        passo("03_leva_filo", lambda: (g.premi(278, 399), time.sleep(22)), ANTENNE, 0.15)
        for k, nome in enumerate(("in_onda", "antenne", "intelligence", "inviati")):
            passo(f"{4 + k:02d}_foglio_{nome}", lambda: g.tasto("Tab", dopo=1.0), SCHERMO)
        passo("08_linguetta", lambda: g.premi(692, 58), SCHERMO)
        passo("09_selettore_numero", lambda: g.premi(*tipo(4)), TIPI, 5.0)
        passo("10_selettore_rotella", lambda: g.rotella(684, 392, False, 2), SELETTORE)
        passo("11_nome_del_rapporto", lambda: g.premi(745, 365), TIPI, 5.0)
        passo("12_ritardo", lambda: g.rotella(931, 480, True, 2), RITARDO, 3.0)
        passo("13_ritardo_clic", lambda: g.premi(926, 480), RITARDO, 3.0)
        passo("14_guardia_aperta", lambda: g.premi(924, 395), GUARDIA, 10.0)
        passo("15_guardia_premuta", lambda: g.premi(924, 395), GUARDIA, 0.0)                 # trasmette e si richiude
        passo("16_guardia_riaperta", lambda: (time.sleep(3), g.premi(924, 395)), GUARDIA, 0.0)
        passo("16_guardia_da_sola", lambda: time.sleep(10), GUARDIA, 10.0)
        passo("17_secondi", lambda: g.rotella(280, 194, True, 1), SCHERMO_ESM, 0.5)
        passo("18_carta_giu", lambda: g.rotella(480, 170, False, 3, dopo=1.0), CARTA, 2.0)
        passo("19_messaggio", lambda: g.premi(480, 170), CARTA, 0.0)
        passo("20_registro", lambda: g.premi(*al_centro(tasto(19))), (300, 100, 360, 300), 5.0)
        passo("21_registro_via", lambda: g.premi(*al_centro(tasto(19))), (300, 100, 360, 300), 5.0)
        passo("22_armi", lambda: g.tasto("F7", dopo=2.5), CARTA, 10.0, larga=False)
        passo("23_radio", lambda: g.tasto("F2", dopo=2.5), CARTA, 10.0)
        if not g.vivo():
            rossi.append("il gioco e' uscito")
    finally:
        g.chiudi()
    print("rossi:", ", ".join(rossi) if rossi else "nessuno")
    return 1 if rossi else 0


sys.exit(main())
