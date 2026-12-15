"""Controllo meccanico di un capitolo del manuale inglese contro l'italiano (B1, traduzione inglese).

Uso: python3 controlla_traduzione.py <volume>/<file>.md [...]   (relativi a docs/manuale_enhanced)
     python3 controlla_traduzione.py --tutti 1_uso 4_tattiche

Confronta docs/manuale_enhanced/<x> e docs/manuale_enhanced_en/<x>: titoli (livello e numero), blocchi generati
(identici), figure, link ai file, tabelle (righe e colonne), rimandi (sigle, §, volumi, appendici); segnala i residui
italiani (virgolette «», STIMA, «capitolo», virgola decimale, parole italiane frequenti). Esce con 1 se trova errori.
"""
import collections
import pathlib
import re
import sys

RADICE = pathlib.Path(__file__).resolve().parents[3]
IT = RADICE / "docs" / "manuale_enhanced"
EN = RADICE / "docs" / "manuale_enhanced_en"
GEN = re.compile(r"<!-- generato: ([a-z0-9_]+) -->\n.*?<!-- fine: \1 -->", re.S)
FENCE = re.compile(r"^```.*?^```", re.S | re.M)
NUM = re.compile(r"^((?:[A-Z]\.)?\d+(?:\.\d+)*)\.?\s+\S|^([A-Z])\.\s+\S")
PAROLE_IT = re.compile(r"\b(della|delle|degli|dello|nella|nelle|sono|anche|quando|perché|questo|questa|però|"
                       r"il|lo|gli|che|non|per|con|una|uno|del|dal|sul|nel|alla|alle|più|si|ci|è)\b")


def senza_codice(t):
    t = GEN.sub("", t)
    t = FENCE.sub("", t)
    t = re.sub(r"`[^`\n]*`", "", t)
    t = re.sub(r"<!--.*?-->", "", t, flags=re.S)
    return t


def titoli(t):
    out = []
    for r in FENCE.sub("", t).splitlines():
        m = re.match(r"^(#{1,6})\s+(.*)$", r)
        if m:
            n = NUM.match(m.group(2))
            out.append((len(m.group(1)), (n.group(1) or n.group(2)) if n else None))
    return out


def tabelle(t):
    """[(righe, colonne)] di ogni tabella fuori dai blocchi generati"""
    out, righe, col = [], 0, 0
    for r in senza_codice_tab(t).splitlines() + [""]:
        if r.startswith("|"):
            if not righe:
                col = len(re.findall(r"(?<!\\)\|", r.strip())) - 1
            righe += 1
        elif righe:
            out.append((righe, col))
            righe = 0
    return out


def senza_codice_tab(t):
    return FENCE.sub("", GEN.sub("", t))


def rimandi(t, lingua):
    s = senza_codice(t)
    c = collections.Counter()
    for m in re.finditer(r"§\s?((?:[A-Z]\.)?\d+(?:\.\d+)*)", s):
        c["§" + m.group(1)] += 1
    for m in re.finditer(r"\b([A-F](?:1[0-3]|[1-9])|T(?:1[0-2]|[1-9]))\b", s):
        c["sigla " + m.group(1)] += 1
    vol = r"[Vv]olume" if lingua == "it" else r"Volume"
    for m in re.finditer(vol + r"\s+([1-4])\b", s):
        c["volume " + m.group(1)] += 1
    app = r"[Aa]ppendice" if lingua == "it" else r"Appendix"
    for m in re.finditer(app + r"\s+([A-Z])\b", s):
        c["appendice " + m.group(1)] += 1
    cap = r"(?:[Cc]apitol[oi]|cap\.)" if lingua == "it" else r"(?:[Cc]hapters?|ch\.)"
    for m in re.finditer(cap + r"\s+(\d{1,2}(?:\.\d+)*)", s):
        c["cap. " + m.group(1)] += 1
    return c


