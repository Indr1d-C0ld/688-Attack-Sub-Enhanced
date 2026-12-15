"""Controllo dei testi inglesi dell'enciclopedia (sessione C, docs/31_traduzione_inglese.md).

Confronta tools/pipeline/enciclopedia_testi/*.yaml con tools/pipeline/enciclopedia_testi_en/*.yaml e
tools/pipeline/enciclopedia_reali.yaml con tools/pipeline/enciclopedia_reali_en.yaml.

Errori (codice di uscita 1):
- file, voci e ordine delle voci diversi;
- nome (il nome inglese della voce, campo solo inglese) mancante, vuoto o in cirillico;
- un campo dell'italiano senza il suo inglese, o un campo inglese vuoto. Corrispondenze: it -> en, uso_it -> uso_en,
  en -> en, uso_en -> uso_en, fonti -> fonti (stesso numero di voci), armi_tipiche.voci identiche,
  armi_tipiche.altre (stesso numero), armi_tipiche.fonte; nel file inglese non ci sono it, uso_it ne' campi in piu';
- enciclopedia_reali: stesse classi e stessi campi, stessi valore e conf, fonte e nota non vuote, ogni *_it ha il suo
  *_en (e nel file inglese non c'e').
Avvisi (con --avvisi): parole o lettere italiane rimaste, grafie britanniche, virgolette «» o dritte, numeri dell'italiano che
nell'inglese mancano (spia di testi che si sono separati).

Uso: python3 controlla_en.py <radice del progetto> [--avvisi]
"""
import os
import re
import sys

import yaml

CAMPI = {'it': 'en', 'uso_it': 'uso_en', 'en': 'en', 'uso_en': 'uso_en', 'fonti': 'fonti', 'armi_tipiche': 'armi_tipiche'}
ITALIANO = re.compile(r"\b(e|della|delle|degli|dello|del|dei|nel|nella|nei|negli|con|che|il|lo|gli|una|uno|"
                      r"sono|anche|alla|alle|dal|dalla|sul|sulla|tubi|siluri|missili|foto|nota|tabella|"
                      r"punto|dotazione|stima|vedi|quota|nave|navi|battello|sottomarino|nodi|metri)\b|[àèìòùé]")
BRITANNICO = re.compile(r"\b(\w+our|\w+(?:is|ys)(?:e|ed|es|ing|ation)|\w*metres?|\w*litres?|theatres?|centres?|"
                        r"defence|offence|licence|draught|tonnes?|towards|amongst|whilst|grey|catalogue|programme|"
                        r"manoeuvr\w*|\w+lled|\w+lling|aluminium|ageing|learnt)\b", re.I)
BRITANNICO_OK = {'four', 'hour', 'hours', 'your', 'our', 'pour', 'tour', 'sour', 'flour', 'devour', 'contour',
                 'contours', 'noise', 'raise', 'raised', 'raises', 'raising', 'rise', 'rises', 'rising', 'cruise',
                 'cruises', 'cruising', 'cruised', 'exercise', 'exercises', 'exercised', 'otherwise', 'precise',
                 'enterprise', 'surprise', 'surprised', 'wise', 'likewise', 'promise', 'premise', 'compromise',
                 'compromised', 'expertise', 'advertise', 'franchise', 'improvise', 'supervise', 'revise', 'revised',
                 'devise', 'devised', 'concise', 'arise', 'arises', 'arising', 'disguise', 'disguised', 'chastise',
                 'called', 'controlled', 'patrolled', 'propelled', 'milling', 'rolled', 'rolling', 'filled', 'killed',
                 'drilled', 'drilling', 'installed', 'spelled', 'compelled', 'repelled', 'expelled', 'excelled',
                 'polled', 'stalled', 'shelled', 'shelling', 'swelling', 'selling', 'telling', 'falling', 'calling',
                 'pulling', 'pulled', 'rolling', 'trolling', 'trolled', 'spilled', 'stilled', 'chilled', 'skilled',
                 'tolled', 'enrolled', 'controlling', 'patrolling', 'propelling', 'installing', 'dwelling',
                 'spelling', 'yelling', 'smelling', 'unrivalled', 'compelling', 'rappelling', 'sculling',
                 'filling', 'killing', 'billed', 'billing', 'willing', 'thrilling', 'chilling', 'tilling',
                 'analysis', 'paralysis', 'emphasis', 'basis', 'crisis', 'thesis', 'axis', 'synthesis',
                 'telling', 'trawling', 'trawled', 'hauled', 'hauling', 'stalling', 'walled', 'shelled',
                 'mercantile', 'isle', 'aisle', 'treatise', 'mortise', 'anise', 'poise', 'noisemaker',
                 'noisemakers'}


