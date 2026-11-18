# Grafica PixelLab

Le immagini di questa cartella sono generate con **PixelLab** (https://pixellab.ai), il servizio di pixel art
generata (Pixel Heart AB, Stoccolma), il 17 e 18/11/2026, e usate secondo i suoi termini di servizio
(https://pixellab.ai/termsofservice). Dal 18/11/2026 sono la grafica di base dell'Enhanced (mai del classico);
`--grafica-procedurale`, o `grafica = "procedurale"` nella sezione `[schermo]` di `~/.config/melchior688/preferenze.toml`,
riporta centrali e ritratti disegnati dal codice. Senza questa cartella il gioco usa da solo quelli del codice.

## Condizioni d'uso (lette il 18/11/2026, termini aggiornati al 30/10/2026)

- Proprieta': le immagini generate sono di chi le crea (sezioni 1.3 e 3.3), per usi commerciali e non, senza bisogno di
  permessi.
- Distribuzione: si possono usare, modificare e distribuire per qualunque scopo (sezione 3.3), quindi anche dentro il
  gioco; i termini non distinguono fra piani gratuiti e a pagamento.
- Citazione: non e' richiesta. La diamo comunque, qui e nei crediti del manuale.
- Unico limite: le immagini non si possono usare per addestrare altri modelli senza il permesso scritto di PixelLab
  (sezioni 1.2 e 3.3). Chi le riusa da questo pacchetto deve rispettarlo.
- Chi le genera risponde del fatto che non violino diritti di terzi (sezione 3.3): sono uniformi e interni generici,
  senza marchi, nomi o volti di persone reali.

- `centrale_688.img`, `centrale_alfa.img`: le centrali del 688 e dell'Alfa (vista F9), con le targhette vuote.
  Generate con `create_image_pro` e ritoccate con `edit_image` (scritte tolte; sull'Alfa operatori in tuta senza berretto).
- `usn_*.img`, `vmf_*.img`: ritratti dei comandanti, quattro volti per marina, ciascuno in due eta' e con la visiera
  liscia o con le foglie di quercia. Generati con `create_image_pro`, invecchiati o ringiovaniti con
  `edit_image_pro_flash`, ripuliti con `inpaint_image_pro_flash` a maschera (petto senza distintivi, controspalline
  lisce, visiere).

Quello che il gioco aggiunge sopra non viene da PixelLab: scritte delle targhette, spie, pennelli dei radar e schermi
delle centrali; barretta dei nastrini, dolphins, Command at Sea, rombo, distintivo del comandante, strisce e stelle
delle controspalline nei ritratti.

Gli originali PNG, le maschere e gli script stanno in `docs/prove_pixellab/` e `tools/pixellab_gioco/`
(`converti.py` rifa questa cartella).
