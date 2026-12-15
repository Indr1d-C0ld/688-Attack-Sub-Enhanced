"""Inserisce nel file inglese i blocchi generati copiati byte per byte dall'italiano (batch b6).

Uso: python3 innesta_generati_b6.py <bozza> <vol>/<file>.md
La bozza contiene righe segnaposto `@@GEN nome@@`; il risultato va in docs/manuale_enhanced_en/<vol>/<file>.md.
"""
import pathlib
import re
import sys

RADICE = pathlib.Path(__file__).resolve().parents[3]
GEN = re.compile(r"<!-- generato: ([a-z0-9_]+) -->\n.*?<!-- fine: \1 -->", re.S)

bozza, rel = pathlib.Path(sys.argv[1]), sys.argv[2]
it = (RADICE / "docs" / "manuale_enhanced" / rel).read_text(encoding="utf-8")
blocchi = {m.group(1): m.group(0) for m in GEN.finditer(it)}
testo = bozza.read_text(encoding="utf-8")
usati = set()


def sostituisci(m):
    usati.add(m.group(1))
    return blocchi[m.group(1)]


testo = re.sub(r"^@@GEN ([a-z0-9_]+)@@$", sostituisci, testo, flags=re.M)
if usati != set(blocchi):
    sys.exit(f"blocchi non usati o in più: {sorted(set(blocchi) ^ usati)}")
(RADICE / "docs" / "manuale_enhanced_en" / rel).write_text(testo, encoding="utf-8")
print("ok", rel, sorted(usati))
