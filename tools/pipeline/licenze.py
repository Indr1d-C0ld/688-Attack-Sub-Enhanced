"""La cartella LICENZE/ del pacchetto di rilascio, da data/motore/crediti.toml (tools/pipeline/crediti.py).

Scrive in USCITA:
- CREDITI.txt: i crediti leggibili, nelle tre categorie di crediti.toml (originale, nostro, terzi). Per ogni opera di
  terzi che entra nel pacchetto: titolo, autore, licenza con l'indirizzo del testo, fonte, cosa e' stato cambiato e i
  file che ne derivano; in fondo l'elenco dei file sotto CC BY-SA, che restano sotto quella licenza;
- PROPRIETARI.txt: i file del gioco del 1989 (Electronic Arts) e, con --mt32, i brani resi con le ROM Roland MT-32
  (data/mt32/ nel pacchetto: il gioco li cerca accanto ai dati, prima della cache dell'utente):
  uso personale, non ridistribuibili. Con --base dice che quei file non ci sono;
- un file per ogni licenza del codice di terzi compilato nel gioco o messo in lib/ (Lua.txt, tomlplusplus.txt,
  ymfm.txt, SDL3.txt, sndio.txt) e dei caratteri incorporati nei PDF del manuale (Charis.txt, Liberation.txt,
  LiberationSansNarrow.txt, JetBrainsMono.txt, DejaVu.txt), copiato dai testi che stanno nel progetto
  (`testo_licenza` delle voci, nome in `file_licenza`). Un testo che manca ferma lo script: non si scarica. Con
  --testi CARTELLA (per esempio la LICENZE/ del repo pubblico, che non ha tools/deps), un testo che manca si prende
  da CARTELLA/<file_licenza>, gia' scritto da questo script;
- LEGGIMI.txt: l'indice della cartella.

Lo chiama tools/rilascio/pacchetto_linux.sh. Legge solo il progetto e scrive solo in USCITA.
Uso: tools/venv/bin/python -I tools/pipeline/licenze.py USCITA [--mt32 CARTELLA_DEI_WAV] [--base] [--radice R] [--testi CARTELLA]
"""
import argparse, os, re, sys, textwrap, tomllib

# la lingua (docs/traduzione_en/convenzioni.md): gli stessi file anche in inglese, CREDITS.txt, OWNERS.txt e README.txt
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'lingua'))
from catalogo import T, Tf, imposta_lingua, inglese  # noqa: E402

LARGHEZZA = 100
TESTI_CC = {'by': 'https://creativecommons.org/licenses/by/{v}/', 'by-sa': 'https://creativecommons.org/licenses/by-sa/{v}/'}
# il pacchetto porta data/motore, data/suoni e data/missioni (tools/rilascio/pacchetto_linux.sh)
NEL_PACCHETTO = ('data/motore/', 'data/suoni/', 'data/missioni/')


def indirizzo_licenza(licenza):
    l = licenza.lower().replace('-by', ' by').replace('cc-', 'cc ')
    if 'cc0' in l:
        return 'https://creativecommons.org/publicdomain/zero/1.0/'
    m = re.search(r'cc by(-sa)? (\d\.\d)', l.replace('by sa', 'by-sa'))
    return TESTI_CC['by-sa' if m.group(1) else 'by'].format(v=m.group(2)) if m else ''


def a_capo(testo, rientro='  '):
    return textwrap.fill(testo, LARGHEZZA, initial_indent=rientro, subsequent_indent=rientro + '  ',
                         break_long_words=False, break_on_hyphens=False)


def elenco_file(derivati, rientro='    ', massimo=None):
    r = [f'{rientro}{d}' for d in derivati[:massimo]]
    if massimo and len(derivati) > massimo:
        r.append(rientro + Tf('... e altri {}', len(derivati) - massimo))
    return r


def nel_pacchetto(v, base):
    if base and v['categoria'] == 'originale':
        return []
    return [d for d in v['derivati'] if d.startswith(NEL_PACCHETTO)]


def modifiche_foto(v):
    m = []
    if any(d.endswith(('.spr', '.mdl')) for d in v['derivati']):
        m.append(T('ritagliata e proiettata come tessitura sul modello 3D e negli sprite della classe'))
    if any(d.endswith('.img') for d in v['derivati']):
        m.append(T('ridotta a 320x200 in 16 grigi per il Museo'))
    return '; '.join(m)


