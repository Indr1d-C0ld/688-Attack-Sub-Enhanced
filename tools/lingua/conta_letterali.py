"""Conta i letterali C++ che sembrano testo per il giocatore (stima, per organizzare la traduzione).

Uso: conta_letterali.py [cartelle...]   (predefinite: engine/app engine/missioni engine/nucleo engine/grafica)
Scarta: righe di diagnostica (fprintf, stderr, throw, std::cerr, log), chiavi TOML/Lua (t["..."]), include, percorsi.
"""
import pathlib
import re
import sys

RADICE = pathlib.Path(__file__).resolve().parents[2]
LETT = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
DIAG = re.compile(r'fprintf|stderr|std::cerr|throw |runtime_error|#include|logica_errore|assert|static_assert|printf\(|std::printf')
CHIAVE = re.compile(r'\[\s*"[^"]*"\s*\]|value_or|lua_getfield|getfield|campo_stringa\(|stringa\(L')


def candidati(testo):
    for n, riga in enumerate(testo.splitlines(), 1):
        s = riga.strip()
        if s.startswith('//') or s.startswith('*'):
            continue
        codice = riga.split('//')[0] if '"' not in riga.split('//')[0][-1:] else riga
        if DIAG.search(codice):
            continue
        for m in LETT.finditer(codice):
            v = m.group(1)
            if not re.search(r'[A-Za-zÀ-ÿ]{3,}', v):
                continue
            if re.fullmatch(r'[a-z0-9_./:\-]+', v):     # identificatori, chiavi, percorsi
                continue
            if CHIAVE.search(codice[max(0, m.start() - 20):m.end() + 2]):
                continue
            yield n, v


def main():
    cartelle = sys.argv[1:] or ['engine/app', 'engine/missioni', 'engine/nucleo', 'engine/grafica']
    tot = 0
    righe = []
    for c in cartelle:
        for f in sorted((RADICE / c).rglob('*')):
            if f.suffix not in ('.cpp', '.hpp'):
                continue
            k = sum(1 for _ in candidati(f.read_text(encoding='utf-8', errors='replace')))
            if k:
                righe.append((k, str(f.relative_to(RADICE))))
                tot += k
    for k, f in sorted(righe, reverse=True):
        print(f'{k:5d} {f}')
    print(f'{tot:5d} in tutto')


if __name__ == '__main__':
    main()
