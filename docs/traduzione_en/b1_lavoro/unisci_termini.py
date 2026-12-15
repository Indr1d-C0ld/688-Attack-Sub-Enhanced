"""Unisce i termini dei lotti di B1 (b1_lavoro/termini_bN.md) in docs/traduzione_en/termini_B1.md.

Una riga per termine italiano, in ordine alfabetico; quando due lotti hanno scelto inglesi diversi per lo stesso
italiano la riga va in «Da riconciliare» con tutte le scelte. In testa le decisioni di B1 (DECISIONI, qui sotto).
Uso: python3 unisci_termini.py
"""
import pathlib
import re

QUI = pathlib.Path(__file__).resolve().parent
USCITA = QUI.parent / "termini_B1.md"

DECISIONI = """\
| Italian | English | Note |
|---|---|---|
| classico; Enhanced | the Classic; the Enhanced | edition names, capitalized |
| In arrivo (marcatore) | **Planned** | as Volume 2 (B2a); README and Volume 1 aligned |
| STIMA (marcatore) | **ESTIMATE** | |
| Centrale (F9, la stazione); la centrale (il locale) | Conn (F9); control room | decided by the main session, as A and the 1989 CONN |
| Radio, Stato, Manovra, Periscopio, Navigazione, Armi, Sonar (F2-F8) | Radio, Status, Ship Control, Periscope, Navigation, Weapons, Sonar | station names in the manual; Classic: the 1989 names (Radio Room, Status Panel, Ship's Control, Periscope, Navigation Board, Weapon Control, Sonar Room, CONN) |
| libretto di riconoscimento | recognition book | (B2a/B2b: "recognition booklet" once) |
| vetrino; vetrino di Dio | slide; God's-eye slide | decided by the main session for all; ch. 12 "The sandbox, the AI on a slide" |
| vista dal vivo (sandbox) | God's-eye view | decided by the main session for all (§12.5) |
| albo dei comandanti | Captains' Roster | decided by the main session for all |
| regolo di Ekelund | Ekelund ranging | as A; figure c13_ekelund: "The Ekelund ruler" (the strip itself) |
| testa (del siluro) | seeker | as A and Volume 2 |
| cono d'ombra poppiero; cono sordo (endfire, scia) | baffles; blind cone / deaf | |
| richiamo (USN) / biasimo (VMF) | reprimand / censure | career penalties |
| capitolo F1 §2.5; cap. 10; capitolo 11 del volume 1; appendice A | chapter F1 §2.5; ch. 10; chapter 11 of Volume 1; Appendix A | fixed forms, recognized by the PDF converter |
| note di lavoro (Autore, Revisione, Stato, Curatore, Indice approvato) | Author, Review, Status, Editor, Index approved | fixed forms, stripped from the PDF |
"""


def righe(testo):
    for r in testo.splitlines():
        if not r.startswith("|") or re.match(r"^\|\s*-", r) or re.match(r"^\|\s*Italian\s*\|", r, re.I):
            continue
        celle = [c.strip() for c in re.split(r"(?<!\\)\|", r.strip())[1:-1]]
        if len(celle) >= 2 and celle[0]:
            yield celle[0], celle[1], (celle[2] if len(celle) > 2 else "")


def main():
    termini = {}
    for f in sorted(QUI.glob("termini_b*.md"), key=lambda p: int(re.search(r"\d+", p.stem).group())):
        lotto = f.stem.split("_")[1]
        for it, en, nota in righe(f.read_text(encoding="utf-8")):
            termini.setdefault(it, []).append((en, nota, lotto))
    uniche, conflitti = [], []
    for it in sorted(termini, key=lambda s: s.lower().strip("«»*`“")):
        scelte = termini[it]
        diversi = {en.lower().strip("*`“” ") for en, _, _ in scelte}
        if len(diversi) == 1:
            en, nota, _ = scelte[0]
            lotti = ", ".join(sorted({l for _, _, l in scelte}))
            uniche.append(f"| {it} | {en} | {nota}{' — ' if nota else ''}{lotti} |")
        else:
            conflitti.append(f"| {it} | " + " / ".join(f"{en} ({l})" for en, _, l in scelte) + " | |")
    testo = ["# Termini della sessione B1 (manuale, volumi 1 e 4)", "",
             "Italiano → inglese americano, US Navy e NATO dell'epoca. Generato da `b1_lavoro/unisci_termini.py` dai",
             "termini dei dieci lotti di traduzione (`b1_lavoro/termini_bN.md`); le decisioni di B1 vincono sulle righe",
             "dei lotti. Le scritte dello schermo sono proposte: valgono quelle del catalogo di A",
             "(`data/motore/lingua/en/`) quando ci sono, e il manuale si allinea.", "",
             "## Decisioni di B1", "", DECISIONI,
             f"## Da riconciliare ({len(conflitti)})", "", "| Italian | English (lotto) | |", "|---|---|---|", *conflitti, "",
             f"## Termini e scritte dei lotti ({len(uniche)})", "", "| Italian | English | Note — lotti |", "|---|---|---|",
             *uniche, ""]
    USCITA.write_text("\n".join(testo), encoding="utf-8")
    print(f"{USCITA}: {len(uniche)} termini, {len(conflitti)} da riconciliare")


if __name__ == "__main__":
    main()
