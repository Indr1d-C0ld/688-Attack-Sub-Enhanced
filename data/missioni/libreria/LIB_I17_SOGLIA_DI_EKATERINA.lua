-- LIB_I17_SOGLIA_DI_EKATERINA: missione dell'editor (engine/missioni/src/scenario_missione.cpp), autore Libreria di Melchior 688.
-- Formato: docs/09_schema_missioni.md. Lo scenario e' nel blocco `editor`: l'editor lo rilegge e riscrive il file.

local script = {}

-- parametro i del comando del giocatore (p), oppure il valore scritto nello script
local function par(p, i, predefinito) if p ~= nil and p[i] ~= nil then return p[i] end return predefinito end

local missione = {
  formato = 1,
  id = "LIB_I17_SOGLIA_DI_EKATERINA",
  titolo = { it = "La soglia di Ekaterina", en = "The Yekaterina Sill" },
  lato = "urss",
  teatro = "kunashir",
  posa = { metodo = "rapida", centro = { lat = 44.45, lon = 146.65 }, metri_per_unita = { x = 37.04, y = 37.04 }, moto_classico_m_s_per_nodo = 0.514444, nota = "posizioni in metri sul teatro, velocita' vere anche nel classico" },
  data = "1989-03-20", ora_utc = 18,
  dotazione = { type53 = 18, esca = 4 },
  tubi = { "type53", "type53", "type53", "type53", "type53", "esca", "esca" },
  deposito = { type53 = 18, esca = 4, esca_mobile = 2 },
  tipo_missione = "antisom",
  armi = {
    type53 = { classe = "type53", velocita_kn = 45.7143, corsa_s = 240, filo_s = 170, danno = 100, rumore = 18, testa = 15, virata_gradi_s = 9, quota_max_m = 548.64, gestore = "KR3B_0631" },
    esca = { gestore = "KR3B_0700" },   -- senza modello di corsa (missile o esca: vedi lo script)
  },
  gestori_giocatore = {
    punto_di_rotta = "KR3B_0763",
    telegrafo = "KR3B_0775",
    quota = "KR3B_077a",
    timone = "KR3B_0781",
    pilota_automatico_off = "KR3B_07dd",
    periscopio = "KR3B_07e5",
    carica_tubo_1 = "KR3B_0789",
    carica_tubo_2 = "KR3B_0792",
    carica_tubo_3 = "KR3B_079b",
    carica_tubo_4 = "KR3B_07a4",
    carica_tubo_5 = "KR3B_07ad",
    carica_tubo_6 = "KR3B_07b6",
    carica_tubo_7 = "KR3B_07bf",
    schiera_cala = "KR3B_07e9",
    schiera_recupera = "KR3B_07f9",
    schiera_persa = "KR3B_0805",
    designa_bersaglio = "KR3B_080f",
    posizione = "KR3B_0814",
    antenna = "KR3B_07ef",
    guida_e0 = "KR3B_0736",
    guida_e1 = "KR3B_073b",
    guida_e2 = "KR3B_0745",
  },
  carriera = false,   -- missione fuori carriera
  aereo_asw = {
    { unita = 5, missione = "caccia", situazione = "pace", bersagli = {  }, equipaggio = "medio",
      base_unita = 4, zona = { x = 13483, y = 23349.9, raggio_m = 15000 } },
    { unita = 6, missione = "caccia", situazione = "pace", bersagli = {  }, equipaggio = "medio",
      base = { x = 98128.3, y = 89656.3 }, zona = { x = 13483, y = 23349.9, raggio_m = 15000 } },
  },
  obiettivi = {
    { id = "trovato", tipo = "scoprire", unita = { 2 },
      testo = { it = "Trovare e classificare il sottomarino americano", en = "Find and classify the American submarine" } },
    { id = "seguito", tipo = "contatto", unita = { 2 }, minuti = 30,
      testo = { it = "Tenerlo: 30 minuti di contatto", en = "Hold him: 30 minutes of contact" } },
    { id = "rapporto", tipo = "variabile", minimo = 1, entro_s = 8100, indice = 302, almeno = 1,
      testo = { it = "Riferire da acqua libera prima che il Delta passi il varco", en = "Report from open water before the Delta passes the gap" } },
    { id = "occulto", tipo = "variabile", minimo = 1, primario = false, indice = 305, almeno = 1,
      testo = { it = "Non farsi classificare dall'americano", en = "Avoid being classified by the American" } },
    { id = "vivo", tipo = "sopravvivere",
      testo = { it = "Riportare a casa il battello", en = "Bring the boat home" } },
  },
  briefing = {
    it = { "ORDINI DI MISSIONE", "DA: Comando della Flotta del Pacifico", "A: K-463 (PROGETTO 705)", "OGG.: LA SOGLIA DI EKATERINA", "20 marzo 1989, ore 1800Z (le 5 del mattino). Teatro: Stretto di Ekaterina, fra Kunashir e Iturup, lato di Okhotsk. Pace. Pack di primo anno.", "Fra due ore un Delta III rientra nel bastione dal Pacifico, per lo stretto. Il SOSUS e un Il-38 dicono che un sottomarino americano gira da giorni sotto il margine del pack, a nord della soglia.", "Ripulite la soglia: trovatelo, classificatelo, tenetelo, e riferite prima che il Delta passi il varco. Sotto la banchisa arriva solo l'ELF: per trasmettere serve acqua libera, una polynya o il margine.", "Nel canale profondo dello stretto c'e' il nostro sbarramento di mine a razzo, in sicurezza in tempo di pace, con un varco di 2,5 km dal lato di Kunashir: e' sulla carta. L'americano e' uno Sturgeon: il suo sonar da ghiaccio guarda la volta, non le mine. Per uscire seguira' il canale profondo, e il canale passa dal varco. Sapete dove passera'.", "Il battello e' un Alfa al posto di un Victor III della Flotta del Pacifico. Regole d'ingaggio: tempo di pace. Armi trattenute.", "Tempo a disposizione: 3 ore.", "Nota: inedita, sullo sfondo dei bastioni di Okhotsk e dei battelli americani nell'Okhotsk degli anni '70 e '80. Nomi e unita' di fantasia." },
    en = { "MISSION ORDERS", "FM: PACIFIC FLEET HQ", "TO: K-463 (PROJECT 705)", "SUBJ: THE YEKATERINA SILL", "20 March 1989, 1800Z (5 in the morning). Theater: Yekaterina Strait, between Kunashir and Iturup, Okhotsk side. Peace. First-year pack.", "In two hours a Delta III returns to the bastion from the Pacific, through the strait. SOSUS and an Il-38 report an American submarine circling for days under the edge of the pack, north of the sill.", "Clear the sill: find him, classify him, hold him, and report before the Delta passes the gap. Under the ice only ELF gets through: to transmit you need open water, a polynya or the ice edge.", "In the deep channel of the strait lies our rocket-mine barrier, safed in peacetime, with a 2.5 km gap on the Kunashir side: it is on the chart. The American is a Sturgeon: her ice sonar watches the canopy, not mines. To get out she will follow the deep channel, and the channel runs through the gap. You know where she will pass.", "Your boat is an Alfa standing in for a Pacific Fleet Victor III. Rules of engagement: peacetime. Weapons hold.", "Time available: 3 hours.", "Note: original, set against the Okhotsk bastions and the American boats in the Sea of Okhotsk in the 1970s and 1980s. Names and units are fictional." },
  },
  esiti = {
    [20] = { it = "Missione conclusa: rientrare alla base per il rapporto.", en = "Mission over: return to base for debriefing." },
    [21] = { it = "Tempo scaduto: la missione si chiude qui.", en = "Time is up: the mission ends here." },
    [40] = { it = "Il rapporto e' al comando e l'americano e' tenuto: la soglia e' pulita per il Delta.", en = "The report is with the command and the American is held: the sill is clear for the Delta." },
  },
  radio = {
    ordini = { da = "Comando della Flotta del Pacifico", a = "K-463 (PROGETTO 705)", oggetto = "LA SOGLIA DI EKATERINA", classifica = "SOV. SEKRETNO", data = { giorno = 20, mese = 3, anno = 1989, ora_utc = 18 } },
    stato_iniziale = { roe = { aerei = "trattenuto", mercantili = "trattenuto", navi = "trattenuto", neutrali = "trattenuto", sottomarini = "trattenuto", } },
    { id = "campana", dopo_s = 7200, precedenza = "flash", da = "Comando della Flotta del Pacifico", oggetto = "RIFERIRE", classifica = "SOV. SEKRETNO",
      testo = { it = "Il Delta entra ora dal Pacifico. Riferire il contatto sull'americano: rapporto in trasmissione da acqua libera.", en = "The Delta is entering from the Pacific now. Report the contact on the American: transmit from open water." } },
  },
  mine = {
    { tipo = "pmr2", x = 1604.7, y = 5559.2, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 1904.7, y = 5559.6, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 2204.7, y = 5560, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 2504.7, y = 5560.4, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 2804.7, y = 5560.7, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 5504.7, y = 5564.2, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 5804.7, y = 5564.6, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 6104.7, y = 5565, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 6404.7, y = 5565.4, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 6704.7, y = 5565.8, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 7004.7, y = 5566.1, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 7304.7, y = 5566.5, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 7604.7, y = 5566.9, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 7904.7, y = 5567.3, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 8204.7, y = 5567.7, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 8504.7, y = 5568.1, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 8804.7, y = 5568.4, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 9104.7, y = 5568.8, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 9404.7, y = 5569.2, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 9704.7, y = 5569.6, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 10004.7, y = 5570, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 10304.7, y = 5570.4, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 10604.7, y = 5570.8, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 10904.7, y = 5571.1, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 11204.7, y = 5571.5, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 11504.7, y = 5571.9, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 11804.7, y = 5572.3, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 12104.7, y = 5572.7, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 12404.7, y = 5573.1, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 12704.7, y = 5573.5, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 13004.7, y = 5573.8, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 13304.7, y = 5574.2, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 13604.7, y = 5574.6, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 13904.7, y = 5575, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 14204.7, y = 5575.4, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 14504.7, y = 5575.8, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 14804.7, y = 5576.2, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 15104.7, y = 5576.5, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 15404.7, y = 5576.9, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 15704.7, y = 5577.3, lato = "urss", sicura = true },
    { tipo = "pmr2", x = 16004.7, y = 5577.7, lato = "urss", sicura = true },
  },
  navigazione = { sigma_iniziale_nm = 0.5, realistica_di_serie = true },
  editor = { formato_editor = 1, scenario = {
    id = "LIB_I17_SOGLIA_DI_EKATERINA", titolo = { it = "La soglia di Ekaterina", en = "The Yekaterina Sill" }, autore = "Libreria di Melchior 688",
    teatro = "kunashir", alfa = true, centro = { lat = 44.450000000000003, lon = 146.65000000000001 },
    data = { giorno = 20, mese = 3, anno = 1989 }, ora_utc = 18, meteo_realistico = true,
    situazione = "pace", paranoia = 2, difficolta = 3, durata_s = 10800, libreria = 2,
    carico = { dotazione = { { "type53", 18 }, { "esca", 4 }, }, deposito = { { "type53", 18 }, { "esca", 4 }, { "esca_mobile", 2 }, }, tubi = { "type53", "type53", "type53", "type53", "type53", "esca", "esca", }, tipo_missione = "antisom", ospiti = 0 },
    unita = {
      { id = 0, classe = "alfa", categoria = "sottomarino", parte = "urss", ruolo = "", flag = 17, giocatore = true, non_combattente = false, nascosta = false,
        pos = { x = -7905.2910286517035, y = 44454.817810293294 }, quota = 100, rotta = 134.61793286281971, velocita = 8, punti = { },
        ciclica = false, esce = false, comportamento = "", profonda = 0, entra_con = "",
        parametri = { } },
      { id = 2, classe = "sturgeon", categoria = "sottomarino", parte = "usa", ruolo = "SSN americano sotto il margine del pack", flag = 9, giocatore = false, non_combattente = false, nascosta = false,
        pos = { x = 11909.032248005647, y = 19679.300799404133 }, quota = 200, rotta = 90, velocita = 5, punti = { { x = 14909.032248005647, y = 16679.300799404133 }, { x = 11909.032248005647, y = 13679.300799404133 }, { x = 8909.0322480056475, y = 16679.300799404133 }, { x = 11909.032248005647, y = 19679.300799404133 }, },
        ciclica = true, esce = false, comportamento = "", profonda = 0, entra_con = "",
        parametri = { paranoia = 2, } },
      { id = 3, classe = "delta3", categoria = "sottomarino", parte = "urss", ruolo = "SSBN che rientra nel bastione", flag = 17, giocatore = false, non_combattente = false, nascosta = false,
        pos = { x = 23960.58776893876, y = -22179.939420602175 }, quota = 120, rotta = 324.55392435175014, velocita = 6, punti = { { x = 3988.0178049971146, y = -13333.165336138578 }, { x = 4215.0670169877912, y = 5557.441584036761 }, { x = 9530.4927906584053, y = 14452.893543516881 }, { x = 13483.017857930048, y = 23349.87214697542 }, { x = 18213.518989709712, y = 33362.834262660363 }, { x = -7905.2910286517035, y = 44454.817810293294 }, },
        ciclica = false, esce = false, comportamento = "", profonda = 0, entra_con = "delta",
        parametri = { } },
      { id = 4, classe = "udaloy", categoria = "nave", parte = "urss", ruolo = "cacciatorpediniere antisom col VDS", flag = 18, giocatore = false, non_combattente = false, nascosta = false,
        pos = { x = 7450.9688257053422, y = -2179.9394206021716 }, quota = 0, rotta = 300, velocita = 14, punti = { { x = 7460.5877689387598, y = -2215.8378054644199 }, },
        ciclica = false, esce = false, comportamento = "R_nave", profonda = 0, entra_con = "rapporto",
        parametri = { } },
      { id = 5, classe = "ka27", categoria = "aereo", parte = "urss", ruolo = "Ka-27 dell'Udaloy", flag = 19, giocatore = false, non_combattente = false, nascosta = false,
        pos = { x = 7450.9688257053422, y = -179.93942060217159 }, quota = 0, rotta = 300, velocita = 100, punti = { },
        ciclica = false, esce = false, comportamento = "R_aereo", profonda = 0, entra_con = "rapporto",
        parametri = { } },
      { id = 6, classe = "il38", categoria = "aereo", parte = "urss", ruolo = "pattugliatore sul margine", flag = 19, giocatore = false, non_combattente = false, nascosta = false,
        pos = { x = 53960.587768938756, y = -22179.939420602172 }, quota = 0, rotta = 270, velocita = 250, punti = { },
        ciclica = false, esce = false, comportamento = "R_aereo", profonda = 0, entra_con = "rapporto",
        parametri = { } },
      { id = 7, classe = "rompighiaccio", categoria = "nave", parte = "urss", ruolo = "rompighiaccio", flag = 82, giocatore = false, non_combattente = true, nascosta = false,
        pos = { x = -39730.553687730586, y = 11233.673272300653 }, quota = 0, rotta = 351.74525955218314, velocita = 8, punti = { { x = -51028.189138918984, y = 89106.737736701223 }, },
        ciclica = false, esce = false, comportamento = "", profonda = 0, entra_con = "",
        parametri = { } },
      { id = 8, classe = "portarinfuse", categoria = "nave", parte = "urss", ruolo = "mercantile nel canale del rompighiaccio", flag = 82, giocatore = false, non_combattente = true, nascosta = false,
        pos = { x = -39558.264285672405, y = 10046.105858661143 }, quota = 0, rotta = 351.74525955218314, velocita = 8, punti = { { x = -51028.189138918984, y = 89106.737736701223 }, },
        ciclica = false, esce = false, comportamento = "", profonda = 0, entra_con = "",
        parametri = { } },
    },
    obiettivi = {
      { id = "trovato", tipo = "scoprire", unita = { 2 }, minimo = -1, entro_s = -1, primario = true, colpire = true, testo = { it = "Trovare e classificare il sottomarino americano", en = "Find and classify the American submarine" } },
      { id = "seguito", tipo = "contatto", unita = { 2 }, minimo = -1, entro_s = -1, primario = true, colpire = true, testo = { it = "Tenerlo: 30 minuti di contatto", en = "Hold him: 30 minutes of contact" }, minuti = 30 },
      { id = "rapporto", tipo = "variabile", unita = {  }, minimo = 1, entro_s = 8100, primario = true, colpire = true, testo = { it = "Riferire da acqua libera prima che il Delta passi il varco", en = "Report from open water before the Delta passes the gap" }, indice = 2 },
      { id = "occulto", tipo = "variabile", unita = {  }, minimo = 1, entro_s = -1, primario = false, colpire = true, testo = { it = "Non farsi classificare dall'americano", en = "Avoid being classified by the American" }, indice = 5 },
      { id = "vivo", tipo = "sopravvivere", unita = {  }, minimo = -1, entro_s = -1, primario = true, colpire = true, testo = { it = "Riportare a casa il battello", en = "Bring the boat home" } },
    },
    aerei_asw = {
      { unita = 5, base_unita = 4, situazione = "pace", contro_giocatore = false, bersagli = {  }, zona = { x = 13483.017857930048, y = 23349.87214697542 }, raggio = 15000 },
      { unita = 6, base_unita = -1, base = { x = 98128.307781927841, y = 89656.260021748385 }, situazione = "pace", contro_giocatore = false, bersagli = {  }, zona = { x = 13483.017857930048, y = 23349.87214697542 }, raggio = 15000 },
    },
    briefing = { it = { "ORDINI DI MISSIONE", "DA: Comando della Flotta del Pacifico", "A: K-463 (PROGETTO 705)", "OGG.: LA SOGLIA DI EKATERINA", "20 marzo 1989, ore 1800Z (le 5 del mattino). Teatro: Stretto di Ekaterina, fra Kunashir e Iturup, lato di Okhotsk. Pace. Pack di primo anno.", "Fra due ore un Delta III rientra nel bastione dal Pacifico, per lo stretto. Il SOSUS e un Il-38 dicono che un sottomarino americano gira da giorni sotto il margine del pack, a nord della soglia.", "Ripulite la soglia: trovatelo, classificatelo, tenetelo, e riferite prima che il Delta passi il varco. Sotto la banchisa arriva solo l'ELF: per trasmettere serve acqua libera, una polynya o il margine.", "Nel canale profondo dello stretto c'e' il nostro sbarramento di mine a razzo, in sicurezza in tempo di pace, con un varco di 2,5 km dal lato di Kunashir: e' sulla carta. L'americano e' uno Sturgeon: il suo sonar da ghiaccio guarda la volta, non le mine. Per uscire seguira' il canale profondo, e il canale passa dal varco. Sapete dove passera'.", "Il battello e' un Alfa al posto di un Victor III della Flotta del Pacifico. Regole d'ingaggio: tempo di pace. Armi trattenute.", "Tempo a disposizione: 3 ore.", "Nota: inedita, sullo sfondo dei bastioni di Okhotsk e dei battelli americani nell'Okhotsk degli anni '70 e '80. Nomi e unita' di fantasia.", }, en = { "MISSION ORDERS", "FM: PACIFIC FLEET HQ", "TO: K-463 (PROJECT 705)", "SUBJ: THE YEKATERINA SILL", "20 March 1989, 1800Z (5 in the morning). Theater: Yekaterina Strait, between Kunashir and Iturup, Okhotsk side. Peace. First-year pack.", "In two hours a Delta III returns to the bastion from the Pacific, through the strait. SOSUS and an Il-38 report an American submarine circling for days under the edge of the pack, north of the sill.", "Clear the sill: find him, classify him, hold him, and report before the Delta passes the gap. Under the ice only ELF gets through: to transmit you need open water, a polynya or the ice edge.", "In the deep channel of the strait lies our rocket-mine barrier, safed in peacetime, with a 2.5 km gap on the Kunashir side: it is on the chart. The American is a Sturgeon: her ice sonar watches the canopy, not mines. To get out she will follow the deep channel, and the channel runs through the gap. You know where she will pass.", "Your boat is an Alfa standing in for a Pacific Fleet Victor III. Rules of engagement: peacetime. Weapons hold.", "Time available: 3 hours.", "Note: original, set against the Okhotsk bastions and the American boats in the Sea of Okhotsk in the 1970s and 1980s. Names and units are fictional.", } },
    esito_fine = { it = "Missione conclusa: rientrare alla base per il rapporto.", en = "Mission over: return to base for debriefing." }, esito_tempo = { it = "Tempo scaduto: la missione si chiude qui.", en = "Time is up: the mission ends here." },
    chiusura = { tipo = "solo_tempo", unita = {  }, zona = { x = 0, y = 0, r = 0 }, fuori = { x = 0, y = 0, r = 0 } },
    zone = {
      { id = "sud", nome = { it = "il canale a sud della soglia", en = "the channel south of the sill" }, cerchio = { x = 3988.0178049971146, y = -13333.165336138578, r = 2000 } },
      { id = "varco", nome = { it = "il varco dello sbarramento", en = "the gap in the barrier" }, cerchio = { x = 4215.0670169877912, y = 5557.441584036761, r = 2000 } },
      { id = "pacifico", nome = { it = "il margine dal lato del Pacifico", en = "the ice edge on the Pacific side" }, cerchio = { x = 23960.58776893876, y = -22179.939420602175, r = 6000 } },
    },
    regole = {
      { id = "delta", una_volta = true,
        quando = {
          { tipo = "tempo", valore = 7200, unita = -1, indice = 0, zona = "", regola = "", confronto = "=" },
        },
        allora = {
          { tipo = "entra", codice = 0, unita = 3, indice = 0, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 0, y = 0 }, raggio = 1852, testo = { it = "", en = "" } },
        } },
      { id = "verso_il_pacifico", una_volta = true,
        quando = {
          { tipo = "tempo", valore = 1800, unita = -1, indice = 0, zona = "", regola = "", confronto = "=" },
        },
        allora = {
          { tipo = "vai_a", codice = 0, unita = 2, indice = 0, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 4215.0670169877912, y = 5557.441584036761 }, raggio = 1852, testo = { it = "", en = "" }, velocita = 10 },
        } },
      { id = "dal_varco", una_volta = true,
        quando = {
          { tipo = "unita_in_zona", valore = 0, unita = 2, indice = 0, zona = "varco", regola = "", confronto = "=" },
        },
        allora = {
          { tipo = "vai_a", codice = 0, unita = 2, indice = 0, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 3988.0178049971146, y = -13333.165336138578 }, raggio = 1852, testo = { it = "", en = "" }, velocita = 8 },
        } },
      { id = "al_margine", una_volta = true,
        quando = {
          { tipo = "unita_in_zona", valore = 0, unita = 2, indice = 0, zona = "sud", regola = "", confronto = "=" },
        },
        allora = {
          { tipo = "vai_a", codice = 0, unita = 2, indice = 0, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 23960.58776893876, y = -22179.939420602175 }, raggio = 1852, testo = { it = "", en = "" }, velocita = 6 },
        } },
      { id = "rapporto", una_volta = true,
        quando = {
          { tipo = "obiettivo_compiuto", valore = 0, unita = -1, indice = 0, zona = "", regola = "", confronto = "=", obiettivo = "trovato" },
          { tipo = "giocatore_ha_trasmesso", valore = 0, unita = -1, indice = 0, zona = "", regola = "", confronto = "=", trasmissione = "contatto" },
        },
        allora = {
          { tipo = "variabile", codice = 0, unita = -1, indice = 2, valore = 1, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 0, y = 0 }, raggio = 1852, testo = { it = "", en = "" } },
          { tipo = "entra", codice = 0, unita = 4, indice = 0, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 0, y = 0 }, raggio = 1852, testo = { it = "", en = "" } },
          { tipo = "entra", codice = 0, unita = 5, indice = 0, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 0, y = 0 }, raggio = 1852, testo = { it = "", en = "" } },
          { tipo = "entra", codice = 0, unita = 6, indice = 0, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 0, y = 0 }, raggio = 1852, testo = { it = "", en = "" } },
        } },
      { id = "copertura", una_volta = true,
        quando = {
          { tipo = "tempo", valore = 0, unita = -1, indice = 0, zona = "", regola = "", confronto = "=" },
        },
        allora = {
          { tipo = "variabile", codice = 0, unita = -1, indice = 5, valore = 1, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 0, y = 0 }, raggio = 1852, testo = { it = "", en = "" } },
        } },
      { id = "classificati", una_volta = true,
        quando = {
          { tipo = "unita_classifica", valore = 1, unita = 2, indice = 0, zona = "", regola = "", confronto = "=" },
          { tipo = "variabile", valore = 1, unita = -1, indice = 5, zona = "", regola = "", confronto = "=" },
        },
        allora = {
          { tipo = "variabile", codice = 0, unita = -1, indice = 5, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 0, y = 0 }, raggio = 1852, testo = { it = "", en = "" } },
        } },
      { id = "pulita", una_volta = true,
        quando = {
          { tipo = "obiettivo_compiuto", valore = 0, unita = -1, indice = 0, zona = "", regola = "", confronto = "=", obiettivo = "seguito" },
          { tipo = "variabile", valore = 1, unita = -1, indice = 2, zona = "", regola = "", confronto = "=" },
        },
        allora = {
          { tipo = "fine", codice = 40, unita = -1, indice = 0, valore = 0, comportamento = "", operazione = "=", categoria = "", zona = "", punto = { x = 0, y = 0 }, raggio = 1852, testo = { it = "Il rapporto e' al comando e l'americano e' tenuto: la soglia e' pulita per il Delta.", en = "The report is with the command and the American is held: the sill is clear for the Delta." } },
        } },
    },
    radio = { ordini = { da = "Comando della Flotta del Pacifico", a = "K-463 (PROGETTO 705)", oggetto = "LA SOGLIA DI EKATERINA", classifica = "SOV. SEKRETNO" }, roe = { aerei = "trattenuto", mercantili = "trattenuto", navi = "trattenuto", neutrali = "trattenuto", sottomarini = "trattenuto", }, messaggi = {
      { id = "campana", dopo_s = 7200, su_richiesta = false, precedenza = "flash", da = "Comando della Flotta del Pacifico", oggetto = "RIFERIRE", classifica = "SOV. SEKRETNO", testo = { it = "Il Delta entra ora dal Pacifico. Riferire il contatto sull'americano: rapporto in trasmissione da acqua libera.", en = "The Delta is entering from the Pacific now. Report the contact on the American: transmit from open water." }, autentico = true, roe = { }, se_evento = "", se_ricevuto = "", se_unita_colpita = {  }, annulla = "" },
    } },
    mine = {
      { tipo = "pmr2", pos = { x = 1604.7023051899896, y = 5559.2055080977116 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 1904.7020579981127, y = 5559.5906250478101 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 2204.7018108062352, y = 5559.9757419979087 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 2504.7015636143578, y = 5560.3608589480073 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 2804.7013164224809, y = 5560.7459758981058 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 5504.6990916955856, y = 5564.212028448992 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 5804.6988445037077, y = 5564.5971453990896 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 6104.6985973118308, y = 5564.9822623491882 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 6404.6983501199538, y = 5565.3673792992868 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 6704.698102928076, y = 5565.7524962493853 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 7004.697855736199, y = 5566.1376131994839 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 7304.6976085443221, y = 5566.5227301495825 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 7604.6973613524442, y = 5566.907847099681 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 7904.6971141605663, y = 5567.2929640497796 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 8204.6968669686903, y = 5567.6780809998772 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 8504.6966197768124, y = 5568.0631979499758 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 8804.6963725849346, y = 5568.4483149000744 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 9104.6961253930585, y = 5568.8334318501729 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 9404.6958782011807, y = 5569.2185488002715 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 9704.6956310093028, y = 5569.6036657503701 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 10004.695383817427, y = 5569.9887827004686 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 10304.695136625549, y = 5570.3738996505672 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 10604.694889433671, y = 5570.7590166006648 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 10904.694642241795, y = 5571.1441335507634 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 11204.694395049917, y = 5571.529250500862 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 11504.694147858039, y = 5571.9143674509605 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 11804.693900666163, y = 5572.2994844010591 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 12104.693653474285, y = 5572.6846013511577 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 12404.693406282408, y = 5573.0697183012562 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 12704.693159090531, y = 5573.4548352513548 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 13004.692911898654, y = 5573.8399522014533 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 13304.692664706776, y = 5574.225069151551 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 13604.6924175149, y = 5574.6101861016496 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 13904.692170323022, y = 5574.9953030517481 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 14204.691923131144, y = 5575.3804200018467 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 14504.691675939268, y = 5575.7655369519453 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 14804.69142874739, y = 5576.1506539020438 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 15104.691181555512, y = 5576.5357708521424 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 15404.690934363636, y = 5576.9208878022409 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 15704.690687171758, y = 5577.3060047523386 }, lato = "urss", armata = true, sicura = true },
      { tipo = "pmr2", pos = { x = 16004.69043997988, y = 5577.6911217024372 }, lato = "urss", armata = true, sicura = true },
    },
    navigazione = { sigma_iniziale_nm = 0.5, realistica_di_serie = true },
  } },
  script = script,
  varianti = {
    { probabilita = 1, unita = {
      { id = 0, classe = "alfa", categoria = "sottomarino", schieramento = "urss", flag = 17, giocatore = true,
        posizione = { x = -7905.3, y = 44454.8 }, quota_m = 100, rotta = 134.6, velocita_kn = 8,
        modello = { massima_kn = 42, virata_gradi_s = 3.6, accel_kn_s = 0.257, quota_m_s = 6.858, quota_max_m = 548.64, integrita = 175, rumore = 10, sonar = 18, schiera_trainata = false, controllo_fondale = true, periodo_controlli = 1 },
        gestori = { bersaglio = nil, reazione = nil, arrivo = nil } },
      { id = 2, classe = "sturgeon", categoria = "sottomarino", schieramento = "usa", flag = 9,
        posizione = { x = 11909, y = 19679.3 }, quota_m = 200, rotta = 90, velocita_kn = 5,
        modello = { massima_kn = 26, virata_gradi_s = 3.6, accel_kn_s = 0.2, quota_m_s = 5.4864, quota_max_m = 400, integrita = 180, rumore = 8, sonar = 21, difesa = 128, schiera_trainata = true, controllo_fondale = true, periodo_controlli = 1 },
        rotta_punti = { { x = 14909, y = 16679.3 } }, rotta_ciclica = true,
        gestori = { bersaglio = nil, reazione = nil, arrivo = "R_2_p2" } },   -- SSN americano sotto il margine del pack
      { id = 3, classe = "delta3", categoria = "sottomarino", schieramento = "urss", flag = 17,
        posizione = { x = 23960.6, y = 2037820.1 }, quota_m = 120, rotta = 324.6, velocita_kn = 0,
        modello = { massima_kn = 42, virata_gradi_s = 3.6, accel_kn_s = 0.257, quota_m_s = 6.858, quota_max_m = 548.64, integrita = 175, rumore = 13, sonar = 18, schiera_trainata = true, controllo_fondale = true, periodo_controlli = 1 },
        gestori = { bersaglio = nil, reazione = nil, arrivo = nil } },   -- SSBN che rientra nel bastione, di riserva: entra con la regola delta
      { id = 4, classe = "udaloy", categoria = "nave", schieramento = "urss", flag = 18,
        posizione = { x = 7451, y = 2077820.1 }, quota_m = 0, rotta = 300, velocita_kn = 0,
        modello = { massima_kn = 25, virata_gradi_s = 1.44, accel_kn_s = 0.051, quota_m_s = 0.6706, quota_max_m = 457.2, integrita = 100, rumore = 13, sonar = 12, difesa = 0, schiera_trainata = false, controllo_fondale = false, periodo_controlli = 3 },
        gestori = { bersaglio = "R_nave", reazione = nil, arrivo = nil } },   -- cacciatorpediniere antisom col VDS, di riserva: entra con la regola rapporto
      { id = 5, classe = "ka27", categoria = "aereo", schieramento = "urss", flag = 19,
        posizione = { x = 7451, y = 2099820.1 }, quota_m = 0, rotta = 300, velocita_kn = 0,
        modello = { massima_kn = 90, virata_gradi_s = 9, accel_kn_s = 0.771, quota_m_s = 0.3353, quota_max_m = 457.2, integrita = 10, rumore = 0, sonar = 25, difesa = 0, schiera_trainata = false, controllo_fondale = false, periodo_controlli = 2 },
        gestori = { bersaglio = "R_aereo", reazione = nil, arrivo = nil } },   -- Ka-27 dell'Udaloy, di riserva: entra con la regola rapporto
      { id = 6, classe = "il38", categoria = "aereo", schieramento = "urss", flag = 19,
        posizione = { x = 53960.6, y = 2097820.1 }, quota_m = 0, rotta = 270, velocita_kn = 0,
        modello = { massima_kn = 330, virata_gradi_s = 3, accel_kn_s = 2, quota_m_s = 1, quota_max_m = 500, integrita = 10, rumore = 0, sonar = 20, difesa = 0, schiera_trainata = false, controllo_fondale = false, periodo_controlli = 2 },
        gestori = { bersaglio = "R_aereo", reazione = nil, arrivo = nil } },   -- pattugliatore sul margine, di riserva: entra con la regola rapporto
      { id = 7, classe = "rompighiaccio", categoria = "nave", schieramento = "urss", flag = 82,
        posizione = { x = -39730.6, y = 11233.7 }, quota_m = 0, rotta = 351.7, velocita_kn = 8,
        modello = { massima_kn = 17, virata_gradi_s = 1.44, accel_kn_s = 0.051, quota_m_s = 0.6706, quota_max_m = 548.64, integrita = 100, rumore = 20, sonar = 0, schiera_trainata = false, controllo_fondale = false, periodo_controlli = 20 },
        rotta_punti = { { x = -51028.2, y = 89106.7 } }, rotta_ciclica = false,
        gestori = { bersaglio = nil, reazione = nil, arrivo = nil } },   -- rompighiaccio
      { id = 8, classe = "portarinfuse", categoria = "nave", schieramento = "urss", flag = 82,
        posizione = { x = -39558.3, y = 10046.1 }, quota_m = 0, rotta = 351.7, velocita_kn = 8,
        modello = { massima_kn = 15, virata_gradi_s = 1.44, accel_kn_s = 0.051, quota_m_s = 0.6706, quota_max_m = 548.64, integrita = 75, rumore = 15, sonar = 0, schiera_trainata = false, controllo_fondale = false, periodo_controlli = 1 },
        rotta_punti = { { x = -51028.2, y = 89106.7 } }, rotta_ciclica = false,
        gestori = { bersaglio = nil, reazione = nil, arrivo = nil } },   -- mercantile nel canale del rompighiaccio
    },
    timer = {
      { dopo_s = 20, unita = 0, gestore = "R_chiusura" },
      { dopo_s = 10800, unita = 0, gestore = "R_tempo" },
      { dopo_s = 58, unita = 4, gestore = "R_vigila" },
      { dopo_s = 7200, unita = 0, gestore = "R_regola_0" },
      { dopo_s = 1800, unita = 0, gestore = "R_regola_1" },
      { dopo_s = 10, unita = 2, gestore = "R_regola_2" },
      { dopo_s = 10, unita = 2, gestore = "R_regola_3" },
      { dopo_s = 10, unita = 0, gestore = "R_regola_4" },
      { dopo_s = 10, unita = 0, gestore = "R_regola_5" },
      { dopo_s = 10, unita = 0, gestore = "R_regola_6" },
      { dopo_s = 10, unita = 0, gestore = "R_regola_7" },
    },
    variabili = { [10] = 0, [11] = 0 },
    },
  },
}

