"""Le figure SVG del manuale in inglese (B1, traduzione inglese, docs/31_traduzione_inglese.md).

Le figure vettoriali di docs/manuale_enhanced/figure (acustica/, riferimento/, schemi/) le disegnano gli script di
tools/manuale (figure_acustica.py, figure_riferimento.py, figure_schemi.py, figure_tattiche.py), con le scritte in
italiano dentro il codice. Qui non si ridisegnano: si prende l'SVG italiano già fatto e se ne voltano le scritte
(<text> e <title>) col dizionario tools/pdf/figure_en.json; i numeri senza parole passano da soli, con la virgola
decimale all'americana. Il risultato va in docs/manuale_enhanced_en/figure/ con lo stesso percorso, e il PDF inglese
(manuale_pdf.py --lingua en) lo preferisce all'italiano.

Rifatte le figure italiane, si rilancia questo script: una scritta nuova senza traduzione lo fa uscire con 1 e la
elenca (va aggiunta al dizionario).

Uso: python3 tools/pdf/figure_en.py [--controlla]
"""
import html
import json
import pathlib
import re
import sys

RADICE = pathlib.Path(__file__).resolve().parents[2]
IT = RADICE / "docs" / "manuale_enhanced" / "figure"
EN = RADICE / "docs" / "manuale_enhanced_en" / "figure"
DIZIONARIO = pathlib.Path(__file__).with_name("figure_en.json")
TESTO = re.compile(r"(<(text|title)\b[^>]*>)([^<]*)(</\2>)")
# una scritta senza parole da tradurre: numeri, unità, simboli
SOLO_NUMERI = re.compile(r"[\d\s.,:;+\-–−→×%°σαµ²³~±()/=·kmsHzdBPaOCPV_ₙₖt]*")


def numeri_all_americana(s):
    s = re.sub(r"(?<=\d)\.(?=\d{3}\b)", ",", s)    # 1.100 → 1,100
    return re.sub(r"(?<=\d),(?=\d)", ".", s) if not re.search(r"\d,\d{3}\b", s) else s


def traduci(s, diz, mancanti):
    if s in diz:
        return diz[s]
    if not s.strip() or SOLO_NUMERI.fullmatch(s):
        return numeri_all_americana(s)
    mancanti.add(s)
    return s


def main():
    controlla = "--controlla" in sys.argv[1:]
    diz = json.loads(DIZIONARIO.read_text(encoding="utf-8"))
    mancanti, fatte = set(), 0
    for sorg in sorted(IT.rglob("*.svg")):
        testo = sorg.read_text(encoding="utf-8")

        def sostituisci(m):
            originale = html.unescape(m.group(3))
            return m.group(1) + html.escape(traduci(originale, diz, mancanti), quote=False) + m.group(4)

        nuovo = TESTO.sub(sostituisci, testo)
        dest = EN / sorg.relative_to(IT)
        if not controlla:
            dest.parent.mkdir(parents=True, exist_ok=True)
            if not dest.exists() or dest.read_text(encoding="utf-8") != nuovo:
                dest.write_text(nuovo, encoding="utf-8")
        fatte += 1
    for s in sorted(mancanti):
        print("senza traduzione:", s)
    print(f"{fatte} figure SVG, {len(mancanti)} scritte senza traduzione")
    sys.exit(1 if mancanti else 0)


if __name__ == "__main__":
    main()
