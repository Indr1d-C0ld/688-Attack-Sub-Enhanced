"""Il catalogo inglese del gioco (docs/traduzione_en/convenzioni.md).

Il catalogo sta in data/motore/lingua/en/*.tsv: una riga per testo, `italiano<TAB>inglese[<TAB>contesto]`, con `\\n`,
`\\t` e `\\\\` nelle colonne; `#` commento. La chiave e' il testo italiano esatto.

Uso come modulo (generatori del manuale, pipeline):
    from catalogo import Catalogo
    c = Catalogo.carica()            # data/motore/lingua/en
    c.tr('Siluro lanciato', 'en')    # l'inglese, o l'italiano se manca
    c.trf('Siluro {} lanciato', 'en', 3)

Uso da riga di comando:
    catalogo.py --aggiorna    raccoglie le chiavi dal codice (tr, trc, trf, trcf, N_ con un letterale) e dai dati
                              (DATI, sotto) e riscrive i file codice_<area>.tsv e dati_<nome>.tsv: le traduzioni gia'
                              scritte restano, le chiavi nuove entrano con l'inglese vuoto, quelle senza chiave (testi
                              che vengono dai dati, o vecchi) restano attive in varie.tsv. Gli altri .tsv (classico.tsv, lavoro_*.tsv)
                              si leggono come fonte di traduzioni; i lavoro_*.tsv, assorbiti, si cancellano.
    catalogo.py --controlla   elenca le chiavi senza inglese e i segnaposto che non tornano; esce con 1 se ce ne sono
                              (--solo-segnaposto: esce con 1 solo per i segnaposto)
"""
import pathlib
import re
import sys
import tomllib

RADICE = pathlib.Path(__file__).resolve().parents[2]
CARTELLA = RADICE / 'data' / 'motore' / 'lingua' / 'en'
AREE = ['app', 'missioni', 'nucleo', 'grafica', 'piattaforma', 'importatore']
SEGNAPOSTO = re.compile(r'\{(\d?)\}|\{[A-Z_]+\}')


def codifica(s):
    return s.replace('\\', '\\\\').replace('\t', '\\t').replace('\n', '\\n')


def decodifica(s):
    out, i = [], 0
    while i < len(s):
        if s[i] == '\\' and i + 1 < len(s) and s[i + 1] in 'nt\\':
            out.append({'n': '\n', 't': '\t', '\\': '\\'}[s[i + 1]])
            i += 2
            continue
        out.append(s[i])
        i += 1
    return ''.join(out)


def leggi_tsv(percorso):
    """[(italiano, inglese, contesto)] di un file del catalogo"""
    voci = []
    for riga in percorso.read_text(encoding='utf-8').split('\n'):
        if not riga or riga.startswith('#'):
            continue
        c = riga.split('\t')
        if len(c) < 2 or not c[0]:
            continue
        voci.append((decodifica(c[0]), decodifica(c[1]), c[2] if len(c) > 2 else ''))
    return voci


CARTELLA_STRUMENTI = RADICE / 'tools' / 'lingua'   # manuale_en.tsv: i testi dei generatori del manuale


class Catalogo:
    def __init__(self):
        self.voci = {}   # (contesto, italiano) -> inglese

    @classmethod
    def carica(cls, cartella=CARTELLA, *altre):
        c = cls()
        for f in [f for d in (cartella, *altre) for f in sorted(pathlib.Path(d).glob('*.tsv'))]:
            for it, en, ctx in leggi_tsv(f):
                if en and (ctx, it) not in c.voci:
                    c.voci[(ctx, it)] = en
        return c

    def inglese(self, it, contesto=''):
        if contesto and (contesto, it) in self.voci:
            return self.voci[(contesto, it)]
        return self.voci.get(('', it))

    def tr(self, it, lingua='it', contesto=''):
        if lingua != 'en' or not it:
            return it
        return self.inglese(it, contesto) or it

    def trf(self, modello, lingua='it', *argomenti, contesto=''):
        return componi(self.tr(modello, lingua, contesto), [str(a) for a in argomenti])


# --- la lingua dei generatori (tools/pipeline/manuale*.py) ------------------------------------------------------------
# Una lingua per processo, come nel motore: imposta_lingua('en') e poi T('testo italiano'), Tf('{} nodi', 3),
# bil(it, en), num(3.5, 1). Il catalogo e' quello del gioco piu' tools/lingua/*.tsv (manuale_en.tsv)

