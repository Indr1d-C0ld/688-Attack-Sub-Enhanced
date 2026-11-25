# 13. Installazione e file del gioco originale

*Vale per il classico e per l'Enhanced. Il meccanismo: `docs/30_importatore_originale.md`.*

Il gioco si distribuisce in due forme:

- il **pacchetto base**, che si può dare a chiunque: contiene il programma, i dati del progetto, il manuale e le
  traduzioni, ma **nessun file di Electronic Arts**;
- il **pacchetto privato**, per uso personale, che ha già dentro anche i file ricavati dal gioco del 1989.

Con il pacchetto base, al primo avvio il gioco ricava quei file dalla **tua copia** di *688 Attack Sub* (versione DOS,
1989). Lo fa una volta sola, in pochi secondi, e li tiene nella tua cartella personale, mai nel pacchetto.

## 13.1 Cosa serve

La cartella del gioco DOS (quella con `GAME.EXE`), oppure lo zip che la contiene. Il gioco ne legge sei file:

| File | Cosa ci prende |
|---|---|
| `GAME.EXE` | il font dell'originale, i testi di bordo in inglese (per legarli alla traduzione), i nomi delle classi |
| `CALLS.EXE` | la musica dei titoli, nelle tre versioni AdLib, Tandy e Covox |
| `TITLE.PAK`, `TITLE.PAL` | la schermata dei titoli |
| `DISK1.MLB` | le palette del giorno e della notte, le 22 missioni (script e briefing) |
| `DISK2.MLB` | la schermata principale e i sei suoni del classico |

I file si aprono in sola lettura: la copia del 1989 resta com'è. Contano il contenuto e non i nomi, maiuscoli o
minuscoli. La cartella può stare anche dentro un'altra (fino a tre livelli). La versione provata è quella con
`GAME.EXE` del 12 giugno 1989. La versione Amiga ha formati diversi e non va.

## 13.2 Il primo avvio

Se mancano i file dell'originale, il gioco si apre sulla schermata **FILE DEL GIOCO ORIGINALE**:

1. elenca le copie che trova da sé: nella cartella personale (anche in `Games`, `dosbox`, `.dosbox`, `Scaricati`,
   `Downloads`, `Documenti`) e nei dischi collegati (`/media`, `/run/media`). Si sceglie col numero o con le frecce e
   **Invio**;
2. **C** apre la finestra di sistema per scegliere la cartella;
3. **P** fa scrivere il percorso a mano (si parte dalla cartella personale), poi **Invio**;
4. **R** ripete la ricerca.

Durante l'importazione una barra mostra il passo in corso; la musica è la parte più lunga. Alla fine il rapporto dice
quanti file sono pronti e quali no, e perché. **Invio** porta al gioco.

Da riga di comando, senza finestra:

```bash
./688.sh --importa "/percorso/della/cartella/688 attack sub"
```

Accetta anche lo zip. Il rapporto esce sul terminale. Con `--schermata importazione` si riapre la schermata per
importare di nuovo, per esempio da un'altra copia.

## 13.3 Dove finiscono i file

In `~/.local/share/melchior688/originale/` (se è impostata `XDG_DATA_HOME`, in `$XDG_DATA_HOME/melchior688/originale/`):

- `motore/` e `missioni/`: i file ricavati, con la stessa struttura del pacchetto;
- `importazione.toml`: il rapporto dell'ultima importazione (data, origine, versione riconosciuta, esito file per
  file);
- `vista/`: la cartella dei dati che il gioco legge. È fatta di collegamenti al pacchetto, con in mezzo i file
  ricavati. Si rifà a ogni avvio, quindi il pacchetto si può spostare o aggiornare senza importare di nuovo.

**Sono per uso personale:** non vanno ridistribuiti, come il gioco da cui vengono.

## 13.4 Come il gioco controlla i file

Il pacchetto non contiene i file dell'originale ma conosce la loro impronta (SHA-256). Ogni file ricavato si confronta
con la sua impronta e si installa **solo se è identico** a quello che il progetto usa. Per questo il classico resta
uguale al 1989 anche col pacchetto base. L'unica eccezione è la musica dei titoli per Tandy: il suo filtro rifatto
può differire negli arrotondamenti, e si confronta con una «firma» del brano (lunghezza e intensità di ogni decimo di
secondo).

Le traduzioni italiane dei briefing e dei messaggi di bordo viaggiano nel pacchetto legate al testo inglese: se il
testo della tua copia è diverso, la traduzione non si applica e quel file non si installa.

## 13.5 Se manca qualcosa

| Manca | Cosa succede |
|---|---|
| palette, font, messaggi di bordo, kit delle missioni rapide (ricavati da `SCENE1A` e `SCENE3B`) | il gioco non parte: resta la schermata d'importazione, che lo dice |
| una missione originale | quella missione non compare nell'elenco |
| la musica dei titoli | niente musica del 1989 nel menu (restano FM e MT-32) |
| uno dei suoni del classico | il classico senza i suoi campioni |
| le schermate dei titoli | manca solo la vista delle schermate originali (`--immagine TITLE`) |

Un file la cui impronta non torna non si installa, e il rapporto lo dice. Se hai una versione del gioco che il
rapporto chiama «non riconosciuta», le impronte dei sei file letti stanno in `importazione.toml`: mandandole al
progetto, la versione si può aggiungere.
