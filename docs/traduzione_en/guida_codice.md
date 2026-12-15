# Tradurre le stringhe del codice C++ (sessione A)

Come si portano in inglese i letterali di `engine/app`, `engine/missioni`, `engine/nucleo`, `engine/grafica`.
Le regole generali sono in `convenzioni.md`; i termini in `termini_A.md` e in `docs/traduzione/glossario.md` (letto
al contrario: l'inglese del 1989 vince).

## Il vincolo principale

**In italiano il gioco non deve cambiare di un byte.** `tr()` in italiano restituisce la stringa com'è, ma ogni
riscrittura (concatenazioni trasformate in modelli, numeri) deve produrre esattamente la stessa stringa italiana di
prima. Nel dubbio si lascia la concatenazione e si traducono i pezzi.

## Che cosa si traduce

Tutto quello che il giocatore vede o legge: etichette, pulsanti, menu, righe d'aiuto e di piede, messaggi della
barra, rapporti del sonarista e dell'equipaggio, testi del debriefing, delle statistiche, della carriera,
dell'editor, della sandbox, del replay, avvisi a schermo, nomi di sistemi, armi e stati mostrati nei pannelli.

Non si traduce:
- la diagnostica: `fprintf(stderr, …)`, `printf` delle opzioni senza finestra (`--verifica`, rapporti di prova),
  eccezioni che non arrivano a schermo, log;
- identificatori e chiavi: nomi di campi TOML/Lua, id di unità, classi, armi, comandi, nomi di file, chiavi di mappe,
  stringhe confrontate con `==`, `find`, `rfind` per decidere qualcosa;
- tutto ciò che si **scrive su file** e si rilegge (missioni dell'editor, tracce del replay, ordini, carriera,
  preferenze, codici di partita): il formato resta quello. Se lo stesso testo si scrive su file e si mostra, si
  traduce al momento di mostrarlo;
- il codice Lua generato (editor, `scenario_missione.cpp`): le stringhe sono codice o dati della missione;
- `engine/test`, `engine/strumenti`, `engine/importatore` (salvo la schermata d'importazione, che è in `app`);
- i commenti.

Le sigle e i nomi propri restano (SOSUS, TMA, CPA, LOFAR, nomi di navi e classi).

## Come

`#include "nucleo/lingua.hpp"` (namespace `m688`).

| Caso | Prima | Dopo |
|---|---|---|
| letterale | `scrivi(t, x, y, "PUNTI DI ROTTA")` | `scrivi(t, x, y, tr("PUNTI DI ROTTA"))` |
| concatenazione con valori | `"Siluro " + std::to_string(n) + " lanciato"` | `trf("Siluro {} lanciato", n)` |
| ordine diverso in inglese | | italiano `"{0} colpito da {1}"`, inglese `"{1} hit {0}"` |
| tabella costante | `static constexpr const char* ASW[] = {"FACILE", …}` … `ASW[i]` | `{N_("FACILE"), …}` … `tr(ASW[i])` |
| `std::string_view` costanti | `constexpr std::array<std::string_view, 7> NOMI = {"STOP", …}` | `N_("STOP")` nella tabella, `tr(NOMI[i])` dove si mostra |
| coppia già bilingue nei dati | `m.titolo_it` / `x.testo_it.empty() ? x.testo_en : x.testo_it` | `bil(m.titolo_it, m.titolo_en)` |
| interruttori `inglese_` locali | `inglese_ ? "EN" : "IT"` | `inglese()` globale (o `tr("IT")` col catalogo) |
| numero con decimali | `snprintf(b, n, "%.1f nodi", v)` con la virgola messa a mano | `trf("{} nodi", num(v, 1))` solo se prima usciva con la virgola; se usciva col punto, `std::snprintf` resta e si traduce solo `"nodi"` |
| testo che viene dai dati (TOML) | `scrivi(…, voce.nome)` | `tr(voce.nome)`; nel rapporto finale scrivere il file e il campo, perché A aggiunga la sorgente delle chiavi |

- `trf` accetta stringhe e interi; un `double` va prima formattato a stringa, come faceva il codice di prima.
- `tr` su un `const char*` restituisce `const char*`; su `std::string` restituisce `std::string` (per valore).
  Attenzione a `"a" + tr("b")` (due puntatori): scrivere `std::string("a") + tr("b")`.
- Testi che si confrontano dopo essere stati assegnati (per esempio `avviso_.rfind("CODICE LETTO", 0)`): o si
  confronta con `tr(...)` della stessa chiave, o meglio si usa un indicatore a parte. La logica deve restare giusta in
  tutte e due le lingue.
- Testo costruito nel nucleo e salvato (traccia del replay, registro): resta italiano nel dato, si traduce dove si
  mostra (`tr(campo)`), e il letterale d'origine si marca `N_(...)` perché entri nel catalogo.
- I segnaposto con un nome (`{COMANDANTE}`) restano uguali nell'inglese.

## Le traduzioni

Ogni sessione o agente scrive le sue in `data/motore/lingua/en/lavoro_<nome>.tsv`, una riga per chiave:

```
italiano<TAB>inglese
```

con `\n` per gli a capo e `\\` per la barra. La chiave è il letterale italiano **esatto** (spazi in testa e in coda
compresi). `tools/lingua/catalogo.py --aggiorna` poi raccoglie le chiavi dal codice e sposta le traduzioni nei
file `codice_<area>.tsv`.

Stile:
- Inglese americano, US Navy dell'epoca; registro asciutto da bordo. Le maiuscole come l'italiano accanto (etichette
  in MAIUSCOLO restano in MAIUSCOLO).
- **Spazio:** nelle etichette, nei pulsanti, nelle colonne e nelle righe di piede l'inglese non deve essere più
  lungo dell'italiano (contare i caratteri; se serve, abbreviare come fa la Marina: `CRS`, `SPD`, `DPT`, `BRG`,
  `RNG`, `TGT`). Nei paragrafi che vanno a capo da soli lo spazio non conta.
- Termini: `docs/traduzione_en/termini_A.md`. Un termine nuovo e ricorrente si aggiunge lì (una riga).

## Controllo

Dopo ogni file: `tools/lingua/sintassi.sh engine/<area>/src/<file>.cpp` (compila solo quel file, senza costruire).
Non lanciare `cmake --build` né le prove: la build è della sessione A.
