# Avanzamento B2a: volume 2, parti A, B e C

Da `docs/manuale_enhanced/2_riferimento/` a `docs/manuale_enhanced_en/2_riferimento/`. Convenzioni nella nota
condivisa `traduzione-B2a-convenzioni.md`; termini in `docs/traduzione_en/termini_B2a.md`.

| File | Parole (it) | Stato |
|---|---|---|
| 00_indice.md | 2356 | tradotto, controllato, riletto |
| A1_motore.md | 2791 | tradotto, controllato, riletto |
| A2_unita_coordinate_tempo.md | 2375 | tradotto, controllato, riletto |
| A3_missioni_originali.md | 2033 | tradotto, controllato, riletto |
| B1_dinamica_del_sottomarino.md | 3857 | tradotto, controllato, riletto |
| B2_casse_assetto_governo.md | 3471 | tradotto, controllato, riletto |
| B3_danni_del_battello.md | 6037 | tradotto, controllato, riletto |
| C1_equazione_del_sonar.md | 4300 | tradotto, controllato, riletto |
| C2_propagazione.md | 5551 | tradotto, controllato, riletto |
| C3_rumore_ambiente.md | 2973 | tradotto, controllato, riletto |
| C4_firme_acustiche.md | 9879 | tradotto, controllato, riletto |
| C5_elaborazione_e_presentazione.md | 7239 | tradotto, controllato, riletto |
| C6_antenna_rimorchiata.md | 5592 | tradotto, controllato, riletto |
| C7_sonar_attivo_e_bqs15.md | 6396 | tradotto, controllato, riletto |
| C8_audio.md | 4179 | tradotto, controllato, riletto |
| C9_periscopi.md | 12141 | tradotto, controllato, riletto |
| C10_radar_ed_esm.md | 5719 | tradotto, controllato, riletto |
| C11_radio.md | 5174 | tradotto, controllato, riletto |
| C12_navigazione.md | 7766 | tradotto, controllato, riletto |
| C13_tma.md | 3108 | tradotto, controllato, riletto |

Totale: 20 file, circa 108.000 parole, tutti tradotti il 14/12/2026. Ogni capitolo è passato dal controllo
automatico (intestazioni, blocchi di codice, righe di tabella, figure, blocchi generati identici, numeri, residui
d'italiano) ed è stato riletto a fronte dell'originale. Le sole differenze nei numeri vengono dalle date in prosa
(«October 28, 2026») e dalle migliaia col punto dell'italiano («30.000» → «30,000»).

## Lasciato ad altri

- **Sessione A:** i blocchi generati (`carriera_originali`, `compartimenti_battelli`, `scafi_sottomarini`,
  `sensori_sonar`, `suite_sonar`, `profili_suono`, `sorgenti_ambiente`, `righe_firme`, `transitori_acustici`,
  `firme_acustiche`, `tipi_civili`, `campioni_audio`, `sistemi_navigazione`, `punti_nave`, `teatri_navigazione`)
  hanno ancora il contenuto italiano. I testi a schermo dell'Enhanced citati (153) sono in `termini_B2a.md`, sezione
  «Testi a schermo», da allineare alle stringhe inglesi del gioco. Tipi di riga di C4: grid, pump, turbine,
  reduction gear, auxiliary (da usare nella tabella rigenerata).
- **Sessione D:** i titoli inglesi delle missioni della libreria citati nei nomi delle prove (‘The Cable Guard’,
  ‘Quarantine’, ‘The frigate's cable’) sono provvisori.
- **B1:** i titoli del volume 1 citati per numero (es. C10 §5: «§4.5 (ESM)», «§4.6 (The boat's radar)»).

## Incoerenze dell'originale italiano: risolte il 14/12 in tutte e due le lingue (docs/31, «Correzioni di fatto»)

- B1 §2: «passo fisso 1/30 s, capitolo A1»; A1 fissa 1/9 s per le missioni.
- C2 §2.2: perdita sul fondo di roccia sotto l'angolo critico 0,3 dB; la tabella del §3 dice 0,2 dB.
- C2 §2.5: Fær Øer in febbraio, strato 250 m, asse 650 m, CZ 51 km; la tabella generata e §2.8 danno 225 m, 600 m,
  54,9 km. Otranto in agosto: CZ 39,5 km nel testo, 41,4 km nella tabella.
- C5 §3: soglie di ANALIZZA attribuite alle misure del 07/11/2026; il §7 parla di quelle del 19/11/2026.
- C6 §8: rimanda a C1, C3, C5, C13, E3, B2, non a B1 e B3 che il testo cita.
- C7: §2.9 dice che dal 30/10/2026 anche l'IA tiene le mine scoperte dal BQS-15, §7 che le tiene solo il giocatore;
  cadenza del BQS-15: ogni 8 s in §2.9, ogni 2 s nel catalogo del §2.10.
- C10: Krivak, radar di navigazione 25 m e Head Net-C 28 m in §2.10, 24 m tutti e due nella tabella del §2.1; §3 dà
  le altezze dei radar come STIMA, §2.1 dice che dal 31/10 vengono dai modelli del kit.
- C11 §2.9: il rimando «(§2.8)» per l'errore del punto nave sembra §2.9.
