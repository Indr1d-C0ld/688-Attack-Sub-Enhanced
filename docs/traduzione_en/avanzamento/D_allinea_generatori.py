#!/usr/bin/env python3
"""Riallinea i generatori C++ delle missioni all'inglese corretto da D nei file .lua.

I .lua di data/missioni/libreria e data/missioni/prove sono scritti da engine/strumenti/libreria_missioni.cpp e
engine/strumenti/scene_interazioni.cpp, che contengono le stesse stringhe inglesi. Questo script cambia nei due
generatori ogni letterale C++ uguale a un "inglese vecchio" di D_cambi_en.tsv con l'"inglese nuovo" (anche se il
letterale e' spezzato su piu' righe), cosi' rifare la libreria non riporta indietro la traduzione.

Uso: python3 docs/traduzione_en/avanzamento/D_allinea_generatori.py [--scrivi]
     senza --scrivi mostra solo che cosa cambierebbe. I file del motore sono della sessione A: lo lancia A.
"""
import re
import sys
from pathlib import Path

RADICE = Path(__file__).resolve().parents[3]
GENERATORI = {"libreria": RADICE / "engine/strumenti/libreria_missioni.cpp",
              "prove": RADICE / "engine/strumenti/scene_interazioni.cpp"}
CAMBI = Path(__file__).with_name("D_cambi_en.tsv")


def cpp(s):
    return s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n")


def main(scrivi):
    per_file = {}
    for r in CAMBI.read_text(encoding="utf-8").splitlines():
        if not r or r.startswith("#"):
            continue
        cart, vecchio, nuovo = r.split("\t")
        if cart in GENERATORI:
            per_file.setdefault(cart, []).append((vecchio.replace("\\n", "\n"), nuovo.replace("\\n", "\n")))
    errori = 0
    for cart, cambi in per_file.items():
        f = GENERATORI[cart]
        testo = f.read_text(encoding="utf-8")
        n = 0
        for vecchio, nuovo in cambi:
            esatto = '"' + cpp(vecchio) + '"'
            if esatto in testo:
                k = testo.count(esatto)
                testo = testo.replace(esatto, '"' + cpp(nuovo) + '"')
                n += k
                continue
            # letterale spezzato: "abc " \n   "def"
            pat = '"' + "".join(re.escape(c) + r'(?:"\s*")?' for c in cpp(vecchio)) + '"'
            m = list(re.finditer(pat, testo))
            if not m:
                print("NON TROVATO in %s: %s" % (f.name, vecchio[:90]))
                errori += 1
                continue
            for x in reversed(m):
                testo = testo[:x.start()] + '"' + cpp(nuovo) + '"' + testo[x.end():]
            n += len(m)
            print("letterale spezzato riunito in %s: %s" % (f.name, nuovo[:70]))
        print("%s: %d letterali da cambiare" % (f.relative_to(RADICE), n))
        if scrivi:
            f.write_text(testo, encoding="utf-8")
    if not scrivi:
        print("(prova: nessun file scritto; con --scrivi li cambia)")
    return 1 if errori else 0


if __name__ == "__main__":
    sys.exit(main("--scrivi" in sys.argv))
