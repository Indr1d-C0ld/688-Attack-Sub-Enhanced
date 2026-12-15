#!/usr/bin/env python3
"""Controllo meccanico della traduzione B2b: confronta un capitolo italiano del volume 2 con la sua versione inglese.

Uso: python3 docs/traduzione_en/avanzamento/B2b_controllo.py [D1 E6 ...]   (senza argomenti: tutti i file di B2b)

Segnala: titoli con numeri diversi, segnaposto generati diversi o col contenuto cambiato, blocchi di codice, figure,
span di codice e numeri che non tornano, virgolette «», parole italiane rimaste fuori dal codice e dai segnaposto.
"""
import re
import sys
from collections import Counter
from pathlib import Path

RADICE = Path(__file__).resolve().parents[3]
IT = RADICE / "docs/manuale_enhanced/2_riferimento"
EN = RADICE / "docs/manuale_enhanced_en/2_riferimento"

GEN = re.compile(r"<!-- generato: (\S+) -->.*?<!-- fine: \1 -->", re.S)
FENCE = re.compile(r"^```.*?^```", re.S | re.M)
SPAN = re.compile(r"`[^`\n]+`")
IMG = re.compile(r"!\[[^\]]*\]\(([^)]+)\)")
NUM = re.compile(r"(?<![\w.])\d+(?:[.,]\d+)?(?![\w])")
ITALIANO = re.compile(
    r"\b(il|lo|gli|della|delle|dello|degli|nella|nelle|nel|che|non|con|sono|alla|alle|una|uno|"
    r"quando|anche|dove|questo|questa|ogni|più|già|perché|così|solo|sotto|sopra|fra|tra)\b"
)


def titoli(s):
    out = []
    for r in s.splitlines():
        m = re.match(r"^(#{1,6})\s+([A-Z]?\d+(?:\.\d+)*\.?)?", r)
        if m:
            out.append((len(m.group(1)), (m.group(2) or "").rstrip(".")))
    return out


def senza_codice(s):
    s = GEN.sub(" ", s)
    s = FENCE.sub(" ", s)
    s = SPAN.sub(" ", s)
    return s


INGLESE = [False]


def numeri(s):
    s = senza_codice(s)
    if INGLESE[0]:
        s = re.sub(r"(?<=\d),(?=\d{3}(?!\d))", "", s)   # 1,000 → 1000 nell'inglese
    else:
        s = re.sub(r"(?<=\d)[. ](?=\d{3}(?![\d.]))", "", s)   # 1.000 e 1 000 → 1000 nell'italiano
    return Counter(n.replace(",", ".") for n in NUM.findall(s))


def controlla(sigla):
    it = sorted(IT.glob(f"{sigla}_*.md")) or sorted(IT.glob(f"{sigla}.md"))
    if not it:
        return [f"{sigla}: file italiano non trovato"]
    fi = it[0]
    fe = EN / fi.name
    if not fe.exists():
        return [f"{fi.name}: manca la versione inglese"]
    a, b = fi.read_text(), fe.read_text()
    p = []
    ta, tb = titoli(a), titoli(b)
    if ta != tb:
        diff = [(x, y) for x, y in zip(ta, tb) if x != y][:5]
        p.append(f"titoli: {len(ta)} it, {len(tb)} en; primi diversi: {diff}")
    ga, gb = GEN.findall(a), GEN.findall(b)
    if ga != gb:
        p.append(f"segnaposto: it {ga}, en {gb}")
    else:
        ca = [m.group(0) for m in GEN.finditer(a)]
        cb = [m.group(0) for m in GEN.finditer(b)]
        if ca != cb:
            p.append("segnaposto: il contenuto generato è cambiato (deve restare quello italiano, intatto)")
    if len(FENCE.findall(a)) != len(FENCE.findall(b)):
        p.append(f"blocchi di codice: it {len(FENCE.findall(a))}, en {len(FENCE.findall(b))}")
    if IMG.findall(a) != IMG.findall(b):
        p.append(f"figure: it {IMG.findall(a)}, en {IMG.findall(b)}")
    def norma(x):   # le formule col punto decimale e la virgola fra gli argomenti sono la convenzione inglese
        return re.sub(r"(\d),(\d)", r"\1.\2", x).replace("; ", ", ")
    sa = Counter(norma(x) for x in SPAN.findall(GEN.sub(" ", a)))
    sb = Counter(norma(x) for x in SPAN.findall(GEN.sub(" ", b)))
    mancano = sa - sb
    if mancano:
        p.append(f"span di codice mancanti o cambiati ({sum(mancano.values())}): {list(mancano)[:12]}")
    INGLESE[0] = False
    na = numeri(a)
    INGLESE[0] = True
    nb = numeri(b)
    meno, piu = na - nb, nb - na
    if meno or piu:
        p.append(f"numeri: mancano {dict(list(meno.items())[:15])}; in più {dict(list(piu.items())[:15])}")
    bg = GEN.sub(" ", b)
    if "«" in bg or "»" in bg:
        p.append(f"virgolette «» rimaste fuori dai segnaposto: {bg.count('«')}")
    resto = senza_codice(b)
    ital = [m.group(0) for m in ITALIANO.finditer(resto)]
    if len(ital) > 3:
        righe = [r for r in resto.splitlines() if len(ITALIANO.findall(r)) >= 2][:5]
        p.append(f"parole italiane fuori dal codice: {len(ital)}; righe: {righe}")
    return [f"{fi.name}: {x}" for x in p] or [f"{fi.name}: ok"]


def main():
    sigle = sys.argv[1:] or [f.name.split("_")[0] for f in sorted(IT.glob("[DEF]*.md"))] + ["SCHEMA_AUTORI"]
    for s in sigle:
        for r in controlla(s):
            print(r)


if __name__ == "__main__":
    main()
