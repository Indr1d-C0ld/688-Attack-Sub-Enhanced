"""Tabelle generate del manuale dell'Enhanced (docs/manuale_enhanced, README «Regole comuni»).

Le tabelle che vengono da data/motore non si scrivono a mano: nei capitoli c'è un segnaposto

    <!-- generato: NOME -->
    <!-- fine: NOME -->

e questo script mette fra i due segni la tabella NOME, rifatta dai dati. Quello che c'era fra i segni si sostituisce;
il resto del file non si tocca. Rifarlo con gli stessi dati dà gli stessi file.

Uso: manuale.py [--controlla] [--foto] [--lingua it|en] [cartella del manuale] [cartella dei dati]
  --controlla  non scrive: esce con 1 se qualche tabella non è aggiornata, o se un tasto del codice delle schermate
               manca nell'appendice A (manuale_tasti.py), per le prove
  --foto       prepara prima le foto ridotte dei crediti dell'enciclopedia in figure/foto
  --lingua en  le tabelle in inglese (docs/traduzione_en/convenzioni.md): i testi fissi dal catalogo
               (tools/lingua/catalogo.py, T/Tf; i testi dei generatori in tools/lingua/*.tsv), quelli dei dati dai
               campi _en (bil) o dal catalogo; la cartella predefinita diventa docs/manuale_enhanced_en, le figure che
               non ci sono si cercano in docs/manuale_enhanced, gli episodi in docs/traduzione_en/episodi_23_en.md
               (se manca, il dossier 23 italiano). Predefinita: it

Le immagini in gioco delle schede del volume 3 (figure/unita/<voce>_<k>.png) vengono da
engine/build/anteprima_enciclopedia <dati> --manuale <cartella>, ritagliate a 380x240.
"""
import pathlib
import re
import sys
import tomllib

RADICE = pathlib.Path(__file__).resolve().parents[2]
# i moduli delle aree (manuale_<area>.py) stanno accanto: anche con python -I (la regressione), che non mette la
# cartella dello script nel percorso
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
# il catalogo della traduzione (la lingua dei generatori: T, Tf, bil, num), come i moduli fratelli
sys.path.insert(1, str(RADICE / 'tools' / 'lingua'))
from catalogo import T, Tf, bil, imposta_lingua, inglese, num  # noqa: E402
SEGNO = re.compile(r'(<!-- generato: ([a-z0-9_]+) -->\n)(.*?)(<!-- fine: \2 -->)', re.S)


def tasti(dati):
    """I tasti predefiniti, coi commenti del file come spiegazione, nell'ordine del file"""
    righe = [T('| Comando | Tasti | Che cosa fa |'), '|---|---|---|']
    testo = (dati / 'tasti_predefiniti.toml').read_text(encoding='utf-8')
    valori = tomllib.loads(testo)['tasti']
    for linea in testo.splitlines():
        m = re.match(r'^([a-z0-9_]+) = .*?#\s*(.*)$', linea)
        if not m or m[1] not in valori:
            continue
        v = valori[m[1]]
        v = [v] if isinstance(v, str) else v
        from manuale_tasti import nome_tasto   # i nomi inglesi dei tasti, in inglese
        tasti_ = ', '.join(f'`{nome_tasto(t)}`' for t in v if t) or T('(nessuno)')
        righe.append(f'| `{m[1]}` | {tasti_} | {accenti(T(m[2].strip()))} |')
    return '\n'.join(righe) + '\n'


def numero(v, cifre=0):
    """Numero all'italiana, virgola decimale; in inglese col punto (catalogo.num). Senza separatore delle migliaia"""
    return num(v, cifre)


def scafi(dati):
    """I file degli scafi (scafi/<classe>.toml) con il nome della classe da classi.toml, in ordine di nome"""
    classi = tomllib.loads((dati / 'classi.toml').read_text(encoding='utf-8'))
    out = []
    for f in sorted((dati / 'scafi').glob('*.toml')):
        s = tomllib.loads(f.read_text(encoding='utf-8'))
        out.append((f.stem, T(classi.get(f.stem, {}).get('nome', f.stem)), s))
    return out


def scafi_sottomarini(dati):
    """Gli scafi dei sottomarini: dislocamenti, quote, riserva di spinta, intercapedine, squadre"""
    righe = [T('| Classe | Scafo | Dislocamento in emersione / immersione (t) | Collaudo / collasso previsto (m) | '
               'Riserva di spinta | Intercapedine (m) | Squadre | Compartimenti |'),
             '|---|---|---|---|---|---|---|---|']
    for _, nome, s in scafi(dati):
        sm = s.get('sottomarino')
        if not sm:
            continue
        comp = sum(1 for c in s.get('cella', []) if c['uso'] != 'zavorra')
        righe.append(f"| {nome} | {T(sm['scafo'])} | {numero(sm['dislocamento_emersione_t'])} / "
                     f"{numero(sm['dislocamento_immersione_t'])} | {numero(sm['quota_collaudo_m'])} / "
                     f"{numero(sm['quota_collasso_m'])} | {numero(sm['riserva_spinta'], 2)} | "
                     f"{numero(sm['intercapedine_m'], 2)} | {s['nave']['squadre']} | {comp} |")
    return '\n'.join(righe) + '\n'