-- kit dell'Alfa (data/motore/missioni_rapide/, dalle missioni originali)
script.KR3B_0631 = function(u)
  ::KR3B_0631::
  m688.rumore_transitorio(u)
  m688.variabile_piu(u, 1)
  m688.memorizza_bersaglio(u)
  m688.modello_azzera(u)
  m688.modello_classe(u, "type53")
  m688.modello_flag(u, 49)
  m688.lancia(u, "KR3B_06fc", "KR3B_06d9")
  m688.modello_tipo(u, 1)
  m688.modello_rateo_quota(u, 10.287)
  m688.modello_virata(u, 9)
  m688.modello_accelerazione(u, 1.0286)
  m688.modello_avanti_tutta(u, 45.7143)
  m688.modello_rumore(u, 18)
  m688.modello_sonar(u, 15)
  m688.modello_integrita(u, 20)
  m688.modello_difesa(u, 100)
  m688.modello_quota_max(u, 548.64)
  m688.modello_4c(u, 1)
  m688.telegrafo(u, 1)
  m688.navigazione(u, 1)
  m688.collega(u, 1)
  m688.flag_scena(u, 0)
  m688.nuova_unita(u)
  m688.dopo(u, 150, "KR3B_0693")
  m688.dopo(u, 170, "KR3B_06bc")
  m688.dopo(u, 240, "KR3B_06fc")
  m688.messaggio_al_giocatore(u, 2)
  do return end
