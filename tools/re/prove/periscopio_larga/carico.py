"""Quanto lavora il gioco col periscopio alzato: tempo di processore al secondo, nella finestra vera (100% = un nucleo pieno).
Uso: carico.py BINARIO CARTELLA [--consolle no]                                    24/12/2026, principale."""
import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sonar_largo"))
from gioco_largo import GiocoLargo  # noqa: E402

binario, cartella, *resto = sys.argv[1:]
os.makedirs(cartella, exist_ok=True)
with open(cartella + "/tasti.toml", "w") as f:
    f.write('[tasti]\nquota_periscopica = "F12"\n')
g = GiocoLargo(os.path.abspath(binario), "--missione", "SCENE1B", "--seme", "7", "--regola", "simulazione", "--stazione", "5", "--periscopio-su", "2", "--tasti", cartella + "/tasti.toml", *resto,
               casa=os.path.abspath(cartella) + "/casa")


def lavoro():
    v = open(f"/proc/{g.p.pid}/stat").read().rsplit(")", 1)[1].split()
    return (int(v[11]) + int(v[12])) / os.sysconf("SC_CLK_TCK")


try:
    time.sleep(12)
    for nome, azione in (("quota periscopica", lambda: g.tasto("F12", dopo=70)), ("alzato, 1,5x", lambda: g.tasto("2", dopo=10)), ("alzato, 6x", lambda: g.tasto("3", dopo=2))):
        azione()
        a, t = lavoro(), time.time()
        time.sleep(8)
        print(f"{nome}: {100 * (lavoro() - a) / (time.time() - t):.0f}%", flush=True)
    g.foto().save(cartella + "/carico.png")
finally:
    g.chiudi()