def compartimenti_battelli(dati):
    """I compartimenti dello scafo resistente del 688 e dell'Alfa, da prua a poppa; le casse zavorra contate a parte"""
    righe = [T('| Battello | Compartimento | Uso | Da x a x (m) | Permeabilità |'), '|---|---|---|---|---|']
    for stem, nome, s in scafi(dati):
        if stem not in ('los_angeles', 'alfa'):
            continue
        celle = s.get('cella', [])
        for c in sorted((c for c in celle if c['uso'] != 'zavorra'), key=lambda c: -c['x1']):
            uso = T(c['uso']) + (f" ({T(c['deposito'])})" if c.get('deposito') else '')
            righe.append(f"| {nome} | {T(c['nome'])} | {uso} | {numero(c['x1'], 1)} … {numero(c['x0'], 1)} | "
                         f"{numero(c['permeabilita'], 2)} |")
        casse = sum(1 for c in celle if c['uso'] == 'zavorra')
        righe.append(f"| {nome} | {T('(casse zavorra)')} | {T('zavorra')} | "
                     f"{Tf('{} celle, alle estremità o fra i due scafi', casse)} | {numero(0.98, 2)} |")
    return '\n'.join(righe) + '\n'


def scafi_navi(dati):
    """Gli scafi delle navi di superficie: dimensioni, stabilità, controllo danni, trave, celle stagne"""
    righe = [T('| Classe | Tipo | Dislocamento (t) | Lunghezza × larghezza (m) | GM (m) | Squadre | Qualità del CD | '
               'Resistenza della trave | Celle stagne |'),
             '|---|---|---|---|---|---|---|---|---|']
    for _, nome, s in scafi(dati):
        n = s['nave']
        if 'sottomarino' in s:
            continue
        celle = s.get('cella', [])
        righe.append(f"| {nome} | {T(n['tipo'])} | {numero(n['dislocamento_pubblicato_t'])} | "
                     f"{numero(n['lunghezza_m'], 1)} × {numero(n['larghezza_m'], 1)} | {numero(n['GM_m'], 2)} | "
                     f"{n['squadre']} | {numero(n['qualita_controllo_danni'], 2)} | {numero(n['resistenza_trave'], 2)} | "
                     f"{len(celle)} |")
    return '\n'.join(righe) + '\n'


VARIANTI = {'los_angeles_flight2': 'Los Angeles (Flight II)', 'los_angeles_688i': 'Los Angeles (688I)'}


def sistemi_navigazione(dati):
    """I sistemi di navigazione per classe (navigazione.toml): deriva dell'inerziale, fonte e confidenza"""
    nav = tomllib.loads((dati / 'navigazione.toml').read_text(encoding='utf-8'))
    classi = tomllib.loads((dati / 'classi.toml').read_text(encoding='utf-8'))
    righe = [T('| Classe | Sistema | Deriva (nm al giorno, 1σ) | Fonte | Confidenza |'), '|---|---|---|---|---|']
    for classe, chiave in nav['classi'].items():
        s = nav['sistemi'][chiave]
        nome = T(classi.get(classe, {}).get('nome', VARIANTI.get(classe, classe)))
        deriva = numero(s['deriva_nm_giorno'], 2) if s['deriva_nm_giorno'] > 0 else T('la corrente non nota')
        righe.append(f"| {nome} | {T(s['nome'])} | {deriva} | {T(s['fonte'])} | {T(s['confidenza'])} |")
    return '\n'.join(righe) + '\n'