end
script.KR3B_0693 = function(u)
  ::KR3B_0693::
  m688.messaggio_al_giocatore(u, 39)
  do return end
end
script.KR3B_06bc = function(u)
  ::KR3B_06bc::
  m688.annulla_timer(u, "KR3B_06bc")
  m688.collega(u, 0)
  m688.modello_sonar(u, 13)
  m688.messaggio_al_giocatore(u, 23)
  m688.salva_modello(u)
  do return end
end
script.KR3B_06c7 = function(u)
  ::KR3B_06c7::
  m688.telegrafo(u, 1)
  m688.annulla_timer(u, "KR3B_06ed")
  m688.annulla_timer(u, "KR3B_06d9")
  m688.insegui(u, 0, "KR3B_06fc", "KR3B_06d9")
  m688.salva_modello(u)
  do return end
end
script.KR3B_06d9 = function(u)
  ::KR3B_06d9::
  m688.telegrafo(u, 0.7812)
  m688.comportamento(u, "KR3B_06c7")
  m688.salva_modello(u)
  m688.impulso_sonar(u)
  m688.impulso_sonar(u)
  m688.dopo(u, 10, "KR3B_06f5")
  m688.dopo(u, 10, "KR3B_06ed")
  do return end
end
script.KR3B_06ed = function(u)
  ::KR3B_06ed::
  m688.rateo_virata(u, -3.6)
  m688.rotta(u, nil)
  m688.salva_modello(u)
  do return end
