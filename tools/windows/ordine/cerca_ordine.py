"""Cerca le istruzioni C++ con due o piu' estrazioni casuali nella stessa espressione (docs/32_windows.md §5b).

GCC su x86-64 valuta gli argomenti di una chiamata da destra a sinistra, clang da sinistra a destra: se due argomenti
estraggono dallo stesso generatore, Linux (GCC) e Windows (clang) prendono i numeri in ordine diverso. Stampa
file:riga e l'istruzione, per la revisione a mano. Uso: python3 -I cerca_ordine.py CARTELLA...
"""
import pathlib, re, sys

# le estrazioni: uniforme/prossimo, gli aiuti noti, e ogni chiamata che riceve un generatore (Casuale) come argomento
NOMI = ('caso|c|caso_|r|rng_|casuale_|stima|rng|regime|r_|onde_|grana_lofar_|grana_analisi_|grana_|grana|fronti|casuale|'
        'caso_sonarista_|caso_reazioni_|caso_radio|caso_mine_ia_|caso_meteo_|caso_inerziale_|caso_evasione|caso_difesa_|'
        'caso_bqs|caso_avarie_|caso_acustica_|S\\.caso|F\\.caso|e\\.caso|P\\.[a-z_]+')
RNG = re.compile(r'(\.|->)\s*(uniforme|prossimo)\s*\(|\b(gauss|normale|scegli|poisson|gaussiana|gamma_casuale|'
                 r'a_caso)\s*\(|\b[A-Za-z_]\w*\s*\(\s*(?:' + NOMI + r')\s*[,)]')


def senza_commenti(t):
    t = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t, flags=re.S)
    t = re.sub(r'//[^\n]*', '', t)
    t = re.sub(r'"(\\.|[^"\\])*"', '""', t)
    t = re.sub(r"'(\\.|[^'\\])'", "''", t)
    return t


for radice in sys.argv[1:]:
    for f in sorted(pathlib.Path(radice).rglob('*')):
        if f.suffix not in ('.cpp', '.hpp', '.h') or 'build' in f.parts or 'terzi' in f.parts:
            continue
        t = senza_commenti(f.read_text(encoding='utf-8', errors='replace'))
        inizio, riga = 0, 1
        for i, c in enumerate(t):
            if c in ';{}':
                s = t[inizio:i]
                if len(RNG.findall(s)) >= 2:
                    r = riga + t[inizio:i].count('\n') - len(s) + len(s.lstrip('\n')) - (len(s) - len(s.lstrip('\n')))
                    print(f'{f}:{riga + s[:len(s) - len(s.lstrip())].count(chr(10))}: {" ".join(s.split())[:220]}')
                riga += t[inizio:i + 1].count('\n')
                inizio = i + 1