def punti_nave(dati):
    """I punti nave (navigazione.toml): precisione, condizioni, marina, confidenza"""
    nav = tomllib.loads((dati / 'navigazione.toml').read_text(encoding='utf-8'))
    righe = [T('| Punto nave | Precisione (nm, 1σ) | Durata (s) | Condizioni | Marina, dal | Confidenza |'),
             '|---|---|---|---|---|---|']
    for p in nav['punti'].values():
        cond = []
        if p['quota_max_m'] < 1000:
            cond.append(Tf('entro {} m', numero(p['quota_max_m'])))
        if p['velocita_max_kn'] < 1000:
            cond.append(Tf('sotto {} kn', numero(p['velocita_max_kn'])))
        cond += [t for k, t in (('albero', T('albero fuori')), ('filo', T('filo galleggiante')), ('emissione', T('emette')),
                                ('cielo', T('cielo sereno')), ('notte', T('notte o crepuscolo')), ('carta', T('carta')))
                 if p[k]]
        if p['costa_km'] > 0:
            cond.append(Tf('entro {} km dalla costa', numero(p['costa_km'])))
        if p['teatri']:
            cond.append(T('teatri:') + ' ' + ', '.join(teatro(x) for x in p['teatri']))
        if p['opzione']:
            cond.append(Tf('opzione «{}»', p['opzione']))
        prec = numero(p['sigma_min'], 2) + ('' if p['sigma_max'] == p['sigma_min'] else f"-{numero(p['sigma_max'], 2)}")
        if p['per_kn'] > 0:
            prec += ' + ' + Tf("{} per nodo d'incertezza", numero(p['per_kn'], 2))
        if p['frazione_isobate'] > 0:
            prec = Tf('{} della spaziatura delle isobate', numero(p['frazione_isobate'], 2))
        righe.append(f"| {T(p['nome'])} | {prec} | {numero(p['durata_s'])} | {'; '.join(cond) or '-'} | "
                     f"{T(p['marina'])}, {numero(p['anno_dal']) if p['anno_dal'] > 0 else T('sempre')} | {T(p['confidenza'])} |")
    return '\n'.join(righe) + '\n'


def teatri_navigazione(dati):
    """Per teatro la latitudine di riferimento e la corrente non nota che la stima accumula (navigazione.toml)"""
    nav = tomllib.loads((dati / 'navigazione.toml').read_text(encoding='utf-8'))
    righe = [T('| Teatro | Latitudine | Corrente non nota (kn) |'), '|---|---|---|']
    for chiave, v in nav['teatri'].items():
        righe.append(f"| {teatro(chiave)} | {numero(v['latitudine'], 1)}° N | {numero(v['corrente_kn'], 1)} |")
    return '\n'.join(righe) + '\n'


# --- schede delle unita' del volume 3, dall'enciclopedia (data/motore/enciclopedia.toml) ---------------------------

MANUALE = RADICE / 'docs' / 'manuale_enhanced'   # main() la sostituisce con la cartella data
MANUALE_IT = RADICE / 'docs' / 'manuale_enhanced'


def nazione(k):
    """Il nome della nazione di una voce dell'enciclopedia; una chiave senza nome resta la chiave (in inglese, dal catalogo)"""
    nomi = {'usa': T('Stati Uniti'), 'urss': T('Unione Sovietica'), 'uk': T('Regno Unito'), 'nato': T('NATO'),
            'jp': T('Giappone'), 'entrambe': T('entrambe le parti'), 'neutrale': T('neutrale')}
    return nomi.get(k) or T(k)


def figura(*parti):
    """Una figura del manuale (MANUALE/figure/...), o None. In inglese, se la cartella inglese non l'ha, quella
    italiana: il link resta ../figure/..., e il PDF inglese prende l'italiana quando manca (B1)"""
    f = MANUALE.joinpath('figure', *parti)
    if f.exists():
        return f
    if inglese() and (g := MANUALE_IT.joinpath('figure', *parti)).exists():
        return g
    return None


def en(d, campo, it=None):
    """Il campo di un dato nella lingua scelta: in italiano d[campo] (o d[it]); in inglese d[campo_en] se c'è, se no
    il catalogo sul testo italiano"""
    v = d.get(it or campo, '')
    if not inglese():
        return v
    altro = d.get(campo.removesuffix('_it') + '_en')
    if isinstance(v, list):
        return altro if altro else [T(x) for x in v]
    return altro or (T(v) if isinstance(v, str) else v)
LARGHEZZA_FOTO = 560


def _enciclopedia(dati):
    return tomllib.loads((dati / 'enciclopedia.toml').read_text(encoding='utf-8'))


def _immagine_utile(percorso):
    """Un'immagine in gioco serve se non e' quasi tutta di un colore (una carta senza la costa, per esempio: 99,2% di un
    colore). Il 98%: il profilo sottile del 688 in immersione sta al 97,4%, e prima restava fuori"""
    from PIL import Image
    im = Image.open(percorso)
    colori = im.getcolors(1 << 16) or []
    return bool(colori) and max(n for n, _ in colori) < 0.98 * im.width * im.height


def prepara_foto(dati, manuale):
    """Le foto dei crediti ridotte per il manuale (figure/foto/<voce>_<n>.jpg, larghe al piu' LARGHEZZA_FOTO)"""
    from PIL import Image
    cartella = manuale / 'figure' / 'foto'
    cartella.mkdir(parents=True, exist_ok=True)
    for chiave, v in _enciclopedia(dati)['voci'].items():
        for n, c in enumerate(v.get('crediti', [])):
            sorgente = RADICE / c.get('file', '')
            if not c.get('file') or not sorgente.exists():
                continue
            im = Image.open(sorgente)
            im = im.convert('L' if im.mode in ('L', 'LA', '1') else 'RGB')
            if im.width > LARGHEZZA_FOTO:
                im = im.resize((LARGHEZZA_FOTO, round(im.height * LARGHEZZA_FOTO / im.width)), Image.LANCZOS)
            im.save(cartella / f'{chiave}_{n}.jpg', quality=82, optimize=True)