end
script.KR3B_06f5 = function(u)
  ::KR3B_06f5::
  m688.impulso_sonar(u)
  m688.dopo(u, 10, "KR3B_06f5")
  do return end
end
script.KR3B_06fc = function(u)
  ::KR3B_06fc::
  m688.messaggio_al_giocatore(u, 24)
  m688.togli_unita(u)
  do return end
end
script.KR3B_0700 = function(u)
  ::KR3B_0700::
  m688.messaggio_al_giocatore(u, 43)
  m688.memorizza_bersaglio(u)
  m688.modello_azzera(u)
  m688.modello_flag(u, 193)
  m688.lancia(u, "KR3B_06fc", "KR3B_06d9")
  m688.modello_tipo(u, 1)
  m688.modello_rumore(u, 0)
  m688.velocita_ora(u, 0.9143)
  m688.modello_avanti_tutta(u, 0.9143)
  m688.modello_integrita(u, 2)
  m688.modello_4c(u, 1)
  m688.navigazione(u, 0)
  m688.collega(u, 1)
  m688.collega(u, 0)
  m688.flag_scena(u, 0)
  m688.nuova_unita(u)
  m688.dopo(u, 2, "KR3B_072d")
  m688.dopo(u, 160, "KR3B_0732")
  do return end
end
script.KR3B_072d = function(u)
  ::KR3B_072d::
  m688.modello_rumore(u, 40)
  m688.salva_modello(u)
  m688.devia_riferimenti(u)
  do return end
end
script.KR3B_0732 = function(u)
  ::KR3B_0732::
  m688.messaggio_al_giocatore(u, 44)
  m688.togli_unita(u)
  do return end
end
script.KR3B_0736 = function(u)
  ::KR3B_0736::
  m688.seleziona_bersaglio(u)
  m688.messaggio(u, 19)
  m688.togli_unita(u)
  do return end
end
script.KR3B_073b = function(u)
  ::KR3B_073b::
  m688.messaggio_al_giocatore(u, 41)
  m688.seleziona_bersaglio(u)
  m688.marca_contatti(u)
  m688.dopo(u, 2, "KR3B_06d9")
  do return end
end
script.KR3B_0745 = function(u, p)
  ::KR3B_0745::
  m688.seleziona_bersaglio(u)
  m688.vai_a(u, par(p, 1, -189644.8), par(p, 2, 117342.72), 20, "KR3B_0754")
  m688.telegrafo(u, 1)
  m688.salva_modello(u)
  do return end
end
script.KR3B_0754 = function(u)
  ::KR3B_0754::
  m688.telegrafo(u, 0)
  m688.comportamento(u, "KR3B_06c7")
  m688.salva_modello(u)
  m688.marca_contatti(u)
  if m688.flag_scena_uguale(u, 1) then goto KR3B_0762 end
  m688.messaggio_al_giocatore(u, 42)
  ::KR3B_0762::
  do return end
end
script.KR3B_0763 = function(u, p)
  ::KR3B_0763::
  m688.vai_a(u, par(p, 1, -189644.8), par(p, 2, 117342.72), 30, "KR3B_076e")
  m688.salva_modello(u)
  do return end
end
script.KR3B_076e = function(u)
  ::KR3B_076e::
  m688.rateo_virata(u, 0)
  m688.salva_modello(u)
  m688.messaggio_al_giocatore(u, 4)
  do return end
end
script.KR3B_0775 = function(u, p)
  ::KR3B_0775::
  m688.telegrafo(u, par(p, 1, 0))
  m688.salva_modello(u)
  do return end