_LINGUA = 'it'
_CATALOGO = None


def imposta_lingua(lingua):
    global _LINGUA
    assert lingua in ('it', 'en'), lingua
    _LINGUA = lingua


def lingua():
    return _LINGUA


def inglese():
    return _LINGUA == 'en'


def _catalogo():
    global _CATALOGO
    if _CATALOGO is None:
        _CATALOGO = Catalogo.carica(CARTELLA, CARTELLA_STRUMENTI)
    return _CATALOGO


def T(it, contesto=''):
    """Il testo italiano nella lingua scelta (l'italiano se manca l'inglese)"""
    return _catalogo().tr(it, _LINGUA, contesto) if _LINGUA == 'en' else it


def Tf(modello, *argomenti, contesto=''):
    return componi(T(modello, contesto), [str(a) for a in argomenti])


def bil(it, en):
    return en if _LINGUA == 'en' and en else it


def num(v, cifre=0):
    """Numero con `cifre` decimali: virgola in italiano, punto in inglese"""
    s = f'{v:.{cifre}f}'
    return s if _LINGUA == 'en' else s.replace('.', ',')


def componi(modello, a):
    k = iter(range(len(a) + 100))

    def s(m):
        if m.group(0).startswith('{') and m.group(1) is None:
            return m.group(0)
        i = int(m.group(1)) if m.group(1) else next(k)
        return a[i] if i < len(a) else ''
    return re.sub(r'\{(\d?)\}', s, modello)


# --- raccolta delle chiavi dal codice ---------------------------------------------------------------------------------

LETTERALE = r'"(?:[^"\\\n]|\\.)*"'
CHIAMATA = re.compile(r'\b(trcf|trc|trf|tr|N_)\(\s*((?:' + LETTERALE + r'\s*)+)(?:,\s*((?:' + LETTERALE + r'\s*)+))?')
ESCAPE_C = {'n': '\n', 't': '\t', '\\': '\\', '"': '"', "'": "'", '0': '\0', 'r': '\r'}


def letterale_c(gruppo):
    """Il valore di uno o piu' letterali C++ adiacenti"""
    out = []
    for m in re.finditer(LETTERALE, gruppo):
        v = m.group(0)[1:-1]
        i = 0
        while i < len(v):
            if v[i] == '\\' and i + 1 < len(v):
                c = v[i + 1]
                if c == 'x':
                    h = re.match(r'[0-9a-fA-F]+', v[i + 2:]).group(0)
                    out.append(chr(int(h, 16)))
                    i += 2 + len(h)
                    continue
                out.append(ESCAPE_C.get(c, c))
                i += 2
                continue
            out.append(v[i])
            i += 1
    # i byte UTF-8 scritti come \xNN: si ricompongono
    s = ''.join(out)
    try:
        s = s.encode('latin-1').decode('utf-8') if any(0x80 <= ord(ch) <= 0xff for ch in s) else s
    except (UnicodeEncodeError, UnicodeDecodeError):
        pass
    return s


def senza_commenti(testo):
    """Il codice senza commenti // e /* */ (le stringhe restano)"""
    out, i, n = [], 0, len(testo)
    while i < n:
        c = testo[i]
        if c == '"':
            j = i + 1
            while j < n and testo[j] != '"':
                j += 2 if testo[j] == '\\' else 1
            out.append(testo[i:j + 1])
            i = j + 1
        elif c == "'" and i + 2 < n:
            j = i + 1
            while j < n and testo[j] != "'":
                j += 2 if testo[j] == '\\' else 1
            out.append(testo[i:j + 1])
            i = j + 1
        elif testo.startswith('//', i):
            j = testo.find('\n', i)
            i = n if j < 0 else j
        elif testo.startswith('/*', i):
            j = testo.find('*/', i + 2)
            out.append('\n' * testo.count('\n', i, n if j < 0 else j))
            i = n if j < 0 else j + 2
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def chiavi_codice(area):
    """[(italiano, contesto, file:riga)] dei letterali passati a tr/trc/trf/trcf in engine/<area>, in ordine"""
    voci = []
    for f in sorted((RADICE / 'engine' / area).rglob('*')):
        if f.suffix not in ('.cpp', '.hpp') or f.name == 'lingua.cpp':
            continue
        testo = senza_commenti(f.read_text(encoding='utf-8'))
        for m in CHIAMATA.finditer(testo):
            nome, primo, secondo = m.group(1), m.group(2), m.group(3)
            riga = testo.count('\n', 0, m.start()) + 1
            if nome in ('trc', 'trcf'):
                if secondo is None:
                    continue
                voci.append((letterale_c(secondo), letterale_c(primo), f'{f.relative_to(RADICE)}:{riga}'))
            else:
                voci.append((letterale_c(primo), '', f'{f.relative_to(RADICE)}:{riga}'))
    return voci