# I termini del glossario della traduzione (docs/traduzione/glossario.md) nei testi presi dai dati e dai dossier
GLOSSARIO = [
    (r"\b([Uu]n|[Ll]|[Dd]ell|[Nn]ell|[Ss]ull|[Aa]ll|[Dd]all|[Cc]oll)a schiera (?:rimorchiat|trainat)a\b",
     lambda m: m[1] + "'antenna rimorchiata"),
    (r'\bschier([ae]) (?:rimorchiat|trainat)([ae])\b', lambda m: 'antenn' + m[1] + ' rimorchiat' + m[2]),
    (r'\bsonobo([ae])\b', lambda m: 'boa sonora' if m[1] == 'a' else 'boe sonore'),
    (r'\bidroplani\b', 'timoni orizzontali'),
    (r'\bFaroe\b', 'Fær Øer'),
    (r'\bOchotsk\b', 'Okhotsk'),   # come nella traduzione e nel glossario
]


def glossario(t):
    """Il testo coi termini del glossario e gli accenti veri; i link [..](..) e il codice `..` restano come sono.
    Regole dell'italiano: in inglese il testo resta com'e'"""
    if inglese():
        return t
    pezzi = re.split(r'(\[[^\]]*\]\([^)]*\)|`[^`]*`)', t)
    out = []
    for p in pezzi:
        if p.startswith('[') or p.startswith('`'):
            out.append(p)
            continue
        for modello, nuovo in GLOSSARIO:
            p = re.sub(modello, nuovo, p)
        out.append(accenti(p))
    return ''.join(out)


def _riga_scheda(r):
    gioco = en(r, 'gioco_testo_it')
    valore = r.get('testo_lat') or en(r, 'testo_it')   # il cirillico traslitterato, come nel Museo
    gioco = re.sub(r'^in the game: ', '', gioco) if inglese() else gioco.replace('nel gioco: ', '')
    return (f"| {en(r, 'nome_it')} | {valore} | {gioco if gioco else '-'} | "
            f"{T(r.get('conf', ''))} | {en(r, 'fonte')} |")


def unita(categorie):
    """Le schede delle voci delle categorie date, in ordine di nome"""
    def genera(dati):
        enc = _enciclopedia(dati)
        indice, voci = enc['indice'], enc['voci']
        scelte = sorted(((k, v) for k, v in voci.items() if v['categoria'] in categorie), key=lambda kv: kv[1]['nome'])
        out = []
        for chiave, v in scelte:
            nome_voce = v.get('nome_lat') or en(v, 'nome')
            out.append(f"### {nome_voce}\n")
            out.append(f"*{en(v, 'gruppo')} · {nazione(v['nazione'])}*\n")
            figure = [f for k in (0, 1) if (f := figura('unita', f'{chiave}_{k}.png')) and _immagine_utile(f)]
            for f in figure:
                out.append(f"![{glossario(nome_voce)}](../figure/unita/{f.name})\n")
            if v.get('testo_it'):
                out.append(en(v, 'testo_it') + '\n')
            if v.get('uso_it'):
                out.append(f"**{T('In partita.')}** {en(v, 'uso_it')}\n")
            if v.get('scheda'):
                out.append(T('| Dato | Valore | Nel gioco | Confidenza | Fonte |') + '\n|---|---|---|---|---|')
                out.append('\n'.join(_riga_scheda(r) for r in v['scheda']) + '\n')
            rel = {}
            for r in v.get('riferimenti', []):
                altra = voci.get(r['voce'], {})
                nome = altra.get('nome_lat') or (en(altra, 'nome') if altra.get('nome') else '') or \
                    T(indice.get(r['voce'], {}).get('nome', r['voce']))
                rel.setdefault(T(r['relazione']), []).append(nome)
            for relazione, nomi in rel.items():
                out.append(f"**{relazione[0].upper() + relazione[1:]}:** {', '.join(nomi)}.\n")
            if v.get('armi_tipiche_altre'):
                out.append(f"**{T('Altre armi tipiche:')}** {'; '.join(en(v, 'armi_tipiche_altre'))}.\n")
            if v.get('fonti'):
                out.append(f"**{T('Fonti:')}** {'; '.join(en(v, 'fonti'))}.\n")
            foto = []
            for n, c in enumerate(v.get('crediti', [])):
                f = figura('foto', f'{chiave}_{n}.jpg')
                autore = c.get('autore', '').strip()
                credito = f"[{c['titolo'].removeprefix('File:')}]({c['url']})" + (f", {autore}" if autore else '') + f", {c['licenza']}"
                if f:
                    foto.append(f"![{c['titolo'].removeprefix('File:')}](../figure/foto/{f.name})\n\n*{T('Foto:')} {credito}.*\n")
                else:
                    foto.append(f"*{T('Foto:')} {credito}.*\n")
            out.extend(foto)
        return glossario('\n'.join(out))
    return genera