end
script.KR3B_077a = function(u, p)
  ::KR3B_077a::
  m688.quota(u, par(p, 1, 0), par(p, 2, 0))
  m688.salva_modello(u)
  do return end
end
script.KR3B_0781 = function(u, p)
  ::KR3B_0781::
  m688.rateo_virata(u, par(p, 1, 0))
  m688.rotta(u, nil)
  m688.salva_modello(u)
  do return end
end
script.KR3B_0789 = function(u)
  ::KR3B_0789::
  m688.annulla_timer(u, "KR3B_07c8")
  m688.dopo(u, 20, "KR3B_07c8")
  do return end
end
script.KR3B_0792 = function(u)
  ::KR3B_0792::
  m688.annulla_timer(u, "KR3B_07cb")
  m688.dopo(u, 20, "KR3B_07cb")
  do return end
end
script.KR3B_079b = function(u)
  ::KR3B_079b::
  m688.annulla_timer(u, "KR3B_07ce")
  m688.dopo(u, 20, "KR3B_07ce")
  do return end
end
script.KR3B_07a4 = function(u)
  ::KR3B_07a4::
  m688.annulla_timer(u, "KR3B_07d1")
  m688.dopo(u, 20, "KR3B_07d1")
  do return end
end
script.KR3B_07ad = function(u)
  ::KR3B_07ad::
  m688.annulla_timer(u, "KR3B_07d4")
  m688.dopo(u, 20, "KR3B_07d4")
  do return end
end
script.KR3B_07b6 = function(u)
  ::KR3B_07b6::
  m688.annulla_timer(u, "KR3B_07d7")
  m688.dopo(u, 20, "KR3B_07d7")
  do return end
end
script.KR3B_07bf = function(u)
  ::KR3B_07bf::
  m688.annulla_timer(u, "KR3B_07da")
  m688.dopo(u, 20, "KR3B_07da")
  do return end
end
script.KR3B_07c8 = function(u)
  ::KR3B_07c8::
  m688.messaggio_al_giocatore(u, 10)
  do return end
end
script.KR3B_07cb = function(u)
  ::KR3B_07cb::
  m688.messaggio_al_giocatore(u, 11)
  do return end
end
script.KR3B_07ce = function(u)
  ::KR3B_07ce::
  m688.messaggio_al_giocatore(u, 12)
  do return end
end
script.KR3B_07d1 = function(u)
  ::KR3B_07d1::
  m688.messaggio_al_giocatore(u, 13)
  do return end
end
script.KR3B_07d4 = function(u)
  ::KR3B_07d4::
  m688.messaggio_al_giocatore(u, 14)
  do return end
end
script.KR3B_07d7 = function(u)
  ::KR3B_07d7::
  m688.messaggio_al_giocatore(u, 15)
  do return end
end
script.KR3B_07da = function(u)
  ::KR3B_07da::
  m688.messaggio_al_giocatore(u, 16)
  do return end
end
script.KR3B_07dd = function(u)
  ::KR3B_07dd::
  m688.ferma_navigazione(u)
  m688.rateo_virata(u, 0)
  m688.salva_modello(u)
  m688.messaggio_al_giocatore(u, 6)
  do return end
end
script.KR3B_07e5 = function(u, p)
  ::KR3B_07e5::
  m688.periscopio(u, par(p, 1, 0))
  m688.salva_modello(u)
  do return end
end
script.KR3B_07e9 = function(u)
  ::KR3B_07e9::
  m688.dopo(u, 60, "KR3B_07f3")
  do return end
end
script.KR3B_07ef = function(u, p)
  ::KR3B_07ef::
  m688.antenna(u, par(p, 1, 0))
  m688.salva_modello(u)
  do return end
end
script.KR3B_07f3 = function(u)
  ::KR3B_07f3::
  m688.schiera_trainata(u, 1)
  m688.salva_modello(u)
  m688.messaggio_al_giocatore(u, 17)
  do return end
end
script.KR3B_07f9 = function(u)
  ::KR3B_07f9::
  m688.dopo(u, 40, "KR3B_07ff")
  do return end
end
script.KR3B_07ff = function(u)
  ::KR3B_07ff::
  m688.schiera_trainata(u, 0)
  m688.salva_modello(u)
  m688.messaggio_al_giocatore(u, 18)
  do return end
end
script.KR3B_0805 = function(u)
  ::KR3B_0805::
  m688.annulla_timer(u, "KR3B_07f3")
  m688.annulla_timer(u, "KR3B_07ff")
  m688.schiera_trainata(u, 0)
  m688.salva_modello(u)
  do return end
end
script.KR3B_080f = function(u, p)
  ::KR3B_080f::
  m688.bersaglio(u, par(p, 1, 0))
  m688.salva_modello(u)
  do return end
end
script.KR3B_0814 = function(u, p)
  ::KR3B_0814::
  m688.posizione(u, par(p, 1, -189644.8), par(p, 2, 117342.72))
  m688.salva_modello(u)
  do return end
end

-- kit del 688: i gestori di lancio usati dall'IA
script.KU1A_03cc = function(u)
  ::KU1A_03cc::
  m688.lancio_missile(u)
  m688.messaggio_al_giocatore(u, 49)
  m688.seleziona_collegata(u)
  m688.dopo(u, 20, "KU1A_03d6")
  do return end
end
script.KU1A_03d6 = function(u)
  ::KU1A_03d6::
  m688.attacco_casuale(u, 75)
  do return end
end
script.KU1A_041a = function(u)
  ::KU1A_041a::
  m688.rumore_transitorio(u)
  m688.variabile_piu(u, 1)
  m688.memorizza_bersaglio(u)
  m688.modello_azzera(u)
  m688.modello_classe(u, "mk48")
  m688.modello_flag(u, 41)
  m688.lancia(u, "KU1A_04a7", "KU1A_0484")
  script.KU1A_0441(u)
  m688.dopo(u, 170, "KU1A_043e")
  m688.dopo(u, 190, "KU1A_0467")
  m688.dopo(u, 280, "KU1A_04a7")
  m688.messaggio_al_giocatore(u, 2)
  do return end
end
script.KU1A_043e = function(u)
  ::KU1A_043e::
  m688.messaggio_al_giocatore(u, 39)
  do return end
end
script.KU1A_0441 = function(u)
  ::KU1A_0441::
  m688.modello_tipo(u, 1)
  m688.modello_rateo_quota(u, 10.287)
  m688.modello_virata(u, 9)
  m688.modello_accelerazione(u, 0.7714)
  m688.modello_avanti_tutta(u, 50.2857)
  m688.modello_rumore(u, 18)
  m688.modello_sonar(u, 17)
  m688.modello_integrita(u, 20)
  m688.modello_difesa(u, 75)
  m688.modello_quota_max(u, 548.64)
  m688.modello_4c(u, 1)
  m688.telegrafo(u, 1)
  m688.navigazione(u, 1)
  m688.collega(u, 1)
  m688.flag_scena(u, 0)
  m688.nuova_unita(u)
  do return end
end
script.KU1A_0467 = function(u)
  ::KU1A_0467::
  m688.annulla_timer(u, "KU1A_0467")
  m688.collega(u, 0)
  m688.modello_sonar(u, 16)
  m688.messaggio_al_giocatore(u, 23)
  m688.salva_modello(u)
  do return end
end
script.KU1A_0472 = function(u)
  ::KU1A_0472::
  m688.telegrafo(u, 1)
  m688.annulla_timer(u, "KU1A_0498")
  m688.annulla_timer(u, "KU1A_0484")
  m688.insegui(u, 0, "KU1A_04a7", "KU1A_0484")
  m688.salva_modello(u)
  do return end
end
script.KU1A_0484 = function(u)
  ::KU1A_0484::
  m688.telegrafo(u, 0.7812)
  m688.comportamento(u, "KU1A_0472")
  m688.salva_modello(u)
  m688.impulso_sonar(u)
  m688.impulso_sonar(u)
  m688.dopo(u, 10, "KU1A_04a0")
  m688.dopo(u, 10, "KU1A_0498")
  do return end
end
script.KU1A_0498 = function(u)
  ::KU1A_0498::
  m688.rateo_virata(u, -3.6)
  m688.rotta(u, nil)
  m688.salva_modello(u)
  do return end
end
script.KU1A_04a0 = function(u)
  ::KU1A_04a0::
  m688.impulso_sonar(u)
  m688.dopo(u, 10, "KU1A_04a0")
  do return end
end
script.KU1A_04a7 = function(u)
  ::KU1A_04a7::
  m688.messaggio_al_giocatore(u, 24)
  m688.togli_unita(u)
  do return end
end
script.KU1A_04ab = function(u)
  ::KU1A_04ab::
  m688.messaggio_al_giocatore(u, 43)
  m688.memorizza_bersaglio(u)
  m688.modello_azzera(u)
  m688.modello_flag(u, 193)
  m688.lancia(u, "KU1A_04a7", "KU1A_0484")
  m688.modello_tipo(u, 1)
  m688.modello_rumore(u, 0)
  m688.velocita_ora(u, 0.9143)
  m688.modello_avanti_tutta(u, 0.9143)
  m688.modello_integrita(u, 2)
  m688.modello_4c(u, 1)
  m688.navigazione(u, 0)
  m688.collega(u, 1)
  m688.collega(u, 0)
  m688.flag_scena(u, 0)
  m688.nuova_unita(u)
  m688.dopo(u, 2, "KU1A_04d8")
  m688.dopo(u, 160, "KU1A_04dd")
  do return end
end
script.KU1A_04d8 = function(u)
  ::KU1A_04d8::
  m688.modello_rumore(u, 40)
  m688.salva_modello(u)
  m688.devia_riferimenti(u)
  do return end
end
script.KU1A_04dd = function(u)
  ::KU1A_04dd::
  m688.messaggio_al_giocatore(u, 44)
  m688.togli_unita(u)
  do return end
end
script.KU1A_04e1 = function(u)
  ::KU1A_04e1::
  m688.seleziona_bersaglio(u)
  m688.messaggio(u, 19)
  m688.togli_unita(u)
  do return end
end
script.KU1A_04e6 = function(u)
  ::KU1A_04e6::
  m688.messaggio_al_giocatore(u, 41)
  m688.seleziona_bersaglio(u)
  m688.marca_contatti(u)
  m688.dopo(u, 2, "KU1A_0484")
  do return end
end
script.KU1A_04f0 = function(u, p)
  ::KU1A_04f0::
  m688.seleziona_bersaglio(u)
  m688.vai_a(u, par(p, 1, -114475.2), par(p, 2, 64925.28), 20, "KU1A_04ff")
  m688.telegrafo(u, 1)
  m688.salva_modello(u)
  do return end