def testo_licenza(radice, voce, testi=None):
    # un clone pubblico non ha tools/deps: il testo gia' scritto in una LICENZE/ precedente (--testi)
    percorsi = [t.strip() for t in voce['testo_licenza'].split(' + ')]
    if testi and not all(os.path.isfile(os.path.join(radice, t)) for t in percorsi):
        f = os.path.join(testi, voce['file_licenza'])
        if os.path.isfile(f):
            return open(f, encoding='utf-8').read()
    return '\n\n'.join(un_testo(radice, voce, t.strip()) for t in voce['testo_licenza'].split(' + '))


def un_testo(radice, voce, percorso):
    f = os.path.join(radice, percorso)
    if not os.path.isfile(f):
        sys.exit(f"{voce['titolo']}: manca il testo della licenza {percorso} (non si scarica: va messo nel progetto)")
    t = open(f, encoding='utf-8').read()
    if f.endswith('lua.h'):   # il riquadro della licenza in fondo all'header
        m = re.search(r'/\*{10,}\n(\* Copyright.*?)\*{10,}/', t, re.S)
        if not m:
            sys.exit('licenza di Lua non trovata in fondo a lua.h')
        t = re.sub(r'^\* ?', '', m.group(1), flags=re.M)
    if 'Permission' not in t and 'License' not in t and 'LICENSE' not in t:
        sys.exit(f"{percorso}: non sembra il testo di una licenza")
    return t.rstrip() + '\n'