# --- episodi della Guerra fredda per il volume 3, dal dossier 23 -------------------------------------------------------

LIBRERIA_EPISODI = {'E30': ('LIB-S01', 'Vestfjord'), 'E03': ('LIB-S02', 'Nave mineraria'), 'E02': ('LIB-S03', 'Quarantena'),
                    'E08': ('LIB-S04', "Campane d'edera; LIB-S05, Il guardiano del cavo"), 'E26': ('LIB-S06', 'Petroliere'),
                    'E09': ('LIB-S07', 'Tappo'), 'E01': ('LIB-S08', 'Valona'), 'E21': ('LIB-S09', 'Aport'),
                    'E19': ('LIB-S10', 'Il cavo della fregata'), 'E14': ('LIB-S11', 'Tenete il confine'),
                    'E10': ('LIB-S12', 'Il gruppo cacciatore')}
# in inglese la fonte e' la traduzione di B3, con le stesse chiavi del parser (titoli e voci in italiano)
EPISODI_EN = RADICE / 'docs' / 'traduzione_en' / 'episodi_23_en.md'


def teatri():
    """chiave del teatro del gioco -> il nome per il lettore"""
    return {'faroe': T('Fær Øer e varco GIUK'), 'barents': T('Mare di Barents'), 'gibilterra': T('Stretto di Gibilterra'),
            'otranto': T("Canale d'Otranto"), 'kunashir': T('Curili e Mare di Okhotsk'), 'celtica': T('Mar Celtico'),
            'baltico': T('Mar Baltico')}


def teatro(k):
    return teatri().get(k, k)


def voci_episodio():
    return {'Dove': T('Dove'), 'Unità': T('Unità'), 'Fatti': T('Che cosa accadde'), 'Noto / conteso': T('Che cosa è certo'),
            'Esito': T('Esito'), 'Perché giocarlo': T('Perché conta')}


def titolo_libreria(codice):
    """Il titolo di una missione della libreria (LIB-S01) nella lingua scelta, dal suo file Lua"""
    for f in sorted((RADICE / 'data' / 'missioni' / 'libreria').glob(codice.replace('-', '_') + '_*.lua')):
        m = re.search(r'titolo\s*=\s*\{\s*it\s*=\s*"([^"]*)"\s*,\s*en\s*=\s*"([^"]*)"', f.read_text(encoding='utf-8'))
        if m:
            return bil(m[1], m[2])
    return codice


def episodi(dati):
    """Le schede degli episodi (docs/ricerca/23, §2) per il lettore: senza la giocabilità e i rimandi alle classi del
    gioco, col rimando alla missione della libreria che ne nasce. In inglese da EPISODI_EN, se c'e'"""
    fonte = EPISODI_EN if inglese() and EPISODI_EN.exists() else RADICE / 'docs' / 'ricerca' / '23_episodi_guerra_fredda.md'
    testo = fonte.read_text(encoding='utf-8')
    VOCI_EPISODIO = voci_episodio()
    catalogo = testo.split('## 2. Catalogo degli episodi', 1)[1].split('\n## 3.', 1)[0]
    out = []
    for blocco in re.split(r'\n(?=### E\d\d )', catalogo)[1:]:
        righe = blocco.strip().splitlines()
        titolo = righe[0].removeprefix('### ')
        codice = titolo[:3]
        out.append(f'### {titolo}\n')
        voce, testo_voce = None, []

        def chiudi():
            if voce in VOCI_EPISODIO:
                t = '\n'.join(testo_voce).strip()
                if voce == 'Dove':   # il teatro del gioco e le note sul riquadro, dopo la freccia
                    t = re.sub(r'\s*→.*', '', t, flags=re.S).rstrip(' ,;')
                    t = re.sub(r'\*\*`([a-z]+)`\*\*', lambda m: teatro(m[1]), t)   # solo i teatri del gioco
                    t = t if t.endswith('.') else t + '.'
                elif voce == 'Unità':   # le classi del gioco, dopo la freccia, fino alle fonti
                    t = re.sub(r'\s*→.*?(?=\s*`\[|$)', '', t, flags=re.S)
                t = re.sub(r'\s*\[SOST[^\]]*\]', '', t)
                t = t[:1].upper() + t[1:]
                sep = '\n\n' if re.match(r'\d+\.', t) else ' '   # un elenco numerato va a capo
                out.append(f'**{VOCI_EPISODIO[voce]}.**{sep}{t}\n')
        for r in righe[1:]:
            m = re.match(r'- \*\*([^*]+?):\*\*\s*(.*)', r)
            if m:
                chiudi()
                voce, testo_voce = m[1], [m[2]]
            elif voce:
                testo_voce.append(r[2:] if r.startswith('  ') else r)
        chiudi()
        if codice in LIBRERIA_EPISODI:
            cod, nome = LIBRERIA_EPISODI[codice]
            rif = f'{cod}, {nome}'
            if inglese():   # i titoli inglesi dai file delle missioni
                rif = '; '.join(f'{c}, {titolo_libreria(c)}' for c in re.findall(r'LIB-S\d+', rif))
            out.append(f"**{T('Nella libreria:')}** {rif} ({T('volume 1, capitolo 11')}).\n")
    return glossario('\n'.join(out))