end
script.KU1A_04ff = function(u)
  ::KU1A_04ff::
  m688.telegrafo(u, 0)
  m688.comportamento(u, "KU1A_0472")
  m688.salva_modello(u)
  m688.marca_contatti(u)
  if m688.flag_scena_uguale(u, 1) then goto KU1A_050d end
  m688.messaggio_al_giocatore(u, 42)
  ::KU1A_050d::
  do return end
end
script.KU1A_050e = function(u, p)
  ::KU1A_050e::
  m688.vai_a(u, par(p, 1, -114475.2), par(p, 2, 64925.28), 30, "KU1A_0519")
  m688.salva_modello(u)
  do return end
end
script.KU1A_0519 = function(u)
  ::KU1A_0519::
  m688.rateo_virata(u, 0)
  m688.salva_modello(u)
  m688.messaggio_al_giocatore(u, 4)
  do return end
end
script.KU1A_0520 = function(u, p)
  ::KU1A_0520::
  m688.telegrafo(u, par(p, 1, 0))
  m688.salva_modello(u)
  do return end
end
script.KU1A_0525 = function(u, p)
  ::KU1A_0525::
  m688.quota(u, par(p, 1, 0), par(p, 2, 0))
  m688.salva_modello(u)
  do return end
end
script.KU1A_052c = function(u, p)
  ::KU1A_052c::
  m688.rateo_virata(u, par(p, 1, 0))
  m688.rotta(u, nil)
  m688.salva_modello(u)
  do return end
end
script.KU1A_0534 = function(u)
  ::KU1A_0534::
  m688.annulla_timer(u, "KU1A_0573")
  m688.dopo(u, 20, "KU1A_0573")
  do return end
end
script.KU1A_053d = function(u)
  ::KU1A_053d::
  m688.annulla_timer(u, "KU1A_0576")
  m688.dopo(u, 20, "KU1A_0576")
  do return end
end
script.KU1A_0546 = function(u)
  ::KU1A_0546::
  m688.annulla_timer(u, "KU1A_0579")
  m688.dopo(u, 20, "KU1A_0579")
  do return end
end
script.KU1A_054f = function(u)
  ::KU1A_054f::
  m688.annulla_timer(u, "KU1A_057c")
  m688.dopo(u, 20, "KU1A_057c")
  do return end
end
script.KU1A_0558 = function(u)
  ::KU1A_0558::
  m688.annulla_timer(u, "KU1A_057f")
  m688.dopo(u, 20, "KU1A_057f")
  do return end
end
script.KU1A_0561 = function(u)
  ::KU1A_0561::
  m688.annulla_timer(u, "KU1A_0582")
  m688.dopo(u, 20, "KU1A_0582")
  do return end
end
script.KU1A_056a = function(u)
  ::KU1A_056a::
  m688.annulla_timer(u, "KU1A_0585")
  m688.dopo(u, 20, "KU1A_0585")
  do return end
end
script.KU1A_0573 = function(u)
  ::KU1A_0573::
  m688.messaggio_al_giocatore(u, 10)
  do return end
end
script.KU1A_0576 = function(u)
  ::KU1A_0576::
  m688.messaggio_al_giocatore(u, 11)
  do return end
end
script.KU1A_0579 = function(u)
  ::KU1A_0579::
  m688.messaggio_al_giocatore(u, 12)
  do return end
end
script.KU1A_057c = function(u)
  ::KU1A_057c::
  m688.messaggio_al_giocatore(u, 13)
  do return end
end
script.KU1A_057f = function(u)
  ::KU1A_057f::
  m688.messaggio_al_giocatore(u, 14)
  do return end
end
script.KU1A_0582 = function(u)
  ::KU1A_0582::
  m688.messaggio_al_giocatore(u, 15)
  do return end
end
script.KU1A_0585 = function(u)
  ::KU1A_0585::
  m688.messaggio_al_giocatore(u, 16)
  do return end
end
script.KU1A_0588 = function(u)
  ::KU1A_0588::
  m688.ferma_navigazione(u)
  m688.rateo_virata(u, 0)
  m688.salva_modello(u)
  m688.messaggio_al_giocatore(u, 6)
  do return end
end
script.KU1A_0590 = function(u, p)
  ::KU1A_0590::
  m688.periscopio(u, par(p, 1, 0))
  m688.salva_modello(u)
  do return end
end
script.KU1A_0594 = function(u)
  ::KU1A_0594::
  m688.dopo(u, 60, "KU1A_059e")
  do return end
end
script.KU1A_059a = function(u, p)
  ::KU1A_059a::
  m688.antenna(u, par(p, 1, 0))
  m688.salva_modello(u)
  do return end
end
script.KU1A_059e = function(u)
  ::KU1A_059e::
  m688.schiera_trainata(u, 1)
  m688.salva_modello(u)
  m688.messaggio_al_giocatore(u, 17)
  do return end
end
script.KU1A_05a4 = function(u)
  ::KU1A_05a4::
  m688.dopo(u, 40, "KU1A_05aa")
  do return end
end
script.KU1A_05aa = function(u)
  ::KU1A_05aa::
  m688.schiera_trainata(u, 0)
  m688.salva_modello(u)
  m688.messaggio_al_giocatore(u, 18)
  do return end
end
script.KU1A_05b0 = function(u)
  ::KU1A_05b0::
  m688.annulla_timer(u, "KU1A_059e")
  m688.annulla_timer(u, "KU1A_05aa")
  m688.schiera_trainata(u, 0)
  m688.salva_modello(u)
  do return end
end
script.KU1A_05ba = function(u, p)
  ::KU1A_05ba::
  m688.bersaglio(u, par(p, 1, 0))
  m688.salva_modello(u)
  do return end
end
script.KU1A_05bf = function(u, p)
  ::KU1A_05bf::
  m688.posizione(u, par(p, 1, -114475.2), par(p, 2, 64925.28))
  m688.salva_modello(u)
  do return end
end


-- Costanti della missione: regole d'ingaggio, paranoia (2) e difficolta' (3)
local ARMI = 0            -- 0 pace (armi trattenute), 1 crisi (solo dopo un lancio del giocatore), 2 guerra
local COLPO = 12          -- soglia di ATTACK: riesce con probabilita' (18 - COLPO) / 18
local CACCIA = 0.8          -- telegrafo delle navi in caccia
local AVVICINAMENTO = 0.25  -- telegrafo dei sottomarini in avvicinamento
-- per unita': parte, telegrafo di crociera, comportamento, rotta, quota d'evasione e i parametri del
-- comportamento (paranoia 0-3, il minimo dell'allerta; salve, portata e distanza del pedinamento in nm)
local UNITA = {
  [2] = { parte = "usa", crociera = 0.21, comportamento = "", rotta = true, profonda = 0,
      paranoia = 2, salve = 2, portata = 4, distanza = 2 },
  [3] = { parte = "urss", crociera = 0.156, comportamento = "", rotta = true, profonda = 0,
      paranoia = 2, salve = 2, portata = 4, distanza = 2 },
  [4] = { parte = "urss", crociera = 0.613, comportamento = "R_nave", rotta = true, profonda = 0,
      paranoia = 2, salve = 2, portata = 3, distanza = 2 },
  [5] = { parte = "urss", crociera = 1, comportamento = "R_aereo", rotta = false, profonda = 0,
      paranoia = 2, salve = 2, portata = 3, distanza = 2 },
  [6] = { parte = "urss", crociera = 0.829, comportamento = "R_aereo", rotta = false, profonda = 0,
      paranoia = 2, salve = 2, portata = 3, distanza = 2 },
  [7] = { parte = "urss", crociera = 0.515, comportamento = "", rotta = true, profonda = 0,
      paranoia = 2, salve = 2, portata = 3, distanza = 2 },
  [8] = { parte = "urss", crociera = 0.583, comportamento = "", rotta = true, profonda = 0,
      paranoia = 2, salve = 2, portata = 3, distanza = 2 },
}

-- Comportamenti dell'IA (API classica, docs/09 §6), con i parametri per unita' della tabella UNITA. Variabili di scena:
-- 1 siluri lanciati dal giocatore (kit), 10 fase della missione, 11 allarme, 100 + id salve lanciate da un'unita',
-- 200 + n regole scattate, 300 + i variabili dell'autore, 400 + id passaggi d'attesa di una nave dopo una salva,
-- 450 + id passaggi di caccia di una nave (nel classico la prima salva dopo PRIMO_ATTACCO), 460 + id le sue salve
-- dall'ultima ripresa, 470 + id i passaggi d'ascolto dopo il tetto delle salve, 480 + id lo stato del pedinamento
-- ravvicinato (1 in corso, 2 scoperto col ping: non torna).
-- Nell'Enhanced (docs/18 fase 3) le regole d'ingaggio sono quelle dell'IA (m688.armi_libere: crisi solo dopo un atto
-- ostile fra le parti, zone amiche) e l'allerta sale con gli eventi, mai sotto la paranoia dell'editor; nel classico
-- quelle funzioni danno nil e valgono le costanti della missione.
local PING, AGGANCIO, VIGILA = { 0.05, 0.2, 0.4, 0.7 }, { 8, 5, 3, 2 }, { 60, 180, 90, 60 }
local ATTESA_SALVA = 20   -- passaggi sul contatto fra due salve antisom di una nave (riposizionarsi, ricaricare)
-- la caccia fino al PROBSUB: la prima salva di una nave dopo PRIMO_ATTACCO_S secondi sul contatto attuale (Enhanced,
-- m688.tempo_contatto), nel classico dopo PRIMO_ATTACCO passaggi; dopo SALVE_MASSIME salve si torna ad ascoltare e si
-- riattacca dopo RIPRESA passaggi sul contatto (STIME)
local PRIMO_ATTACCO_S, PRIMO_ATTACCO = 780, 330
local SALVE_MASSIME, RIPRESA = 6, 120
local function armi_libere(u)
  local a = m688.armi_libere(u)
  if a ~= nil then return a end
  return ARMI == 2 or (ARMI == 1 and m688.variabile_maggiore(u, 1, 0))
end
local function allerta(u)
  local a = m688.allerta(u)
  if a == nil then return UNITA[u].paranoia end
  return math.max(a, UNITA[u].paranoia)
end
local function contatto_buono(u)
  return m688.traccia_solida(u) or (allerta(u) >= 3 and m688.traccia_media(u))
end
-- nell'Enhanced si lancia su una posizione stimata (eco, vista, radar, TMA), non sul solo rilevamento: finche' non
-- c'e', il motore fa da se' le gambe di TMA (fase 4) e lo script non le disturba con rotta e velocita'
local function soluzione(u)
  return m688.allerta(u) == nil or m688.soluzione(u)
