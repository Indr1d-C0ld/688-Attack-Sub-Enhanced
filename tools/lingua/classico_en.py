"""L'interfaccia del Classico in inglese con i testi del 1989 (docs/traduzione_en/convenzioni.md §4).

Scrive data/motore/lingua/en/classico.tsv dalle coppie inglese-italiano dell'interfaccia (docs/traduzione/
verifica_spazi.json, che ha i testi dei .CLS ripuliti dai tasti dei layout, e interfaccia_it.json): per ogni testo
italiano, nella forma piena e nella breve (`it_breve`), l'inglese dell'originale. Il markup dell'aiuto (@TESTO:TASTO:Fn@)
si toglie: vale il testo. Tutte le voci hanno il contesto `classico`: i layout spezzano i testi su due righe
(QUOTA / PERISCOPICA = PERISCOPE / DEPTH), e fuori dal Classico quei frammenti tradurrebbero male; il codice del
Classico le chiede con trc("classico", ...), che senza la voce ricade sul catalogo comune. Dove lo stesso italiano traduceva due inglesi diversi vince quello scelto in SCELTE.

Uso: classico_en.py [--controlla]   (--controlla: esce con 1 se il file non e' aggiornato)
"""
import json
import pathlib
import re
import sys

RADICE = pathlib.Path(__file__).resolve().parents[2]
TRAD = RADICE / 'docs' / 'traduzione'
USCITA = RADICE / 'data' / 'motore' / 'lingua' / 'en' / 'classico.tsv'
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from catalogo import codifica  # noqa: E402

# lo stesso italiano per due testi del 1989: quello che vale nel remake
SCELTE = {'TIMONE': 'RUDDER', 'FUNZ. AUTOM.': 'AUTO FUNCTIONS'}
# l'italiano accorciato rispetto alla forma piena (it_breve) che coincide con altro: niente voce
SALTA = {''}


def pulito(s):
    s = s.strip()
    s = re.sub(r'@([^@:]*)(?::[^@]*)?@', r'\1', s)   # @TESTO:TASTO:Fn@ -> TESTO
    return re.sub(r'\s+', ' ', s).strip()


def coppie():
    d = json.loads((TRAD / 'verifica_spazi.json').read_text(encoding='utf-8'))
    out = {}
    for t in d['testi']:
        en = pulito(t['en'])
        for k in ('it', 'it_breve'):
            it = pulito(t.get(k) or '')
            if it in SALTA or not en:
                continue
            out.setdefault(it, set()).add(en)
    for p in d['paragrafi']:   # i messaggi nelle finestre: righe unite
        it = ' '.join(p['it']) if isinstance(p['it'], list) else p['it']
        out.setdefault(pulito(it), set()).add(pulito(p['en'].replace(' / ', ' ')))
    return out


def produci():
    righe = ['# classico.tsv: generato da tools/lingua/classico_en.py dai testi dei .CLS del 1989 (docs/traduzione):',
             '# non modificare a mano. italiano<TAB>inglese originale<TAB>classico (vale solo con trc("classico", ...))']
    for it, en in sorted(coppie().items()):
        scelto = SCELTE.get(it) or sorted(en, key=lambda x: (x != x.strip(), x))[0]
        if it == scelto:
            continue
        righe.append(f'{codifica(it)}\t{codifica(scelto)}\tclassico')
    return '\n'.join(righe) + '\n'


if __name__ == '__main__':
    testo = produci()
    if '--controlla' in sys.argv:
        sys.exit(0 if USCITA.exists() and USCITA.read_text(encoding='utf-8') == testo else 1)
    USCITA.parent.mkdir(parents=True, exist_ok=True)
    USCITA.write_text(testo, encoding='utf-8')
    print(f'{USCITA.relative_to(RADICE)}: {testo.count(chr(10)) - 2} voci')