def crediti(voci, base):
    t = T('688 ATTACK SUB - REMAKE (MELCHIOR): CREDITI')
    r = [t, '=' * (len(t) if inglese() else 42), '',   # 42: la riga dell'italiano com'era
         a_capo(T('Generato da tools/pipeline/licenze.py da data/motore/crediti.toml, che resta nel pacchetto con tutte le '
                'voci (anche le fonti solo consultate). Tre categorie: il gioco originale del 1989, proprieta\' di '
                'Electronic Arts; il lavoro di questo progetto; le opere di terzi, ognuna con la sua licenza. Un file '
                'puo\' derivare da piu\' voci: i suoi obblighi si sommano.'), ''), '']

    t = T('1. IL GIOCO ORIGINALE')
    r += [t, '-' * len(t), '',
          a_capo(T('688 Attack Sub, Electronic Arts, 1989 (copyright 1988). Software (c) 1988 John W. Ratcliff; progetto '
                 'di John W. Ratcliff, Paul Grace e Randall Breen; produttore Paul Grace; grafica di Michael Kosaka e '
                 'Wilfredo J. Aguilar; effetti sonori e musica dei titoli di Rob Hubbard; manuale di David Luoto. '
                 'Il remake non e\' affiliato a Electronic Arts.'), ''), '']
    orig = [v for v in voci if v['categoria'] == 'originale']
    if base:
        r += [a_capo(T('I file ricavati dal gioco originale NON sono in questo pacchetto: vanno presi dalla copia del '
                     'giocatore. Quali sono: data/motore/crediti.toml, voci con categoria = "originale".'), ''), '']
    else:
        r += [a_capo(T('Questo pacchetto contiene file ricavati dal gioco originale, per uso personale: l\'elenco e\' in '
                     'PROPRIETARI.txt.'), ''), '']
        for v in orig:
            r.append(a_capo(f"- {T(v['titolo'])}: " + Tf('{} file', len(v['derivati'])), ''))
        r.append('')

    t = T('2. IL LAVORO DEL PROGETTO')
    r += [t, '-' * len(t), '',
          a_capo(T('Motore (bin/melchior688), strumenti della sandbox (bin/serie_sandbox, bin/serie_ab), manuale '
                 '(manuale/), dati, missioni, modelli 3D, sprite, font, musica FM ed effetti sintetizzati sono '
                 'fatti da melchior-688. Le musiche FM e i loro timbri sono dichiarati CC0. I numeri dei dati vengono '
                 'dai dossier di ricerca del progetto, con la fonte campo per campo.'), ''), '']
    for v in voci:
        if v['categoria'] == 'nostro' and nel_pacchetto(v, base):
            r += [a_capo(f"- {T(v['titolo'])} (" + Tf('{} file', len(nel_pacchetto(v, base))) + f"). {T(v['nota'])}", '')]
    r.append('')

    t = T('3. OPERE DI TERZI')
    r += [t, '-' * len(t), '']
    for titolo, gruppo in (('3.1 Codice', 'librerie'), ('3.1b Caratteri incorporati nei PDF del manuale', 'caratteri dei PDF')):
        r += [T(titolo), '']
        for v in voci:
            if v['gruppo'] == gruppo:
                file = ' ' + Tf('Testo della licenza: {}.', v['file_licenza']) if v.get('file_licenza') else ''
                r += [a_capo(f"- {T(v['titolo'])}, {v['autore']}. " + Tf('Licenza {}.', T(v['licenza'])) + f" {v['url']}. " + Tf('Uso: {}.', T(v['uso'])) + file,
                             ''), '']

    terzi = [v for v in voci if v['categoria'] == 'terzi' and v['gruppo'] not in ('librerie', 'caratteri dei PDF')
             and nel_pacchetto(v, base)]
    sezioni = [('3.2 Foto e disegni', 'foto e disegni del kit', modifiche_foto),
               ('3.3 Suoni', 'suoni e musica', None),
               ('3.4 Batimetria, oceanografia, geografia e meteo', ('batimetria e oceanografia', 'meteo e clima'),
                'elaborati nei fondali, nelle carte, nei profili del suono e nel meteo del gioco')]
    for titolo, gruppi, cambiato in sezioni:
        gruppi = (gruppi,) if isinstance(gruppi, str) else gruppi
        sel = [v for v in terzi if v['gruppo'] in gruppi]
        obbligo = [v for v in sel if v['attribuzione'] or v['condivisione']]
        liberi = [v for v in sel if not (v['attribuzione'] or v['condivisione'])]
        r += [T(titolo), '']
        for v in obbligo:
            ind = indirizzo_licenza(v['licenza'])
            r += [a_capo(f"- {v['titolo']}", ''), a_capo(Tf('Autore: {}', v['autore'])),
                  a_capo(Tf('Licenza: {}', v['licenza']) + (f' ({ind})' if ind else '')),
                  *([a_capo(Tf('Fonte: {}', v['url']))] if v['url'] else []),
                  a_capo(Tf('Modificato: {}', cambiato(v) if callable(cambiato) else T(cambiato or v['uso']))),
                  *([a_capo(T(v['nota']))] if v['nota'] else []), '  ' + T('File:'), *elenco_file(nel_pacchetto(v, base)), '']
        if liberi:
            r += [a_capo(Tf('Pubblico dominio e CC0 ({} opere): nessun obbligo, si citano per correttezza.', len(liberi)), ''), '']
            for v in liberi:
                fonte = f" <{v['url']}>" if v['url'] and ' ' not in v['url'] else ''
                r.append(a_capo(f"- {v['titolo']}. {v['autore'] or T('autore non indicato')}. {v['licenza']}.{fonte} "
                                + Tf('File: {}', ', '.join(nel_pacchetto(v, base))), ''))
            r.append('')
    mt32 = [] if base else [v for v in voci if v['gruppo'] == 'suoni e musica' and v['stato'] == 'proprietario']
    for v in mt32:
        r += [a_capo(f"- {T(v['titolo'])}: {v['autore']}. {T(v['nota'])}.", ''), '']

    sa = {}
    for v in terzi:
        if v['condivisione']:
            for d in nel_pacchetto(v, base):
                sa.setdefault(d, []).append(f"{v['licenza']}: {v['titolo']}")
    r += [T('3.5 File sotto CC BY-SA'), '',
          a_capo(T('Questi file derivano da opere CC BY-SA: restano sotto la stessa licenza (la versione piu\' alta fra le '
                 'loro fonti, o una successiva), con l\'attribuzione qui sopra. Il resto del pacchetto non ne e\' toccato.'),
                 ''), '']
    for d in sorted(sa):
        r += [f'  {d}', *[a_capo(s, '      ') for s in sa[d]]]
    r.append('')
    cons = sum(1 for v in voci if v['uso'] == 'consultata')
    t = T('4. FONTI CONSULTATE')
    r += [t, '-' * len(t), '',
          a_capo(Tf('{} foto e disegni sono serviti solo per misure e verifiche: nessun file del pacchetto ne deriva. '
                    'Sono in data/motore/crediti.toml con uso = "consultata".', cons), ''), '']
    return '\n'.join(r)