def carica(p):
    with open(p, encoding='utf-8') as f:
        return yaml.safe_load(f) or {}


# numeri dell'italiano scritti in altro modo nell'inglese, voce per voce («6 nodi e mezzo» -> 6.5 knots)
NUMERI_GIA_VISTI = {('teatro.kunashir', 'en'): {'6'}}


def numeri_it(s):
    s = re.sub(r"['\u2019]([5-9]0)\b", r'19\1', s)                # anni '80 -> 1980 (in inglese 1980s)
    s = re.sub(r'(?<=\d)[.  ](?=\d{3}\b)', '', s)    # migliaia: 1.200, 1 200
    return {x.replace(',', '.') for x in re.findall(r'\d+(?:,\d+)?', s)}


def numeri_en(s):
    s = re.sub(r'(?<=\d),(?=\d{3}\b)', '', s)               # migliaia: 1,200
    return set(re.findall(r'\d+(?:\.\d+)?', s))


def senza_riferimenti(s):
    """toglie id dei cataloghi, nomi di file e sigle fra parentesi quadre (restano in originale)"""
    s = re.sub(r'\S+\.(toml|md|py|cpp|yaml|lua|json)\b', '', s)
    s = re.sub(r'\[[^\]]*\]', '', s)
    return re.sub(r'\b[a-z0-9]+(?:[._][a-z0-9]+)+\b', '', s)


class Esito:
    def __init__(self):
        self.errori, self.avvisi = [], []

    def errore(self, dove, cosa): self.errori.append(f'ERRORE {dove}: {cosa}')

    def avviso(self, dove, cosa): self.avvisi.append(f'avviso {dove}: {cosa}')


def testo_vuoto(x):
    return not isinstance(x, str) or not x.strip()


def guarda_testo(es, dove, s, nome=False):
    t = senza_riferimenti(s)
    if nome: t = re.sub(r'\w*[àèìòùé]\w*', '', t)   # nei nomi propri gli accenti restano (Lann-Bihoué)
    if m := ITALIANO.findall(t):
        es.avviso(dove, 'italiano? ' + ', '.join(sorted({x if isinstance(x, str) else x for x in m if x})))
    brit = {w for w in BRITANNICO.findall(t) if w.lower() not in BRITANNICO_OK}
    if brit: es.avviso(dove, 'grafia britannica? ' + ', '.join(sorted(brit)))
    if '«' in s or '»' in s or '"' in s: es.avviso(dove, 'virgolette «» o dritte (in inglese “...”)')


