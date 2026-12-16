# 13. Installazione e file del gioco originale

*Vale per il classico e per l'Enhanced. Il meccanismo: `docs/30_importatore_originale.md`.*

Il gioco si distribuisce in due forme:

- il **pacchetto base**, che si può dare a chiunque: contiene il programma, i dati del progetto, il manuale e le
  traduzioni, ma **nessun file di Electronic Arts**;
- il **pacchetto privato**, per uso personale, che ha già dentro anche i file ricavati dal gioco del 1989.

Tutti e due esistono per **Linux** (un `.tar.xz`) e per **Windows** (uno `.zip`), x86-64: stessi dati, stesso manuale,
stesse partite. Come si avvia e dove scrive su ciascun sistema è in §13.6.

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
   `Downloads`, `Documenti`) e nei dischi collegati (`/media`, `/run/media`). Su Windows: nella cartella dell'utente
   (anche `Desktop`), in `C:\GOG Games`, `C:\Games`, `C:\DOSBox`, `C:\DOSGAMES`, `C:\688` e negli altri dischi, da
   `D:` in poi. Si sceglie col numero o con le frecce e **Invio**;
2. **C** apre la finestra di sistema per scegliere la cartella;
3. **P** fa scrivere il percorso a mano (si parte dalla cartella personale), poi **Invio**;
4. **R** ripete la ricerca.

Durante l'importazione una barra mostra il passo in corso; la musica è la parte più lunga. Alla fine il rapporto dice
quanti file sono pronti e quali no, e perché. **Invio** porta al gioco.

Da riga di comando, senza finestra:

```bash
./688.sh --importa "/percorso/della/cartella/688 attack sub"
```

Su Windows, da `cmd` o PowerShell nella cartella del pacchetto:

```bat
bin\melchior688.exe --importa "C:\Giochi\688 attack sub"
```

Accetta anche lo zip. Il rapporto esce sul terminale. Con `--schermata importazione` si riapre la schermata per
importare di nuovo, per esempio da un'altra copia.

## 13.3 Dove finiscono i file

In `~/.local/share/melchior688/originale/` (se è impostata `XDG_DATA_HOME`, in `$XDG_DATA_HOME/melchior688/originale/`);
su Windows in `%APPDATA%\melchior688\originale\`:

- `motore/` e `missioni/`: i file ricavati, con la stessa struttura del pacchetto;
- `importazione.toml`: il rapporto dell'ultima importazione (data, origine, versione riconosciuta, esito file per
  file);
- `vista/`: la cartella dei dati che il gioco legge. È fatta di collegamenti al pacchetto, con in mezzo i file
  ricavati. Si rifà quando il pacchetto o l'importazione cambiano, quindi il pacchetto si può spostare o aggiornare
  senza importare di nuovo. Su Windows i collegamenti sono *hard link* ai file del pacchetto (non occupano spazio);
  se il pacchetto sta su un altro disco rispetto a `%APPDATA%`, i file si copiano (circa 220 MB).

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

## 13.6 Linux e Windows

| | Linux | Windows |
|---|---|---|
| Sistema | x86-64 recente (Debian 13, Ubuntu 24.04, Fedora 39 o successive) | Windows 10 (1903 o successiva) o 11, 64 bit |
| Pacchetto | `melchior688-anteprima-…-linux-x86_64.tar.xz` | `melchior688-anteprima-…-windows-x86_64.zip` |
| Avvio | `./688.sh` o `bin/melchior688` | `688.bat` o `bin\melchior688.exe` (doppio clic) |
| Librerie nel pacchetto | `lib/`: SDL3, sndio | `bin\`: `SDL3.dll`, `libc++.dll`, `libunwind.dll` |
| Partite, carriera, replay, missioni | `~/.local/share/melchior688/` | `%APPDATA%\melchior688\` |
| Preferenze e tasti | `~/.config/melchior688/` | `%APPDATA%\melchior688\` |
| Cache (brani MT-32 resi a parte) | `~/.cache/melchior688/` | `%LOCALAPPDATA%\melchior688\` |

Non c'è niente da installare: si estrae l'archivio dove si vuole e si avvia. Lo zip di Windows va estratto tutto,
non aperto e lanciato da dentro. Il gioco non scrive mai nella cartella del pacchetto, che può anche stare dove non
si scrive (`C:\Program Files`). Per togliere il gioco basta cancellare la cartella; le partite restano nelle cartelle
dell'utente qui sopra.

Su Windows:

- gli eseguibili non sono firmati: la prima volta SmartScreen può dire che l'app non è riconosciuta; **Ulteriori
  informazioni**, poi **Esegui comunque**;
- dietro la finestra del gioco non si apre nessuna console. Lanciato da `cmd` o PowerShell con delle opzioni (per
  esempio `688.bat --lingua en` o `bin\melchior688.exe --missione SCENE1A`), i messaggi escono in quella console;
- le cartelle con lettere accentate o spazi (`C:\Users\Niccolò\Giochi\688`) vanno bene;
- le serie della sandbox (tasti S e A delle regolazioni) lanciano `serie_sandbox.exe` e `serie_ab.exe` da `bin\`,
  senza aprire finestre;
- la versione per Windows è nuova: è compilata da Linux e provata sotto Wine. Le partite sono le stesse di Linux,
  numero per numero: con lo stesso seme, lo stesso codice di missione rapida o lo stesso codice partita si gioca la
  stessa partita, e i replay passano da un sistema all'altro. Per questo il gioco porta con sé le funzioni
  matematiche di Linux (glibc) invece di usare quelle di Windows (`docs/32_windows.md`).