def chiavi_python():
    """[(italiano, contesto, file:riga)] dei letterali passati a T() e Tf() in tools/pipeline/manuale*.py"""
    import ast
    voci = []
    for f in sorted((RADICE / 'tools' / 'pipeline').glob('manuale*.py')) + [RADICE / 'tools' / 'pipeline' / 'licenze.py']:
        albero = ast.parse(f.read_text(encoding='utf-8'))
        for n in ast.walk(albero):
            if isinstance(n, ast.Call) and isinstance(n.func, ast.Name) and n.func.id in ('T', 'Tf') and n.args \
                    and isinstance(n.args[0], ast.Constant) and isinstance(n.args[0].value, str):
                ctx = next((k.value.value for k in n.keywords if k.arg == 'contesto' and isinstance(k.value, ast.Constant)), '')
                voci.append((n.args[0].value, ctx, f'{f.relative_to(RADICE)}:{n.lineno}'))
    return voci


# --- raccolta delle chiavi dai dati -----------------------------------------------------------------------------------
# nome del file del catalogo -> (file di data/motore, funzione che ne estrae i testi visibili)

def _campi(tabella, percorso):
    """I valori stringa ai percorsi dati (chiavi separate da '.', '*' per ogni elemento di una lista o tabella)"""
    out = []

    def giu(v, parti):
        if not parti:
            if isinstance(v, str) and v:
                out.append(v)
            elif isinstance(v, list):
                out.extend(x for x in v if isinstance(x, str) and x)
            return
        p, resto = parti[0], parti[1:]
        if p == '*':
            for x in (v.values() if isinstance(v, dict) else v if isinstance(v, list) else []):
                giu(x, resto)
        elif isinstance(v, dict) and p in v:
            giu(v[p], resto)
    giu(tabella, percorso.split('.'))
    return out


def _da_tomls(modello, *percorsi):
    """Come _da_toml, su tutti i file di data/motore che corrispondono a `modello` (per esempio scafi/*.toml)"""
    def estrai():
        out = []
        for f in sorted((RADICE / 'data' / 'motore').glob(modello)):
            t = tomllib.loads(f.read_text(encoding='utf-8'))
            for p in percorsi:
                out += _campi(t, p)
        return out
    return estrai


def _da_toml(nome, *percorsi):
    def estrai():
        f = RADICE / 'data' / 'motore' / nome
        if not f.exists():
            return []
        t = tomllib.loads(f.read_text(encoding='utf-8'))
        out = []
        for p in percorsi:
            out += _campi(t, p)
        return out
    return estrai


def _tasti_fissi():
    """I tasti scritti a parole nella schermata dei comandi («fisso:le frecce»), tradotti da scrivi_tasti_voci. Quelli fatti
    di soli nomi di tasti (Su, Giu; Maiusc+L; F2-F9) li traduce gia' tasto_in_lingua, parola per parola"""
    t = tomllib.loads((RADICE / 'data' / 'motore' / 'comandi_schermata.toml').read_text(encoding='utf-8'))
    voci = {k[6:] for s in t['scheda'] for g in s.get('gruppo', []) for r in g.get('riga', []) for k in r.get('tasti', []) if k.startswith('fisso:')}
    return sorted(v for v in voci if v[0].islower() or v == 'Maiusc tenuto')