end
-- siluri nei tubi o di riserva (Enhanced); nil nel classico o senza i dati di carico: si lancia come prima
local function ha_armi(u)
  local n = m688.armi_rimaste(u)
  return n == nil or n > 0
end
-- i non combattenti (mercantili, pescherecci, navi spia: flag 40h) non si ingaggiano finche' le armi non sono libere
-- (il peschereccio in pace); in guerra un convoglio nemico resta un bersaglio. Nel classico la funzione da' nil
local function non_combattente(u) return m688.bersaglio_non_combattente(u) == true end
local function caccia_finita(u)
  local t = m688.tempo_contatto(u)
  if t ~= nil then return t >= PRIMO_ATTACCO_S end
  return m688.variabile_maggiore(u, 450 + u, PRIMO_ATTACCO)
end
local function riprendi_rotta(u)
  local f = script["R_" .. u .. "_p1"]
  if f ~= nil then f(u) end
end

-- nave da guerra: segue la sua rotta; su un contatto nemico subacqueo accosta, fa ping e, se le regole lo consentono,
-- attacca con le armi antisom (ATTACK: riesce con probabilita' (18 - COLPO) / 18). Le navi nemiche no: la caccia
-- antisom su una nave di superficie illuminava col ping i sottomarini vicini (il tiro fra navi e' del motore e dei missili)
script.R_nave = function(u)
  if m688.bersaglio_arma(u) then goto evita end
  if not m688.bersaglio_nemico(u) or (non_combattente(u) and not armi_libere(u)) then goto ignora end
  if m688.bersaglio_aereo(u) or m688.bersaglio_nave(u) then goto ignora end
  if not contatto_buono(u) then goto ignora end
  m688.variabile(u, 11, 1)
  m688.ferma_navigazione(u)
  m688.accosta_verso_bersaglio(u)
  m688.telegrafo(u, CACCIA)
  if m688.caso(u, PING[allerta(u) + 1]) then m688.impulso_sonar(u) end
  -- una salva, poi ATTESA_SALVA passaggi prima della successiva; nell'Enhanced solo con una posizione stimata
  m688.variabile_piu(u, 450 + u)   -- i passaggi di caccia
  if m688.variabile_maggiore(u, 400 + u, 0) then
    m688.variabile_meno(u, 400 + u)
  elseif m688.variabile_maggiore(u, 470 + u, 0) then
    m688.variabile_meno(u, 470 + u)   -- dopo il tetto delle salve: la caccia ricomincia
  elseif armi_libere(u) and not m688.bersaglio_nave(u) and m688.bersaglio_vicino(u, UNITA[u].portata) and soluzione(u) and
         caccia_finita(u) then
    if not m688.variabile_minore(u, 460 + u, SALVE_MASSIME) then
      -- tante salve senza affondarlo: si torna ad ascoltare, e si riattacca solo dopo RIPRESA passaggi sul contatto
      m688.variabile(u, 460 + u, 0)
      m688.variabile(u, 470 + u, RIPRESA)
      goto ascolta
    end
    m688.messaggio(u, 19)
    m688.attacca(u, UNITA[u].portata, COLPO)
    m688.variabile(u, 400 + u, ATTESA_SALVA)
    m688.variabile_piu(u, 460 + u)
  end
  m688.ingaggia(u, AGGANCIO[allerta(u) + 1], "R_nave", "R_persa")
  m688.salva_modello(u)
  do return end
  ::ascolta::
  if UNITA[u].rotta then m688.riprendi_navigazione(u) end
  m688.telegrafo(u, UNITA[u].crociera)
  m688.comportamento(u, "R_nave")
  m688.salva_modello(u)
  do return end
  ::evita::
  m688.ferma_navigazione(u)
  m688.accosta_opposto(u)
  m688.telegrafo(u, 1)
  m688.comportamento(u, "R_nave")
  m688.salva_modello(u)
  m688.dopo(u, 90, "R_persa")
  do return end
  ::ignora::
  m688.comportamento(u, "R_nave")
  m688.salva_modello(u)
end

-- sottomarino: pattuglia lento; sul contatto nemico si avvicina (se insegue) e lancia entro la portata, al piu' `salve`
-- volte; davanti a un siluro scappa e scende
script.R_sottomarino = function(u)
  if m688.bersaglio_arma(u) then goto evita end
  if not m688.bersaglio_nemico(u) or (non_combattente(u) and not armi_libere(u)) then goto ignora end
  if m688.bersaglio_aereo(u) then goto ignora end
  if not contatto_buono(u) then goto ignora end
  m688.variabile(u, 11, 1)
  if armi_libere(u) and m688.bersaglio_vicino(u, UNITA[u].portata) and m688.variabile_minore(u, 100 + u, UNITA[u].salve) and
     soluzione(u) and ha_armi(u) then goto lancia end
  if allerta(u) >= 1 and soluzione(u) then
    m688.ferma_navigazione(u)
    m688.accosta_verso_bersaglio(u)
    m688.telegrafo(u, AVVICINAMENTO)
  end
  m688.ingaggia(u, AGGANCIO[allerta(u) + 1], "R_sottomarino", "R_persa")
  m688.salva_modello(u)
  do return end
  ::lancia::
  m688.variabile_piu(u, 100 + u)
  m688.ferma_navigazione(u)
  m688.accosta_verso_bersaglio(u)
  m688.telegrafo(u, AVVICINAMENTO)
  m688.ingaggia(u, AGGANCIO[allerta(u) + 1], "R_sottomarino", "R_persa")
  m688.salva_modello(u)
  -- il gestore di lancio crea il siluro dal modello corrente: dopo non si salva piu' il lanciatore
  script["R_siluro_" .. UNITA[u].parte](u)
  do return end
  ::evita::
  m688.ferma_navigazione(u)
  m688.accosta_opposto(u)
  m688.telegrafo(u, 1)
  m688.quota(u, UNITA[u].profonda, 1)
  m688.comportamento(u, "R_sottomarino")
  m688.salva_modello(u)
  m688.dopo(u, 120, "R_persa")
  do return end
  ::ignora::
  m688.comportamento(u, "R_sottomarino")
  m688.salva_modello(u)
end

-- aereo antisom (nel classico; nell'Enhanced lo guida il controllore di docs/13 e vai_al_bersaglio diventa un datum)
script.R_aereo = function(u)
  if not m688.bersaglio_nemico(u) or (non_combattente(u) and not armi_libere(u)) then goto ignora end
  if m688.bersaglio_nave(u) or m688.bersaglio_aereo(u) or m688.bersaglio_arma(u) then goto ignora end
  if not contatto_buono(u) then goto ignora end
  m688.variabile(u, 11, 1)
  m688.vai_al_bersaglio(u, 60, "R_aereo_sopra")
  m688.telegrafo(u, 1)
  m688.comportamento(u, "R_aereo")
  m688.salva_modello(u)
  do return end
  ::ignora::
  m688.comportamento(u, "R_aereo")
  m688.salva_modello(u)
end

script.R_aereo_sopra = function(u)
  -- sopra il bersaglio: attacca solo se quello che osserva adesso e' ancora un sottomarino nemico (l'osservazione gira
  -- su tutte le unita', anche amiche e navi)
  if armi_libere(u) and m688.bersaglio_nemico(u) and not non_combattente(u) and not (m688.bersaglio_nave(u) or m688.bersaglio_aereo(u) or m688.bersaglio_arma(u)) and
     contatto_buono(u) then
    m688.messaggio(u, 19)
    m688.attacca(u, 1, COLPO)
  end
  m688.telegrafo(u, UNITA[u].crociera)
  riprendi_rotta(u)
  m688.salva_modello(u)
end

-- bersaglio perso: la rotta di prima alla velocita' di crociera
script.R_persa = function(u)
  if UNITA[u].rotta then m688.riprendi_navigazione(u) end
  m688.telegrafo(u, UNITA[u].crociera)
  if UNITA[u].comportamento ~= "" then m688.comportamento(u, UNITA[u].comportamento) end
  m688.salva_modello(u)
end

-- pedinamento ravvicinato (S24): sul giocatore, con una traccia buona, il motore lo tiene nel cono sordo a `distanza`
-- miglia e 20 m sotto la quota che vede (m688.pedina_vicino), e ne segue le manovre con ritardo; se il giocatore pinga
-- entro 3 km smette e non torna, e l'evasione dell'IA lo porta via. Solo il giocatore: lo script non sa l'id del bersaglio
script.R_pedina_vicino = function(u)
  if m688.variabile_uguale(u, 480 + u, 1) and m688.ping_giocatore_entro(u, 3000, 60) then
    m688.pedina_vicino(u, -1)
    m688.variabile(u, 480 + u, 2)
  end
  if m688.variabile_uguale(u, 480 + u, 2) or not m688.bersaglio_id(u, 0) or not contatto_buono(u) then goto ignora end
  if m688.variabile_uguale(u, 480 + u, 0) and m688.pedina_vicino(u, 0, UNITA[u].distanza * 1852, -20) then
    m688.variabile(u, 480 + u, 1)
  end
  m688.ingaggia(u, AGGANCIO[allerta(u) + 1], "R_pedina_vicino", "R_persa")
  m688.salva_modello(u)
  do return end
  ::ignora::
  m688.comportamento(u, "R_pedina_vicino")
  m688.salva_modello(u)
end

-- pedinamento: sul contatto nemico si porta a `distanza` miglia e ci resta, alla stessa velocita', senza farsi notare;
-- spara solo se le regole lo consentono, come il sottomarino; davanti a un siluro scappa
script.R_pedina = function(u)
  if m688.bersaglio_arma(u) then goto evita end
  if not m688.bersaglio_nemico(u) or (non_combattente(u) and not armi_libere(u)) then goto ignora end
  if m688.bersaglio_aereo(u) then goto ignora end
  if not contatto_buono(u) then goto ignora end
  if armi_libere(u) and m688.bersaglio_vicino(u, UNITA[u].portata) and m688.variabile_minore(u, 100 + u, UNITA[u].salve) and
     soluzione(u) and ha_armi(u) then goto lancia end
  m688.ferma_navigazione(u)
  m688.accosta_verso_bersaglio(u)
  if m688.bersaglio_vicino(u, UNITA[u].distanza) then
    m688.uguaglia_velocita(u)
  else
    m688.telegrafo(u, AVVICINAMENTO * 1.6)
  end
  m688.ingaggia(u, AGGANCIO[allerta(u) + 1], "R_pedina", "R_persa")
  m688.salva_modello(u)
  do return end
  ::lancia::
  m688.variabile_piu(u, 100 + u)
  m688.ferma_navigazione(u)
  m688.accosta_verso_bersaglio(u)
  m688.ingaggia(u, AGGANCIO[allerta(u) + 1], "R_pedina", "R_persa")
  m688.salva_modello(u)
  script["R_siluro_" .. UNITA[u].parte](u)
  do return end
  ::evita::
  m688.ferma_navigazione(u)
  m688.accosta_opposto(u)
  m688.telegrafo(u, 1)
  m688.comportamento(u, "R_pedina")
  m688.salva_modello(u)
  m688.dopo(u, 120, "R_persa")
  do return end
  ::ignora::
  m688.comportamento(u, "R_pedina")
  m688.salva_modello(u)
end

-- in allarme le navi fanno ping
script.R_vigila = function(u)
  if m688.variabile_uguale(u, 11, 1) and m688.caso(u, PING[allerta(u) + 1]) then m688.impulso_sonar(u) end
  m688.dopo(u, VIGILA[allerta(u) + 1], "R_vigila")
end

-- fine della rotta di transito: l'unita' esce dal teatro
script.R_esce = function(u)
  m688.togli_unita(u)
end

-- lanci dei sottomarini dell'IA: i gestori di lancio dei kit senza il conto del giocatore
script.R_siluro_usa = function(u)
  m688.rumore_transitorio(u)
  m688.memorizza_bersaglio(u)
  m688.modello_azzera(u)
  m688.modello_classe(u, "mk48")
  m688.modello_flag(u, 41)
  m688.lancia(u, "KU1A_04a7", "KU1A_0484")
  script.KU1A_0441(u)
  m688.dopo(u, 170, "KU1A_043e")
  m688.dopo(u, 190, "KU1A_0467")
  m688.dopo(u, 280, "KU1A_04a7")
  do return end
end
script.R_siluro_urss = function(u)
  m688.rumore_transitorio(u)
  m688.memorizza_bersaglio(u)
  m688.modello_azzera(u)
  m688.modello_classe(u, "type53")
  m688.modello_flag(u, 49)
  m688.lancia(u, "KR3B_06fc", "KR3B_06d9")
  m688.modello_tipo(u, 1)
  m688.modello_rateo_quota(u, 10.287)
  m688.modello_virata(u, 9)
  m688.modello_accelerazione(u, 1.0286)
  m688.modello_avanti_tutta(u, 45.7143)
  m688.modello_rumore(u, 18)
  m688.modello_sonar(u, 15)
  m688.modello_integrita(u, 20)
  m688.modello_difesa(u, 100)
  m688.modello_quota_max(u, 548.64)
  m688.modello_4c(u, 1)
  m688.telegrafo(u, 1)
  m688.navigazione(u, 1)
  m688.collega(u, 1)
  m688.flag_scena(u, 0)
  m688.nuova_unita(u)
  m688.dopo(u, 150, "KR3B_0693")
  m688.dopo(u, 170, "KR3B_06bc")
  m688.dopo(u, 240, "KR3B_06fc")
  do return end
end

-- rotte: all'arrivo a ogni punto il successivo (le pattuglie ricominciano, i transiti escono)
script.R_2_p1 = function(u)
  m688.vai_a(u, 14909, 16679.3, 30, "R_2_p2")
  m688.salva_modello(u)
end
script.R_2_p2 = function(u)
  m688.vai_a(u, 11909, 13679.3, 30, "R_2_p3")
  m688.salva_modello(u)
end
script.R_2_p3 = function(u)
  m688.vai_a(u, 8909, 16679.3, 30, "R_2_p4")
  m688.salva_modello(u)
end
script.R_2_p4 = function(u)
  m688.vai_a(u, 11909, 19679.3, 30, "R_2_p1")
  m688.salva_modello(u)
end
script.R_3_p1 = function(u)
  m688.vai_a(u, 3988, -13333.2, 30, "R_3_p2")
  m688.salva_modello(u)
end
script.R_3_p2 = function(u)
  m688.vai_a(u, 4215.1, 5557.4, 30, "R_3_p3")
  m688.salva_modello(u)
end
script.R_3_p3 = function(u)
  m688.vai_a(u, 9530.5, 14452.9, 30, "R_3_p4")
  m688.salva_modello(u)
end
script.R_3_p4 = function(u)
  m688.vai_a(u, 13483, 23349.9, 30, "R_3_p5")
  m688.salva_modello(u)
end
script.R_3_p5 = function(u)
  m688.vai_a(u, 18213.5, 33362.8, 30, "R_3_p6")
  m688.salva_modello(u)
end
script.R_3_p6 = function(u)
  m688.vai_a(u, -7905.3, 44454.8, 30, "")
  m688.salva_modello(u)
end
script.R_4_p1 = function(u)
  m688.vai_a(u, 7460.6, -2215.8, 30, "")
  m688.salva_modello(u)
end
script.R_7_p1 = function(u)
  m688.vai_a(u, -51028.2, 89106.7, 30, "")
  m688.salva_modello(u)
end
script.R_8_p1 = function(u)
  m688.vai_a(u, -51028.2, 89106.7, 30, "")
  m688.salva_modello(u)
end

-- chiusura: codice 120 a missione conclusa, 121 a tempo scaduto (il giudizio lo danno gli obiettivi)
script.R_chiusura = function(u)
  m688.dopo(u, 20, "R_chiusura")
  do return end
  ::fine::
  m688.messaggio(u, 120)
end
script.R_tempo = function(u)
  m688.messaggio(u, 34)
  m688.messaggio(u, 121)
end

-- regole «quando... allora...» dell'editor: un controllo ogni 10 s sull'unita' della regola
local ZONE = {
  ["sud"] = { 3988, -13333.2, 2000 },
  ["varco"] = { 4215.1, 5557.4, 2000 },
  ["pacifico"] = { 23960.6, -22179.9, 6000 },
}
local function su_unita(u, id, domanda, ...)
  m688.seleziona(u, id)
  local r = domanda(u, ...)
  m688.seleziona(u, u)
  return r
end
-- delta
script.R_regola_0 = function(u)
  if m688.variabile_uguale(u, 200, 0) then
    m688.variabile(u, 200, 1)
    if m688.unita_esiste(u, 3) then
      m688.seleziona(u, 3)
      m688.posizione(u, 23960.6, -22179.9)
      m688.rotta_ora(u, 324.6)
      m688.velocita_ora(u, 6)
      script.R_3_p1(u)
    end
    m688.seleziona(u, u)
    do return end
  end
  m688.dopo(u, 10, "R_regola_0")
end
-- verso_il_pacifico
script.R_regola_1 = function(u)
  if m688.variabile_uguale(u, 201, 0) then
    m688.variabile(u, 201, 1)
    if m688.unita_esiste(u, 2) then
      m688.seleziona(u, 2)
      m688.vai_a(u, 4215.1, 5557.4, 30, "")
      m688.telegrafo(u, 0.421)
      m688.salva_modello(u)
      UNITA[2].rotta = true
      UNITA[2].crociera = 0.421
    end
    m688.seleziona(u, u)
    do return end
  end
  m688.dopo(u, 10, "R_regola_1")
end
-- dal_varco
script.R_regola_2 = function(u)
  if m688.variabile_uguale(u, 202, 0) and m688.in_cerchio(u, table.unpack(ZONE["varco"])) then
    m688.variabile(u, 202, 1)
    if m688.unita_esiste(u, 2) then
      m688.seleziona(u, 2)
      m688.vai_a(u, 3988, -13333.2, 30, "")
      m688.telegrafo(u, 0.337)
      m688.salva_modello(u)
      UNITA[2].rotta = true
      UNITA[2].crociera = 0.337
    end
    m688.seleziona(u, u)
    do return end
  end
  m688.dopo(u, 10, "R_regola_2")
end
-- al_margine
script.R_regola_3 = function(u)
  if m688.variabile_uguale(u, 203, 0) and m688.in_cerchio(u, table.unpack(ZONE["sud"])) then
    m688.variabile(u, 203, 1)
    if m688.unita_esiste(u, 2) then
      m688.seleziona(u, 2)
      m688.vai_a(u, 23960.6, -22179.9, 30, "")
      m688.telegrafo(u, 0.252)
      m688.salva_modello(u)
      UNITA[2].rotta = true
      UNITA[2].crociera = 0.252
    end
    m688.seleziona(u, u)
    do return end
  end
  m688.dopo(u, 10, "R_regola_3")
end
-- rapporto
script.R_regola_4 = function(u)
  if m688.variabile_uguale(u, 204, 0) and m688.obiettivo_compiuto(u, "trovato") and m688.trasmesso(u, "contatto", 0) then
    m688.variabile(u, 204, 1)
    m688.variabile(u, 302, 1)
    if m688.unita_esiste(u, 4) then
      m688.seleziona(u, 4)
      m688.posizione(u, 7451, -2179.9)
      m688.rotta_ora(u, 300)
      m688.velocita_ora(u, 14)
      script.R_4_p1(u)
    end
    if m688.unita_esiste(u, 5) then
      m688.seleziona(u, 5)
      m688.posizione(u, 7451, -179.9)
      m688.rotta_ora(u, 300)
      m688.velocita_ora(u, 100)
      m688.salva_modello(u)
    end
    if m688.unita_esiste(u, 6) then
      m688.seleziona(u, 6)
      m688.posizione(u, 53960.6, -22179.9)
      m688.rotta_ora(u, 270)
      m688.velocita_ora(u, 250)
      m688.salva_modello(u)
    end
    m688.seleziona(u, u)
    do return end
  end
  m688.dopo(u, 10, "R_regola_4")
end
-- copertura
script.R_regola_5 = function(u)
  if m688.variabile_uguale(u, 205, 0) then
    m688.variabile(u, 205, 1)
    m688.variabile(u, 305, 1)
    do return end
  end
  m688.dopo(u, 10, "R_regola_5")
end
-- classificati
script.R_regola_6 = function(u)
  if m688.variabile_uguale(u, 206, 0) and su_unita(u, 2, m688.classificato, 0, 1) and m688.variabile_uguale(u, 305, 1) then
    m688.variabile(u, 206, 1)
    m688.variabile(u, 305, 0)
    do return end
  end
  m688.dopo(u, 10, "R_regola_6")
end
-- pulita
script.R_regola_7 = function(u)
  if m688.variabile_uguale(u, 207, 0) and m688.obiettivo_compiuto(u, "seguito") and m688.variabile_uguale(u, 302, 1) then
    m688.variabile(u, 207, 1)
    m688.messaggio(u, 140)
    do return end
  end
  m688.dopo(u, 10, "R_regola_7")
end

return missione
