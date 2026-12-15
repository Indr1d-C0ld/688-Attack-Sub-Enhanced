"""Le scritte dello schermo citate nel manuale inglese (volumi 1 e 4) contro il catalogo di A (fa fede il gioco).

Per ogni testo fra «» del manuale italiano (fuori dai blocchi generati) che è una chiave del catalogo
(data/motore/lingua/en/*.tsv, anche senza maiuscole, punto finale e segnaposto {…}), controlla che il capitolo inglese
contenga l'inglese del catalogo. Elenca quelle che mancano, con la resa scritta dai traduttori (termini_bN.md) se c'è.

Uso: python3 scritte_catalogo.py [--tsv]   (--tsv: righe file<TAB>italiano<TAB>catalogo<TAB>resa dei traduttori)
"""
import pathlib
import re
import sys

QUI = pathlib.Path(__file__).resolve().parent
RADICE = QUI.parents[2]
CATALOGO = RADICE / "data" / "motore" / "lingua" / "en"
GEN = re.compile(r"<!-- generato: ([a-z0-9_]+) -->\n.*?<!-- fine: \1 -->", re.S)


def norma(s):
    s = re.sub(r"\{[A-Z_0-9]*\}", "", s)
    s = re.sub(r"\\n", " ", s)
    return re.sub(r"[\s.,:;!…]+$", "", re.sub(r"\s+", " ", s)).strip().lower()


def catalogo():
    c = {}
    for f in sorted(CATALOGO.glob("*.tsv")):
        for r in f.read_text(encoding="utf-8").splitlines():
            if r.startswith("#") or "\t" not in r:
                continue
            p = r.split("\t")
            if len(p) >= 2 and p[1].strip() and len(norma(p[0])) >= 3:
                c.setdefault(norma(p[0]), (p[0], p[1], f.name))
    return c


def rese_traduttori():
    r = {}
    for f in QUI.glob("termini_b*.md"):
        for riga in f.read_text(encoding="utf-8").splitlines():
            celle = [x.strip() for x in riga.strip().strip("|").split("|")]
            if len(celle) >= 2:
                for it in re.findall(r"«([^»]+)»", celle[0]) or [celle[0]]:
                    r.setdefault(norma(it), celle[1])
    return r


def main():
    cat, rese = catalogo(), rese_traduttori()
    mancanti = []
    for vol in ("1_uso", "4_tattiche"):
        for it_f in sorted((RADICE / "docs/manuale_enhanced" / vol).glob("*.md")):
            it = GEN.sub("", it_f.read_text(encoding="utf-8"))
            en = GEN.sub("", (RADICE / "docs/manuale_enhanced_en" / vol / it_f.name).read_text(encoding="utf-8"))
            en_n = re.sub(r"\s+", " ", en).lower()
            visti = set()
            for q in re.findall(r"«([^»]{2,120})»", it):
                k = norma(q)
                if k in visti or k not in cat:
                    continue
                visti.add(k)
                atteso = norma(cat[k][1])
                if atteso and atteso not in en_n:
                    mancanti.append((f"{vol}/{it_f.name}", q, cat[k][1], rese.get(k, "")))
    if "--tsv" in sys.argv:
        for m in mancanti:
            print("\t".join(m))
    else:
        for f, q, c, r in mancanti:
            print(f"{f}: «{q}» → catalogo “{c}”" + (f" (traduttori: {r})" if r else ""))
    print(f"{len(mancanti)} scritte da allineare", file=sys.stderr)


if __name__ == "__main__":
    main()