# --- gradi, decorazioni e comandanti storici per il volume 3 (carriera.toml, albo_onore_storico.toml) ------------------

def marina(k):
    return {'usn': T('US Navy'), 'vmf': T('Marina sovietica (VMF)')}.get(k, k)


def tipo_decorazione(k):
    return {'personale': T('personale', contesto='decorazione'), 'reparto': T('di reparto', contesto='decorazione'),
            'servizio': T('di servizio', contesto='decorazione'), 'distintivo': T('distintivo', contesto='decorazione')
            }.get(k, k)


def gradi(dati):
    """I gradi delle due marine, dal piu' basso (carriera.toml [gradi])"""
    c = tomllib.loads((dati / 'carriera.toml').read_text(encoding='utf-8'))
    righe = [T('| Marina | Sigla | Grado | In italiano | Codice NATO |'), '|---|---|---|---|---|']
    for chiave, gg in c['gradi'].items():
        for g in sorted(gg.values(), key=lambda g: g['ordine']):
            righe.append(f"| {marina(chiave)} | {g['sigla']} | {g['nome']} | {T(g['nome_it'])} | {g['nato']} |")
    return '\n'.join(righe) + '\n'


def decorazioni(dati):
    """Le decorazioni delle due marine in ordine di precedenza, con la medaglia disegnata dal gioco"""
    c = tomllib.loads((dati / 'carriera.toml').read_text(encoding='utf-8'))
    out = []
    for chiave_marina in ('usn', 'vmf'):
        out.append(f'### {marina(chiave_marina)}\n')
        voci = sorted(((k, v) for k, v in c['decorazioni'].items() if v['marina'] == chiave_marina),
                      key=lambda kv: kv[1]['precedenza'])
        for chiave, v in voci:
            # in inglese il nome inglese (il campo nome); in italiano anche l'originale, se diverso
            nome = v['nome'] if v['nome'] == v['nome_it'] or inglese() else f"{v['nome_it']} ({v['nome']})"
            out.append(f"#### {nome}\n")
            if f := figura('decorazioni', f'{chiave}.png'):
                out.append(f'![{bil(v["nome_it"], v["nome"])}](../figure/decorazioni/{f.name})\n')
            out.append(Tf('Decorazione {}, precedenza {}.', tipo_decorazione(v['tipo']), v['precedenza']) + ' ' +
                       Tf('Fonte: dossier 13 {} (confidenza {}).', T(v['fonte']), T(v['confidenza'])) + '\n')
    return '\n'.join(out)


def accenti(t):
    """Gli accenti scritti con l'apostrofo nei file di dati (piu', perche', e') tornano accenti veri; «un po'» resta.
    Regola dell'italiano: in inglese il testo resta com'e'"""
    if inglese():
        return t
    t = re.sub(r"\b(perch|poich|ben|affinch|giacch)e'", r'\1é', t)

    def accento(m):
        parola = m[1]
        if parola.lower() == 'po':
            return m[0]
        return parola[:-1] + 'àèìòù'['aeiou'.index(parola[-1])]
    return re.sub(r"\b(\w*[aeiou])'(?=[\s.,;:!?)»]|$)", accento, t)


def comandanti_storici(dati):
    """I comandanti e i battelli storici dell'albo d'onore (albo_onore_storico.toml)"""
    st = tomllib.loads((dati / 'albo_onore_storico.toml').read_text(encoding='utf-8'))['storici']
    out = []
    for v in sorted(st.values(), key=lambda v: (v['marina'] != 'usn', v['anno'])):
        chi = ', ' + Tf('comandante {}', v['comandante']) if v.get('comandante') else ''
        out.append(f"### {v['anno']}, {v['battello']}\n")
        out.append(f"*{marina(v['marina'])}{chi}*\n")
        impresa = T("L'impresa.")
        out.append(f"**{impresa}** {bil(accenti(v['impresa_it']), v.get('impresa_en'))}.\n")
        out.append(f"**{T('La decorazione.')}** {bil(accenti(v['decorazione_it']), v.get('decorazione_en'))}.\n")
        out.append('*' + Tf('Fonte: {} (confidenza {}).', T(v['fonte']), T(v['confidenza'])) + '*\n')
    return '\n'.join(out)