def controlla(rel):
    it_f, en_f = IT / rel, EN / rel
    errori, avvisi = [], []
    if not en_f.exists():
        return [f"manca {en_f}"], []
    it, en = it_f.read_text(encoding="utf-8"), en_f.read_text(encoding="utf-8")
    ti, te = titoli(it), titoli(en)
    if len(ti) != len(te):
        errori.append(f"titoli: {len(ti)} in italiano, {len(te)} in inglese")
    for k, (a, b) in enumerate(zip(ti, te)):
        if a != b:
            errori.append(f"titolo {k + 1}: italiano {a}, inglese {b}")
            break
    gi = {m.group(1): m.group(0) for m in GEN.finditer(it)}
    ge = {m.group(1): m.group(0) for m in GEN.finditer(en)}
    if set(gi) != set(ge):
        errori.append(f"blocchi generati: italiano {sorted(gi)}, inglese {sorted(ge)}")
    # il contenuto lo rigenera A in inglese (manuale.py --lingua en): qui si guarda solo che ci sia e che non sia vuoto
    for k in set(gi) & set(ge):
        if ge[k].count("\n") < 2:
            errori.append(f"blocco generato {k} vuoto")
        elif gi[k] == ge[k]:
            avvisi.append(f"blocco generato {k} ancora in italiano (lo rigenera A)")
    fi = re.findall(r"!\[[^\]]*\]\(([^)]+)\)", it)
    fe = re.findall(r"!\[[^\]]*\]\(([^)]+)\)", en)
    if fi != fe:
        errori.append(f"figure diverse: {sorted(set(fi) ^ set(fe)) or 'ordine'}")
    li = re.findall(r"\]\(([^)]+\.md(?:#[^)]*)?)\)", it)
    le = re.findall(r"\]\(([^)]+\.md(?:#[^)]*)?)\)", en)
    if collections.Counter(li) != collections.Counter(le):
        errori.append(f"link ai file diversi: {sorted(set(li) ^ set(le))}")
    tbi, tbe = tabelle(it), tabelle(en)
    if tbi != tbe:
        errori.append(f"tabelle (righe, colonne): italiano {tbi}, inglese {tbe}")
    ri, re_ = rimandi(it, "it"), rimandi(en, "en")
    if ri != re_:
        diff = []
        for k in sorted(set(ri) | set(re_)):
            if ri[k] != re_[k]:
                diff.append(f"{k}: it {ri[k]}, en {re_[k]}")
        avvisi.append("rimandi diversi (controllare la forma inglese): " + "; ".join(diff[:25]))
    s = senza_codice(en)
    for nome, schema in [("virgolette «»", r"[«»]"), ("STIMA", r"\bSTIMA\b"), ("«capitolo»", r"\b[Cc]apitol[oi]\b|\bcap\.\s"),
                         ("«volume» minuscolo", r"\bvolume\s+[1-4]\b"), ("«appendice»", r"\b[Aa]ppendice\b"),
                         ("«In arrivo»", r"In arrivo")]:
        n = len(re.findall(schema, s))
        if n:
            errori.append(f"{nome}: {n}")
    dec = re.findall(r"(?<![\d.,])\d+,\d{1,2}(?!\d)", s)
    if dec:
        avvisi.append(f"possibili virgole decimali: {dec[:10]}")
    righe_it = [r for r in s.splitlines() if len(PAROLE_IT.findall(r)) >= 3]
    if righe_it:
        avvisi.append(f"righe che sembrano italiane ({len(righe_it)}): " + " | ".join(r[:80] for r in righe_it[:5]))
    rap = len(s.split()) / max(1, len(senza_codice(it).split()))
    if not 0.8 <= rap <= 1.35:
        avvisi.append(f"parole inglese/italiano = {rap:.2f} (fuori da 0.8-1.35: manca o avanza qualcosa?)")
    return errori, avvisi


def main():
    a = sys.argv[1:]
    if a and a[0] == "--tutti":
        file = [f"{v}/{p.name}" for v in a[1:] for p in sorted((IT / v).glob("*.md"))]
    else:
        file = a
    male = False
    for rel in file:
        errori, avvisi = controlla(rel)
        stato = "ERRORI" if errori else ("avvisi" if avvisi else "ok")
        print(f"{rel}: {stato}")
        for e in errori:
            print("  E", e)
        for w in avvisi:
            print("  W", w)
        male |= bool(errori)
    sys.exit(1 if male else 0)


if __name__ == "__main__":
    main()
