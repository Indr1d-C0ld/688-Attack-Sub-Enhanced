#!/usr/bin/env python3
"""Controllo della traduzione D: i testi delle missioni (coppie { it = ..., en = ... }).

Uso: python3 docs/traduzione_en/avanzamento/D_controllo.py [--elenco FILE.tsv] [--severo] [file.lua ...]
     python3 docs/traduzione_en/avanzamento/D_controllo.py --applica correzioni.tsv [file.lua ...]
       (corregge solo le stringhe dopo `en =`; formato in applica())
     senza file: data/missioni/{libreria,obiettivi,radio,prove}/*.lua

Per ogni coppia con l'italiano non vuoto controlla:
  - l'inglese non vuoto, e diverso dall'italiano (salvo i testi senza lettere minuscole italiane: sigle, nomi);
  - le liste (briefing) con lo stesso numero di righe in it e in en;
  - gli stessi segnaposto ({COMANDANTE}, {}, {0}, %d...);
  - gli stessi numeri (cifre), salvo le eccezioni ammesse (anni scritti, ore "0440Z" e simili restano uguali);
  - niente parole italiane rimaste e niente grafie britanniche (inglese americano);
  - nel file, lo stesso italiano ha sempre lo stesso inglese (blocco della missione = blocco `editor`);
  - ogni testo del blocco `editor` ha la sua copia nel blocco della missione, e viceversa (libreria e prove).
--elenco scrive tutte le coppie in un TSV (file, riga, percorso, it, en) per la rilettura.
--severo: anche i numeri diversi sono errori (altrimenti avvisi).
Esce con 1 se trova errori.
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

RADICE = Path(__file__).resolve().parents[3]
CARTELLE = ["libreria", "obiettivi", "radio", "prove"]

SEGNAPOSTO = re.compile(r"\{[A-Za-z0-9_]*\}|%[-0-9.]*[sdif]")
NUMERO = re.compile(r"\d+(?:[.,]\d+)?")
ITALIANO = re.compile(
    r"\b(il|lo|gli|della|delle|dello|degli|nella|nelle|nel|che|non|per|con|sono|alla|alle|una|uno|"
    r"quando|anche|dove|questo|questa|ogni|più|già|perché|così|solo|sotto|sopra|fra|tra|"
    r"battello|nave|navi|siluro|siluri|missione|rotta|quota|velocità|nodi|bersaglio|comandante)\b(?!-)",
    re.I,
)
BRITANNICO = re.compile(
    r"\b(theatre|theatres|harbour|harbours|manoeuvr\w*|defence|offence|colour\w*|programme|metre|metres|"
    r"centre|centres|favour\w*|behaviour\w*|honour\w*|armour\w*|licence|analyse|analysed|organis\w+|"
    r"recognis\w+|realis\w+|authoris\w+|neighbour\w*|grey|travelled|travelling|cancelled|signalled|"
    r"signalling|kilometre|kilometres|catalogue|towards|whilst|amongst|learnt|spelt)\b",
    re.I,
)


# ---------------------------------------------------------------- lettore Lua (solo quello che serve)

class Tok:
    __slots__ = ("tipo", "val", "riga", "ini", "fin")

    def __init__(self, tipo, val, riga, ini=-1, fin=-1):
        self.tipo, self.val, self.riga, self.ini, self.fin = tipo, val, riga, ini, fin


ESC = {"n": "\n", "t": "\t", "\\": "\\", '"': '"', "'": "'", "r": "\r", "a": "\a", "b": "\b", "f": "\f", "v": "\v"}


def lessico(testo):
    i, n, riga = 0, len(testo), 1
    out = []
    while i < n:
        c = testo[i]
        if c == "\n":
            riga += 1
            i += 1
        elif c in " \t\r":
            i += 1
        elif testo.startswith("--", i):
            m = re.match(r"--\[(=*)\[", testo[i:])
            if m:
                fine = testo.find("]" + m.group(1) + "]", i)
                fine = n if fine < 0 else fine + len(m.group(1)) + 2
            else:
                fine = testo.find("\n", i)
                fine = n if fine < 0 else fine
            riga += testo.count("\n", i, fine)
            i = fine
        elif c in "\"'":
            j, buf, r0 = i + 1, [], riga
            while j < n and testo[j] != c:
                if testo[j] == "\\":
                    j += 1
                    e = testo[j]
                    if e in ESC:
                        buf.append(ESC[e])
                    elif e == "z":
                        j += 1
                        while j < n and testo[j] in " \t\r\n":
                            riga += testo[j] == "\n"
                            j += 1
                        j -= 1
                    elif e.isdigit():
                        m = re.match(r"\d{1,3}", testo[j:])
                        buf.append(chr(int(m.group(0))))
                        j += len(m.group(0)) - 1
                    elif e == "\n":
                        buf.append("\n")
                        riga += 1
                    else:
                        buf.append(e)
                else:
                    buf.append(testo[j])
                j += 1
            out.append(Tok("str", "".join(buf), r0, i, j + 1))
            i = j + 1
        elif c == "[" and re.match(r"\[=*\[", testo[i:]):
            m = re.match(r"\[(=*)\[", testo[i:])
            fine = testo.find("]" + m.group(1) + "]", i)
            s = testo[i + len(m.group(0)):fine]
            out.append(Tok("str", s[1:] if s.startswith("\n") else s, riga))
            riga += testo.count("\n", i, fine)
            i = fine + len(m.group(1)) + 2
        elif c.isalpha() or c == "_":
            m = re.match(r"[A-Za-z_][A-Za-z0-9_]*", testo[i:])
            out.append(Tok("nome", m.group(0), riga))
            i += len(m.group(0))
        elif c.isdigit() or (c == "." and i + 1 < n and testo[i + 1].isdigit()):
            m = re.match(r"0[xX][0-9a-fA-F]+|\d*\.?\d+(?:[eE][-+]?\d+)?", testo[i:])
            out.append(Tok("num", m.group(0), riga))
            i += len(m.group(0))
        else:
            m = re.match(r"\.\.\.|\.\.|==|~=|<=|>=|::|.", testo[i:], re.S)
            out.append(Tok("op", m.group(0), riga))
            i += len(m.group(0))
    out += [Tok("fine", "", riga)] * 6
    return out


def valore_testo(toks, k):
    """Da toks[k]: una stringa o una tabella di sole stringhe. Restituisce (valore, indice dopo) o (None, k)."""
    if toks[k].tipo == "str":
        return toks[k].val, k + 1
    if toks[k].val != "{":
        return None, k
    j, lista = k + 1, []
    while True:
        t = toks[j]
        if t.val == "}" and t.tipo == "op":
            return lista, j + 1
        if t.tipo != "str":
            return None, k
        lista.append(t.val)
        j += 1
        if toks[j].val == ",":
            j += 1


def gettoni_en(toks, k):
    """I gettoni stringa del valore inglese che comincia in toks[k]."""
    if toks[k].tipo == "str":
        return [toks[k]]
    out, j = [], k + 1
    while toks[j].tipo == "str" or toks[j].val == ",":
        if toks[j].tipo == "str":
            out.append(toks[j])
        j += 1
    return out


def coppie(toks, con_gettoni=False):
    """Tutte le coppie it/en, con il percorso delle chiavi che le contengono."""
    pila = []          # chiavi delle tabelle aperte
    chiave = None      # ultima chiave vista prima di un '{'
    out = []
    k = 0
    while k < len(toks):
        t = toks[k]
        if t.tipo == "nome" and t.val == "it" and toks[k + 1].val == "=":
            v_it, j = valore_testo(toks, k + 2)
            if v_it is not None and toks[j].val == "," and toks[j + 1].val == "en" and toks[j + 2].val == "=":
                v_en, j2 = valore_testo(toks, j + 3)
                if v_en is not None:
                    voce = (t.riga, ".".join(p for p in pila if p), v_it, v_en)
                    out.append(voce + (gettoni_en(toks, j + 3),) if con_gettoni else voce)
                    k = j2
                    continue
        if t.tipo == "nome" and toks[k + 1].val == "=" and toks[k + 1].tipo == "op" and toks[k + 2].val == "{":
            chiave = t.val
        elif t.tipo == "op" and t.val == "[" and k + 3 < len(toks) and toks[k + 2].val == "]" and toks[k + 4].val == "{":
            chiave = "[%s]" % toks[k + 1].val
        elif t.val == "{" and t.tipo == "op":
            pila.append(chiave)
            chiave = None
        elif t.val == "}" and t.tipo == "op":
            if pila:
                pila.pop()
        k += 1
    return out


# ---------------------------------------------------------------- controlli

def numeri(s, lingua):
    """Le cifre del testo, normalizzate: migliaia senza separatore, decimali col punto."""
    mil, dec = (".", ",") if lingua == "it" else (",", ".")
    s = re.sub(r"(?<=\d)%s(?=\d{3}(?!\d))" % re.escape(mil), "", s)
    return sorted(x.replace(dec, ".") for x in NUMERO.findall(s))


# testi che restano uguali in inglese (nomi propri)
UGUALI_AMMESSI = {"Outlaw Shark"}


def controlla_testo(it, en):
    errori, avvisi = [], []
    if not en.strip():
        errori.append("inglese vuoto")
        return errori, avvisi
    if en == it and it not in UGUALI_AMMESSI and re.search(r"[a-zàèéìòù]{3,}", it) and " " in it:
        errori.append("inglese uguale all'italiano")
    if sorted(SEGNAPOSTO.findall(it)) != sorted(SEGNAPOSTO.findall(en)):
        errori.append("segnaposto diversi: %s / %s" % (SEGNAPOSTO.findall(it), SEGNAPOSTO.findall(en)))
    if numeri(it, "it") != numeri(en, "en"):
        avvisi.append("numeri diversi: %s / %s" % (numeri(it, "it"), numeri(en, "en")))
    m = ITALIANO.findall(en)
    if m:
        errori.append("parole italiane: %s" % sorted(set(x.lower() for x in m)))
    m = BRITANNICO.findall(en)
    if m:
        errori.append("grafia britannica: %s" % sorted(set(x.lower() for x in m)))
    if "«" in en or "»" in en:
        errori.append("virgolette « » nell'inglese")
    if re.search(r"\b[a-z]+' ", en) and re.search(r"\b(e|perche|piu|gia|unita|cio|puo)' ", en):
        errori.append("apostrofo italiano")
    return errori, avvisi


def controlla_file(percorso, severo, elenco):
    testo = percorso.read_text(encoding="utf-8")
    cp = coppie(lessico(testo))
    rel = percorso.relative_to(RADICE)
    errori, avvisi = [], []
    per_it = defaultdict(set)
    in_editor, fuori_editor = set(), set()
    for riga, via, it, en in cp:
        if elenco is not None:
            if isinstance(it, list):
                for a, (x, y) in enumerate(zip(it, en + [""] * (len(it) - len(en)))):
                    elenco.append((str(rel), riga, "%s[%d]" % (via, a + 1), x, y))
            else:
                elenco.append((str(rel), riga, via, it, en))
        vuoto_it = (not it) if isinstance(it, list) else (not it.strip())
        if vuoto_it:
            if (en if isinstance(en, list) else en.strip()):
                avvisi.append("%s:%d: inglese senza italiano" % (rel, riga))
            continue
        if isinstance(it, list) != isinstance(en, list):
            errori.append("%s:%d: %s: una lista e una stringa" % (rel, riga, via))
            continue
        chiave_it = tuple(it) if isinstance(it, list) else it
        chiave_en = tuple(en) if isinstance(en, list) else en
        per_it[chiave_it].add(chiave_en)
        if not via.endswith("zone.nome"):     # i nomi delle zone stanno solo nel blocco editor
            (in_editor if ".editor." in "." + via + "." else fuori_editor).add(chiave_it)
        if isinstance(it, list):
            if len(it) != len(en):
                errori.append("%s:%d: %s: %d righe in it, %d in en" % (rel, riga, via, len(it), len(en)))
            pezzi = list(zip(it, en))
        else:
            pezzi = [(it, en)]
        for x, y in pezzi:
            e, a = controlla_testo(x, y)
            errori += ["%s:%d: %s: %s  [%s]" % (rel, riga, via, m, x[:60]) for m in e]
            (errori if severo else avvisi).extend("%s:%d: %s: %s  [%s]" % (rel, riga, via, m, x[:60]) for m in a)
    for k, ens in per_it.items():
        if len(ens) > 1:
            errori.append("%s: lo stesso italiano ha %d inglesi diversi: %s" % (rel, len(ens), str(k)[:70]))
    if in_editor:
        for k in sorted(in_editor - fuori_editor, key=str):
            errori.append("%s: testo del blocco editor che manca nella missione: %s" % (rel, str(k)[:70]))
        for k in sorted(fuori_editor - in_editor, key=str):
            avvisi.append("%s: testo della missione che manca nel blocco editor: %s" % (rel, str(k)[:70]))
    return len(cp), errori, avvisi


def lua_str(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'


def applica(file_correzioni, files):
    """Correzioni dell'inglese, solo nelle stringhe `en`. Righe del file (TAB fra i campi):
         =<TAB>inglese vecchio<TAB>inglese nuovo      (stringa intera)
         s<TAB>regex<TAB>sostituzione                  (dentro ogni stringa en, re.sub)
         i<TAB>italiano<TAB>inglese nuovo             (la stringa en accanto a quell'italiano)
    """
    regole = []
    for r in open(file_correzioni, encoding="utf-8"):
        r = r.rstrip("\n")
        if not r or r.startswith("#"):
            continue
        tipo, a, b = r.split("\t")
        a, b = a.replace("\\n", "\n"), b.replace("\\n", "\n")
        regole.append((tipo, re.compile(a) if tipo == "s" else a, b))
    usate = [0] * len(regole)
    tot = 0
    for f in files:
        testo = f.read_text(encoding="utf-8")
        cambi = []
        for riga, via, it, en, gettoni in coppie(lessico(testo), True):
            its = it if isinstance(it, list) else [it]
            for n, g in enumerate(gettoni):
                nuovo = g.val
                x_it = its[n] if n < len(its) else None
                for k, (tipo, a, b) in enumerate(regole):
                    if tipo == "=" and nuovo == a:
                        nuovo, usate[k] = b, usate[k] + 1
                    elif tipo == "i" and x_it == a:
                        if nuovo != b:
                            usate[k] += 1
                        nuovo = b
                    elif tipo == "s":
                        n2 = a.sub(b, nuovo)
                        if n2 != nuovo:
                            nuovo, usate[k] = n2, usate[k] + 1
                if nuovo != g.val:
                    cambi.append((g.ini, g.fin, lua_str(nuovo)))
        for ini, fin, s in sorted(cambi, reverse=True):
            testo = testo[:ini] + s + testo[fin:]
        if cambi:
            f.write_text(testo, encoding="utf-8")
            tot += len(cambi)
    for k, (tipo, a, b) in enumerate(regole):
        if not usate[k]:
            print("correzione non usata:", tipo, getattr(a, "pattern", a)[:80])
    print("%d stringhe inglesi cambiate" % tot)


def main(argv):
    if "--applica" in argv:
        nomi = [a for a in argv if a.endswith(".lua")]
        files = [Path(a).resolve() for a in nomi] or [
            f for c in CARTELLE for f in sorted((RADICE / "data/missioni" / c).glob("*.lua"))]
        applica(argv[argv.index("--applica") + 1], files)
        return 0
    severo = "--severo" in argv
    elenco_file = None
    if "--elenco" in argv:
        elenco_file = argv[argv.index("--elenco") + 1]
    nomi = [a for a in argv if a.endswith(".lua")]
    if nomi:
        files = [Path(a).resolve() for a in nomi]
    else:
        files = [f for c in CARTELLE for f in sorted((RADICE / "data/missioni" / c).glob("*.lua"))]
    elenco = [] if elenco_file else None
    tot, err, avv = 0, [], []
    for f in files:
        n, e, a = controlla_file(f, severo, elenco)
        tot += n
        err += e
        avv += a
    for a in avv:
        print("avviso:", a)
    for e in err:
        print("ERRORE:", e)
    if elenco is not None:
        with open(elenco_file, "w", encoding="utf-8") as fh:
            for r in elenco:
                fh.write("\t".join(str(x).replace("\t", " ").replace("\n", "\\n") for x in r) + "\n")
    print("%d file, %d coppie, %d errori, %d avvisi" % (len(files), tot, len(err), len(avv)))
    return 1 if err else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