# --- il progetto in numeri (volume 3, capitolo 4): cambia a ogni lavoro, quindi --controlla non lo guarda -------------

CARTELLE_CPP = ('nucleo', 'missioni', 'grafica', 'app', 'piattaforma', 'test', 'strumenti')
CARTELLE_PY = ('pipeline', 'navi', 're', 'rapide', 'taratura', 'regressione', 'museo', 'meteo', 'radio', 'campioni',
               'libreria', 'trailer', 'ghidra_scripts')


def _righe(file):
    return sum(1 for _ in open(file, encoding='utf-8', errors='replace'))


def progetto_in_numeri(dati):
    import datetime
    motore = RADICE / 'engine'
    cpp = [f for c in CARTELLE_CPP for f in (motore / c).rglob('*') if f.suffix in ('.cpp', '.hpp')]
    py = [f for c in CARTELLE_PY if (RADICE / 'tools' / c).exists() for f in (RADICE / 'tools' / c).rglob('*.py')]
    lua = list((RADICE / 'data' / 'missioni').rglob('*.lua'))
    prove = sum(len(re.findall(r'^TEST_CASE\(', f.read_text(encoding='utf-8', errors='replace'), re.M))
                for f in (motore / 'test').glob('*.cpp'))
    dossier = [f for f in (RADICE / 'docs' / 'ricerca').glob('[0-9][0-9]_*.md')]
    enc = _enciclopedia(dati)
    classi = tomllib.loads((dati / 'classi.toml').read_text(encoding='utf-8'))
    ach = tomllib.loads((dati / 'achievement.toml').read_text(encoding='utf-8'))
    n_ach = sum(len(v) for v in ach.values() if isinstance(v, (dict, list)))
    car = tomllib.loads((dati / 'carriera.toml').read_text(encoding='utf-8'))
    teatri = [f for f in (dati / 'teatri').glob('*.fdl') if '_carta_' not in f.name]
    carte = [f for f in (dati / 'teatri').glob('*_carta_*.fdl')]
    originali = list((RADICE / 'data' / 'missioni').glob('SCENE*.lua'))
    libreria = list((RADICE / 'data' / 'missioni' / 'libreria').glob('*.lua'))
    font = list((dati / 'font').glob('*.fnt'))
    manuale = [f for f in MANUALE.rglob('*.md')]
    parole = sum(len(f.read_text(encoding='utf-8').split()) for f in manuale)
    def migliaia(n):   # 12.345 in italiano, 12,345 in inglese
        return f'{n:,}' if inglese() else f'{n:,}'.replace(',', '.')
    righe = [
        (T('Righe di C++ del motore e delle prove'), migliaia(sum(_righe(f) for f in cpp)), Tf('{} file', len(cpp))),
        (T('Righe di Python degli strumenti'), migliaia(sum(_righe(f) for f in py)), Tf('{} file', len(py))),
        (T('Righe di Lua delle missioni'), migliaia(sum(_righe(f) for f in lua)), Tf('{} file', len(lua))),
        (T('Casi di prova automatici'), str(prove), 'doctest'),
        (T('Dossier di ricerca'), str(len(dossier)), '`docs/ricerca`'),
        (T("Voci dell'enciclopedia"), str(len(enc['voci'])), T('il Museo')),
        (T('Classi di unità'), str(len(classi)), '`classi.toml`'),
        (T('Modelli 3D'), str(len(list((dati / 'modelli').glob('*.mdl')))), T('dal kit, con le foto')),
        (T('Scafi per la fisica dei danni'), str(len(list((dati / 'scafi').glob('*.toml')))), ''),
        (T('Teatri'), str(len(teatri)), Tf("{} carte d'epoca", len(carte))),
        (T('Missioni originali convertite'), str(len(originali)), T('scene, 10 missioni')),
        (T('Missioni della libreria'), str(len(libreria)), ''),
        (T('Riconoscimenti (achievement)'), str(n_ach), ''),
        (T('Decorazioni'), str(len(car['decorazioni'])), T('due marine')),
        (T('Font'), str(len(font)), T("l'originale e quelli delle stazioni")),
        (T('Parole di questo manuale'), migliaia(parole), Tf('{} file', len(manuale))),
    ]
    oggi = datetime.date.today()
    data = f"{oggi.strftime('%B')} {oggi.day}, {oggi.year}" if inglese() else oggi.strftime('%d/%m/%Y')
    out = ['*' + Tf('Contati il {} da `tools/pipeline/manuale.py`.', data) + '*\n',
           T('| | Quanti | Note |'), '|---|---|---|']
    out += [f'| {a} | {b} | {c} |' for a, b, c in righe]
    return '\n'.join(out) + '\n'