def proprietari(voci, base, mt32):
    t = T('FILE PROPRIETARI: USO PERSONALE, NON DISTRIBUIRE')
    r = [t, '=' * len(t), '']
    orig = [v for v in voci if v['categoria'] == 'originale']
    if base:
        n = sum(len(v['derivati']) for v in orig)
        r += [a_capo(T('Questo pacchetto NON contiene file del gioco originale ne\' brani resi con le ROM MT-32.'), ''), '',
              a_capo(Tf('Al primo avvio il gioco ricava {} file dalla copia di 688 Attack Sub (DOS, 1989) del giocatore e li '
                     'scrive nella sua casa, in ~/.local/share/melchior688/originale/ (o $XDG_DATA_HOME/melchior688/'
                     'originale). Sono per uso personale di chi possiede il gioco: non si ridistribuiscono. Il pacchetto ne '
                     'porta solo le impronte (data/motore/importazione/attesi.toml) e le traduzioni italiane dei testi, legate '
                     'all\'impronta dell\'inglese. Quali sono:', n), ''), '']
        for v in orig:
            r += [T(v['titolo']), a_capo(Tf('autori: {}', v['autore'])), '  ' + T('file (nella casa del giocatore, non qui):'),
                  *elenco_file(v['derivati']), '']
        return '\n'.join(r)
    n = sum(len(v['derivati']) for v in orig)
    r += [a_capo(Tf('{} file ricavati dal gioco originale (688 Attack Sub, Electronic Arts, 1989; software (c) 1988 John '
                 'W. Ratcliff). Sono qui solo per uso personale di chi possiede il gioco: non si ridistribuiscono.', n), ''), '']
    for v in orig:
        r += [T(v['titolo']), a_capo(Tf('autori: {}', v['autore'])), a_capo(Tf('nota: {}', T(v['nota']))), '  ' + T('file:'),
              *elenco_file(v['derivati']), '']
    if mt32:
        wav = sorted(f for f in os.listdir(mt32) if f.endswith('.wav'))
        v = next(v for v in voci if v['gruppo'] == 'suoni e musica' and v['stato'] == 'proprietario')
        r += [T(v['titolo']), a_capo(Tf('autori: {}', v['autore'])), a_capo(Tf('nota: {}', T(v['nota']))),
              a_capo(Tf('{} brani, nella cartella data/mt32/ del pacchetto:', len(wav)), '  ')] + elenco_file([f'data/mt32/{w}' for w in wav]) + ['']
    return '\n'.join(r)


def leggimi(scritti, base):
    t = T('LICENZE E CREDITI')
    cred, prop = T('CREDITI.txt'), T('PROPRIETARI.txt')
    r = [t, '=' * len(t), '',
         f'  {cred:<25} ' + T('crediti di tutto il pacchetto: gioco originale, progetto, opere di terzi'),
         f'  {prop:<25} ' + (T('nessun file proprietario in questo pacchetto') if base else
                             T('i file del gioco originale e i brani MT-32: uso personale'))]
    for nome, (voce, _) in scritti.items():
        r.append(f"  {nome:<25} {T(voce['titolo'])} ({T(voce['licenza'])}): {T(voce['uso'])}")
    return '\n'.join(r + ['']) + '\n'


def main():
    a = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    a.add_argument('uscita')
    a.add_argument('--mt32', help='la cartella dei WAV MT-32 messi nel pacchetto (solo nel privato)')
    a.add_argument('--base', action='store_true', help='pacchetto senza i file dell\'originale e senza MT-32')
    a.add_argument('--testi', help='i testi delle licenze che mancano nel progetto, da una LICENZE/ gia\' scritta (repo pubblico)')
    a.add_argument('--radice', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
    o = a.parse_args()
    if o.base and o.mt32:
        sys.exit('--base e --mt32 insieme: i brani MT-32 vanno solo nel pacchetto privato')
    radice = os.path.normpath(o.radice)
    voci = tomllib.load(open(os.path.join(radice, 'data/motore/crediti.toml'), 'rb'))['asset']
    scritti = {}
    for v in voci:
        if v.get('testo_licenza'):
            scritti[v['file_licenza']] = (v, testo_licenza(radice, v, o.testi))
    os.makedirs(o.uscita, exist_ok=True)
    for nome, (_, t) in scritti.items():
        open(os.path.join(o.uscita, nome), 'w', encoding='utf-8').write(t)
    for lingua, nomi in (('it', ('CREDITI.txt', 'PROPRIETARI.txt', 'LEGGIMI.txt')), ('en', ('CREDITS.txt', 'OWNERS.txt', 'README.txt'))):
        imposta_lingua(lingua)   # in inglese gli stessi tre file coi nomi inglesi (traduzione, 14/12/2026)
        open(os.path.join(o.uscita, nomi[0]), 'w', encoding='utf-8').write(crediti(voci, o.base))
        open(os.path.join(o.uscita, nomi[1]), 'w', encoding='utf-8').write(proprietari(voci, o.base, o.mt32))
        open(os.path.join(o.uscita, nomi[2]), 'w', encoding='utf-8').write(leggimi(scritti, o.base))
    imposta_lingua('it')
    print(f"licenze: {len(scritti) + 6} file in {o.uscita}" + (' (base)' if o.base else ''))


if __name__ == '__main__':
    main()