DATI = {
    # file del catalogo -> estrattore; si aggiungono man mano che il motore passa i campi a tr()
    # il libretto di riconoscimento (grafica/libretto.cpp): sottotitolo, sezione, riferimento, segni, armi e sensori;
    # nomi delle classi ed emettitori NATO restano
    'libretto': _da_toml('libretto.toml', '*.sottotitolo', '*.sezione', '*.riferimento_nome', '*.segni', '*.armi', '*.sensori'),
    # la schermata dei comandi (app/schermata_comandi.cpp, dal generatore manuale_tasti.py)
    'comandi_schermata': lambda: _da_toml('comandi_schermata.toml', 'scheda.*.etichetta', 'scheda.*.consiglio.*.testo', 'scheda.*.gruppo.*.titolo',
                                          'scheda.*.gruppo.*.riga.*.cosa')() + _tasti_fissi(),
    # i gradi sovietici (app/esito.hpp, nome_grado_lingua: tr(nome_it)); quelli americani hanno il nome inglese
    'carriera': _da_toml('carriera.toml', 'gradi.vmf.*.nome_it'),
    # l'uso dei compartimenti negli spaccati del quadro danni (app/interfaccia.cpp, tr(c.uso))
    'scafi': _da_tomls('scafi/*.toml', 'cella.*.uso'),
    # i nomi delle classi (registro_missione.cpp nome_en, testi inglesi del registro e del debriefing)
    'classi': _da_toml('classi.toml', '*.nome'),
    # la Sala siluri (app/schermata_siluri.cpp): guida, note e confidenza delle armi, i locali, i carichi per compito. Fino
    # al 23/12/2026 mancavano: il gioco inglese li mostrava in italiano e il controllo non se ne accorgeva
    'carico': _da_toml('carico.toml', 'armi.*.guida', 'armi.*.nota', 'armi.*.confidenza', 'locali.*.nome',
                       'compiti.*.nome', 'compiti.*.nota', 'compiti.*.confidenza'),
    # la libreria acustica del sonar (nucleo/analisi_acustica.cpp): indizi, confusioni, ascolto e confidenza delle sorgenti
    'acustica': _da_toml('acustica.toml', 'sorgenti.*.indizi', 'sorgenti.*.confonde_con', 'sorgenti.*.aurale',
                         'sorgenti.*.confidenza'),
}


def chiavi_dati():
    out = {}
    for nome, estrai in DATI.items():
        visti, lista = set(), []
        for v in estrai():
            if v not in visti:
                visti.add(v)
                lista.append((v, '', f'data/motore ({nome})'))
        out[nome] = lista
    return out


# --- aggiorna e controlla ---------------------------------------------------------------------------------------------

def tutte_le_chiavi():
    """{file del catalogo: [(italiano, contesto, dove)]}, senza doppioni fra i file (vince il primo)"""
    gruppi = {f'codice_{a}': chiavi_codice(a) for a in AREE}
    gruppi.update({f'dati_{n}': v for n, v in chiavi_dati().items()})
    gruppi['manuale_en'] = chiavi_python()   # in tools/lingua (non va nel pacchetto)
    viste = set()
    out = {}
    for nome, voci in gruppi.items():
        lista = []
        for it, ctx, dove in voci:
            if (ctx, it) in viste or not it.strip():
                continue
            viste.add((ctx, it))
            lista.append((it, ctx, dove))
        out[nome] = lista
    return out