VOLATILI = {'progetto_in_numeri'}


TABELLE = {'tasti': tasti, 'scafi_sottomarini': scafi_sottomarini, 'compartimenti_battelli': compartimenti_battelli,
           'scafi_navi': scafi_navi, 'sistemi_navigazione': sistemi_navigazione, 'punti_nave': punti_nave,
           'teatri_navigazione': teatri_navigazione,
           'unita_sottomarini': unita({'sottomarino'}), 'unita_navi': unita({'nave'}),
           'unita_aerei': unita({'aereo', 'elicottero'}),
           'unita_armi': unita({'siluro', 'missile', 'mina', 'esca', 'bersaglio'}),
           'unita_sensori': unita({'sonar', 'radar', 'esm', 'periscopio', 'boa'}),
           'unita_sistemi': unita({'sistema'}), 'unita_basi': unita({'base', 'marcatore'}),
           'unita_teatri': unita({'teatro'}), 'episodi': episodi, 'gradi': gradi,
           'decorazioni': decorazioni, 'comandanti_storici': comandanti_storici,
           'progetto_in_numeri': progetto_in_numeri}

# Le tabelle dei capitoli delle altre sessioni stanno nei loro moduli, con la stessa forma (nome -> funzione(dati)):
# tools/pipeline/manuale_<area>.py con un dizionario TABELLE_<AREA>. Un modulo che non c'e' ancora non ferma niente.
for _modulo, _dizionario in (('manuale_acustica', 'TABELLE_ACUSTICA'), ('manuale_missioni', 'TABELLE_MISSIONI'),
                             ('manuale_tasti', 'TABELLE_TASTI'), ('manuale_sandbox', 'TABELLE_SANDBOX')):
    try:
        TABELLE.update(getattr(__import__(_modulo), _dizionario))
    except ImportError:
        pass


def rifai(testo, dati, controlla=False):
    def sostituisci(m):
        nome = m[2]
        if nome not in TABELLE:   # il modulo di un'altra area non ancora pronto: il segnaposto resta com'e'
            print(f'avviso: tabella non ancora disponibile: {nome}', file=sys.stderr)
            return m[0]
        if controlla and nome in VOLATILI:   # i numeri del progetto cambiano a ogni lavoro: non sono «da rifare»
            return m[0]
        return m[1] + TABELLE[nome](dati) + m[4]
    # i segni dentro i blocchi di codice (gli esempi dello schema per gli autori) restano come sono
    pezzi = re.split(r'(^```.*?^```)', testo, flags=re.S | re.M)
    return ''.join(p if p.startswith('```') else SEGNO.sub(sostituisci, p) for p in pezzi)


def main():
    # un'opzione sconosciuta (anche --help) mostra l'uso e non tocca il manuale: prima lo rigenerava
    lingua, argomenti, args = 'it', [], sys.argv[1:]
    while args:
        a = args.pop(0)
        if a == '--lingua' and args and args[0] in ('it', 'en'):
            lingua = args.pop(0)
        elif a.startswith('--lingua=') and a.split('=', 1)[1] in ('it', 'en'):
            lingua = a.split('=', 1)[1]
        elif a.startswith('-') and a not in ('--controlla', '--foto'):
            print(__doc__.split('Uso:', 1)[1].split('\n\n')[0].join(['Uso:', '']) if 'Uso:' in __doc__ else __doc__)
            sys.exit(2)
        elif not a.startswith('--'):
            argomenti.append(a)
    imposta_lingua(lingua)
    controlla = '--controlla' in sys.argv
    predefinita = 'manuale_enhanced_en' if lingua == 'en' else 'manuale_enhanced'
    manuale = pathlib.Path(argomenti[0]) if argomenti else RADICE / 'docs' / predefinita
    dati = pathlib.Path(argomenti[1]) if len(argomenti) > 1 else RADICE / 'data' / 'motore'
    global MANUALE
    MANUALE = manuale
    if '--foto' in sys.argv:   # le foto ridotte dai crediti dell'enciclopedia (una volta; le schede le usano se ci sono)
        prepara_foto(dati, manuale)
    vecchi = 0
    for f in sorted(manuale.rglob('*.md')):
        testo = f.read_text(encoding='utf-8')
        nuovo = rifai(testo, dati, controlla)
        if nuovo != testo:
            vecchi += 1
            if controlla:
                print(f'da rifare: {f.relative_to(manuale)}')
            else:
                f.write_text(nuovo, encoding='utf-8')
                print(f'aggiornato: {f.relative_to(manuale)}')
    if controlla:   # i tasti delle schermate: ogni tasto del codice nell'appendice A (manuale_tasti.py)
        from manuale_tasti import controlla_tasti
        problemi = controlla_tasti()
        for p in problemi:
            print(p)
        if vecchi or problemi:
            sys.exit(1)


if __name__ == '__main__':
    main()
