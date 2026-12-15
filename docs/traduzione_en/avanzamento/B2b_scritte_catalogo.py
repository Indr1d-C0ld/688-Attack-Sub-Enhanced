"""Lo strumento di B1 (b1_lavoro/scritte_catalogo.py) applicato ai capitoli D-F del volume 2.

Per ogni testo fra «» del capitolo italiano (fuori dai blocchi generati) che è una chiave del catalogo di A,
controlla che il capitolo inglese contenga l'inglese del catalogo. Le rese dei traduttori vengono da termini_B2b.md.

Uso: python3 docs/traduzione_en/avanzamento/B2b_scritte_catalogo.py [--tsv]
"""
import pathlib
import re
import sys

QUI = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(QUI.parent / "b1_lavoro"))
import scritte_catalogo as b1  # noqa: E402

RADICE = QUI.parents[2]


def rese():
    r = {}
    for riga in (QUI.parent / "termini_B2b.md").read_text(encoding="utf-8").splitlines():
        celle = [x.strip() for x in riga.strip().strip("|").split("|")]
        if len(celle) >= 2:
            for it in re.findall(r"«([^»]+)»", celle[0]) or [celle[0]]:
                r.setdefault(b1.norma(it), celle[1])
    return r


def main():
    cat, rs = b1.catalogo(), rese()
    mancanti = []
    cartella = RADICE / "docs/manuale_enhanced/2_riferimento"
    for it_f in sorted(list(cartella.glob("[DEF]*.md")) + [cartella / "SCHEMA_AUTORI.md"]):
        it = b1.GEN.sub("", it_f.read_text(encoding="utf-8"))
        en = b1.GEN.sub("", (RADICE / "docs/manuale_enhanced_en/2_riferimento" / it_f.name).read_text(encoding="utf-8"))
        en_n = re.sub(r"\s+", " ", en).lower()
        visti = set()
        for q in re.findall(r"«([^»]{2,120})»", it):
            k = b1.norma(q)
            if k in visti or k not in cat:
                continue
            visti.add(k)
            atteso = b1.norma(cat[k][1])
            if atteso and atteso not in en_n:
                mancanti.append((it_f.name, q, cat[k][1], rs.get(k, "")))
    for f, q, c, r in mancanti:
        print("\t".join((f, q, c, r)) if "--tsv" in sys.argv else
              f"{f}: «{q}» → catalogo “{c}”" + (f" (traduttori: {r})" if r else ""))
    print(f"{len(mancanti)} scritte da allineare", file=sys.stderr)


if __name__ == "__main__":
    main()