def aggiorna():
    CARTELLA.mkdir(parents=True, exist_ok=True)
    note = {}   # (ctx, it) -> inglese, da tutti i file
    strumenti = set()   # le chiavi le cui traduzioni vengono da tools/lingua (i dati del manuale): restano li'
    # prima i file del catalogo (vince la prima traduzione), poi i lavoro_*.tsv, che sostituiscono
    file = sorted(CARTELLA.glob('*.tsv')) + sorted(CARTELLA_STRUMENTI.glob('*.tsv'))
    for f in [x for x in file if not x.name.startswith('lavoro_')] + [x for x in file if x.name.startswith('lavoro_')]:
        for it, en, ctx in leggi_tsv(f):
            if en and (f.name.startswith('lavoro_') or not note.get((ctx, it))):
                note[(ctx, it)] = en
                (strumenti.add if f.parent == CARTELLA_STRUMENTI else strumenti.discard)((ctx, it))
    gruppi = tutte_le_chiavi()
    usate = set()
    for nome, voci in gruppi.items():
        f = (CARTELLA_STRUMENTI if nome == 'manuale_en' else CARTELLA) / f'{nome}.tsv'
        if not voci:
            if f.exists():
                f.unlink()
            continue
        righe = [f'# {nome}: generato da tools/lingua/catalogo.py --aggiorna; si scrive solo la seconda colonna (inglese).',
                 '# italiano<TAB>inglese[<TAB>contesto]; chiavi in ordine di file e di riga del sorgente']
        for it, ctx, dove in voci:
            usate.add((ctx, it))
            en = note.get((ctx, it), '')
            righe.append('\t'.join([codifica(it), codifica(en)] + ([ctx] if ctx else [])))
        f.write_text('\n'.join(righe) + '\n', encoding='utf-8')
    # le traduzioni rimaste senza una chiave nel codice (non in classico.tsv, che ha la sua fonte): sono soprattutto testi
    # che arrivano dai dati (tr(variabile)) e restano attive in varie.tsv finche' DATI non le reclama; quelle davvero
    # vecchie si tolgono a mano
    classico = {(c, i) for i, _, c in leggi_tsv(CARTELLA / 'classico.tsv')} if (CARTELLA / 'classico.tsv').exists() else set()
    vecchie = sorted(k for k, en in note.items() if en and k not in usate and k not in classico)
    # quelle dei generatori del manuale (valori dei dati che il gioco non mostra) in tools/lingua/manuale_dati.tsv
    del_manuale = [k for k in vecchie if k in strumenti]
    vecchie = [k for k in vecchie if k not in strumenti]
    f = CARTELLA_STRUMENTI / 'manuale_dati.tsv'
    righe = ['# manuale_dati.tsv: valori dei dati che i generatori del manuale traducono con T(valore) (catalogo.py',
             '# --aggiorna li tiene qui, fuori dal pacchetto). italiano<TAB>inglese[<TAB>contesto]']
    righe += ['\t'.join([codifica(it), codifica(note[(ctx, it)])] + ([ctx] if ctx else [])) for ctx, it in del_manuale]
    f.write_text('\n'.join(righe) + '\n', encoding='utf-8')
    f = CARTELLA / 'varie.tsv'
    if vecchie:
        righe = ['# varie.tsv: traduzioni senza una chiave raccolta dal codice o da DATI (catalogo.py --aggiorna): testi',
                 '# che arrivano dai dati, o vecchi. Restano attive; una chiave che il codice o DATI raccolgono passa al suo file']
        righe += ['\t'.join([codifica(it), codifica(note[(ctx, it)])] + ([ctx] if ctx else [])) for ctx, it in vecchie]
        f.write_text('\n'.join(righe) + '\n', encoding='utf-8')
    elif f.exists():
        f.unlink()
    for f in [*CARTELLA.glob('lavoro_*.tsv'), *CARTELLA_STRUMENTI.glob('lavoro_*.tsv')]:
        f.unlink()
    tot = sum(len(v) for v in gruppi.values())
    tradotte = sum(1 for v in gruppi.values() for it, ctx, _ in v if note.get((ctx, it)))
    print(f'catalogo: {tot} chiavi, {tradotte} tradotte, {tot - tradotte} da tradurre, {len(vecchie)} in varie.tsv')


def segnaposto(s):
    return sorted(m.group(0) if not re.fullmatch(r'\{\d?\}', m.group(0)) else '{}' for m in SEGNAPOSTO.finditer(s))


def controlla(solo_segnaposto=False):
    cat = Catalogo.carica(CARTELLA, CARTELLA_STRUMENTI)
    gruppi = tutte_le_chiavi()
    mancanti, sbagliati = [], []
    for nome, voci in gruppi.items():
        for it, ctx, dove in voci:
            en = cat.inglese(it, ctx)
            if not en:
                mancanti.append((nome, it, ctx, dove))
            elif segnaposto(it) != segnaposto(en):
                sbagliati.append((nome, it, en, dove))
    for nome, it, ctx, dove in mancanti:
        print(f'senza inglese  {dove}  {codifica(it)}' + (f'  [{ctx}]' if ctx else ''))
    for nome, it, en, dove in sbagliati:
        print(f'segnaposto     {dove}  {codifica(it)}  ->  {codifica(en)}')
    tot = sum(len(v) for v in gruppi.values())
    print(f'catalogo: {tot} chiavi, {len(mancanti)} senza inglese, {len(sbagliati)} con segnaposto diversi')
    return 1 if sbagliati or (mancanti and not solo_segnaposto) else 0


if __name__ == '__main__':
    if '--aggiorna' in sys.argv:
        aggiorna()
    elif '--controlla' in sys.argv:
        sys.exit(controlla('--solo-segnaposto' in sys.argv))
    else:
        print(__doc__)