def controlla_testi(radice, es):
    d_it = os.path.join(radice, 'tools', 'pipeline', 'enciclopedia_testi')
    d_en = os.path.join(radice, 'tools', 'pipeline', 'enciclopedia_testi_en')
    f_it = sorted(f for f in os.listdir(d_it) if f.endswith('.yaml'))
    f_en = sorted(f for f in os.listdir(d_en) if f.endswith('.yaml'))
    for f in sorted(set(f_it) ^ set(f_en)):
        es.errore(f, 'file solo in ' + ('italiano' if f in f_it else 'inglese'))
    voci = 0
    for f in sorted(set(f_it) & set(f_en)):
        it, en = carica(os.path.join(d_it, f)), carica(os.path.join(d_en, f))
        if list(it) != list(en):
            for k in sorted(set(it) ^ set(en)): es.errore(f'{f} {k}', 'voce solo in ' + ('italiano' if k in it else 'inglese'))
            if set(it) == set(en): es.errore(f, 'voci in ordine diverso')
        for k in it:
            if k not in en: continue
            voci += 1
            vi, ve, dove = it[k], en[k], f'{f} {k}'
            attesi = {CAMPI[c] for c in vi if c in CAMPI} | {'nome'}
            if testo_vuoto(ve.get('nome')): es.errore(dove, 'manca nome (il nome inglese della voce)')
            elif re.search('[\u0400-\u04ff]', ve['nome']): es.errore(dove, 'nome in cirillico (il font non lo ha)')
            else: guarda_testo(es, f'{dove} nome', ve['nome'], nome=True)
            for c in vi:
                if c not in CAMPI: es.errore(dove, f'campo italiano sconosciuto «{c}» (aggiornare CAMPI)')
            for c in set(ve) - attesi: es.errore(dove, f'campo in piu\' nell\'inglese: {c}')
            for c in sorted(attesi - {'nome'}):
                if c not in ve: es.errore(dove, f'manca {c}'); continue
                if c in ('en', 'uso_en'):
                    if testo_vuoto(ve[c]): es.errore(dove, f'{c} vuoto'); continue
                    guarda_testo(es, f'{dove} {c}', ve[c])
                    sorgente = vi.get('it' if c == 'en' else 'uso_it', '')
                    if sorgente:
                        mancano = numeri_it(sorgente) - numeri_en(ve[c]) - NUMERI_GIA_VISTI.get((k, c), set())
                        if mancano: es.avviso(f'{dove} {c}', 'numeri dell\'italiano assenti: ' + ', '.join(sorted(mancano)))
                elif c == 'fonti':
                    if not isinstance(ve[c], list) or len(ve[c]) != len(vi[c]):
                        es.errore(dove, f'fonti: {len(vi[c])} in italiano, {len(ve[c]) if isinstance(ve[c], list) else "?"} in inglese')
                    for i, x in enumerate(ve[c] or []):
                        if testo_vuoto(x): es.errore(dove, f'fonti[{i}] vuota')
                        else: guarda_testo(es, f'{dove} fonti[{i}]', x)
                elif c == 'armi_tipiche':
                    ai, ae = vi[c], ve[c] or {}
                    if ae.get('voci') != ai.get('voci'): es.errore(dove, 'armi_tipiche.voci diverse')
                    if len(ae.get('altre') or []) != len(ai.get('altre') or []): es.errore(dove, 'armi_tipiche.altre: numero diverso')
                    for i, x in enumerate(ae.get('altre') or []):
                        if testo_vuoto(x): es.errore(dove, f'armi_tipiche.altre[{i}] vuota')
                        else: guarda_testo(es, f'{dove} armi_tipiche.altre[{i}]', x)
                    if testo_vuoto(ae.get('fonte')) and not testo_vuoto(ai.get('fonte')): es.errore(dove, 'armi_tipiche.fonte vuota')
                    elif ae.get('fonte'): guarda_testo(es, f'{dove} armi_tipiche.fonte', ae['fonte'])
                    for x in set(ae) - {'voci', 'altre', 'fonte'}: es.errore(dove, f'armi_tipiche.{x} in piu\'')
    return voci


def controlla_reali(radice, es):
    p = os.path.join(radice, 'tools', 'pipeline')
    it, en = carica(os.path.join(p, 'enciclopedia_reali.yaml')), carica(os.path.join(p, 'enciclopedia_reali_en.yaml'))
    if list(it) != list(en):
        for k in sorted(set(it) ^ set(en)): es.errore(f'reali {k}', 'classe solo in ' + ('italiano' if k in it else 'inglese'))
    campi = 0
    for k in it:
        if k not in en: continue
        ci, ce = it[k] or {}, en[k] or {}
        for c in sorted(set(ci) ^ set(ce)): es.errore(f'reali {k}', f'campo {c} solo in ' + ('italiano' if c in ci else 'inglese'))
        for c in ci:
            if c not in ce: continue
            campi += 1
            a, b, dove = ci[c], ce[c] or {}, f'reali {k}.{c}'
            atteso = {x[:-3] + '_en' if x.endswith('_it') else x for x in a}
            if set(b) != atteso: es.errore(dove, f'sottocampi diversi: attesi {sorted(atteso)}, trovati {sorted(b)}')
            for x in ('valore', 'conf'):
                if a.get(x) != b.get(x): es.errore(dove, f'{x} diverso ({a.get(x)!r} / {b.get(x)!r})')
            for x in sorted(atteso - {'valore', 'conf'}):
                if testo_vuoto(b.get(x)): es.errore(dove, f'{x} vuoto')
                else: guarda_testo(es, f'{dove} {x}', b[x])
    return campi


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    radice = os.path.abspath(args[0] if args else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
    es = Esito()
    voci = controlla_testi(radice, es)
    campi = controlla_reali(radice, es)
    if '--avvisi' in sys.argv:
        print('\n'.join(es.avvisi))
    print('\n'.join(es.errori))
    print(f'enciclopedia inglese: {voci} voci, {campi} valori reali; {len(es.errori)} errori, {len(es.avvisi)} avvisi')
    return 1 if es.errori else 0


if __name__ == '__main__':
    sys.exit(main())
