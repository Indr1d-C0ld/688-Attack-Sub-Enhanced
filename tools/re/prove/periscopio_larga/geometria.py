# La geometria della vista al periscopio passa dalle costanti a ParametriOculare::posto (una volta sola, 24/12/2026)
import re, pathlib
R = pathlib.Path(__file__).resolve().parents[4] / "engine/grafica"
def cambia(p, coppie):
    s = p.read_text()
    for a, b, n in coppie:
        assert s.count(a) == n, (p.name, a, s.count(a), n)
        s = s.replace(a, b)
    p.write_text(s)
# --- oculare.hpp
cambia(R / "include/grafica/oculare.hpp", [
("struct ParametriOculare {\n", """// Dove sta la vista sulla tela e quanto e' grande. Di serie quella di sempre, 640x360 sopra il pannello; le postazioni a
// 960x540 (roadmap 40) ci mettono il loro oculare, che ha una cornice sua
struct PostoOculare {
    int cx = 320, cy = 180;                  // il centro della vista
    int raggio = 150;                        // il cerchio dell'oculare: righe 30-330, sotto la scala in alto
    int tv_mezza_l = 200, tv_mezza_a = 150;  // lo schermo TV 4:3, 400 x 300
    Rettangolo tela{0, 0, 640, 360};         // le colonne e le righe della tela che la vista riempie
    int tacca_lunga = 6, tacca_corta = 3;    // le divisioni del reticolo (quello sovietico ha 2 e 1 pixel in piu')
    bool scala = true;                       // la scala dei rilevamenti nelle prime 30 righe
    bool vignetta = true;                    // il bordo del campo che sfuma nel nero a retino; no: il taglio netto
    int fondo() const { return tela.y + tela.h; }
    int destra() const { return tela.x + tela.w; }
};

struct ParametriOculare {
    PostoOculare posto;
""", 1),
("inline constexpr int CENTRO_X = 320, CENTRO_Y = 180;   // centro della vista (ALTEZZA_VISTA / 2)\ninline constexpr int RAGGIO = 150;                     // cerchio dell'oculare: righe 30-330, sotto la scala in alto\ninline constexpr int TV_MEZZA_L = 200;                 // schermo TV 4:3, 400 x 300\n",
 "// le misure della vista di sempre (PostoOculare di serie)\ninline constexpr int CENTRO_X = 320, CENTRO_Y = 180, RAGGIO = 150, TV_MEZZA_L = 200;\n", 1),
])
# --- oculare.cpp: tutte le funzioni che usano le costanti hanno `p`
f = R / "src/oculare.cpp"
s = f.read_text()
s = s.replace("return {CENTRO_X - TV_MEZZA_L, CENTRO_Y - RAGGIO, 2 * TV_MEZZA_L, 2 * RAGGIO};", "return {p.posto.cx - p.posto.tv_mezza_l, p.posto.cy - p.posto.tv_mezza_a, 2 * p.posto.tv_mezza_l, 2 * p.posto.tv_mezza_a};")
s = s.replace("ay = std::fabs(dy) - (RAGGIO - R);", "ay = std::fabs(dy) - (p.posto.tv_mezza_a - R);")
s = s.replace("std::fabs(dy) / RAGGIO);", "std::fabs(dy) / p.posto.tv_mezza_a);")
for a, b in [("CENTRO_X", "p.posto.cx"), ("CENTRO_Y", "p.posto.cy"), ("TV_MEZZA_L", "p.posto.tv_mezza_l")]:
    s = re.sub(r"\b%s\b" % a, b, s)
s = re.sub(r"\bRAGGIO\b", "p.posto.raggio", s)
def uno(a, b, n=1):
    global s
    assert s.count(a) == n, (a, s.count(a))
    s = s.replace(a, b)
uno("tacche(true, 6, 3, false);", "tacche(true, p.posto.tacca_lunga, p.posto.tacca_corta, false);")
uno("tacche(false, 6, 3, false);", "tacche(false, p.posto.tacca_lunga, p.posto.tacca_corta, false);")
uno("tacche(true, 8, 4, true);", "tacche(true, p.posto.tacca_lunga + 2, p.posto.tacca_corta + 1, true);")
uno("tacche(false, 8, 4, true);", "tacche(false, p.posto.tacca_lunga + 2, p.posto.tacca_corta + 1, true);")
uno("if (y < 30) continue;   // la scala dei rilevamenti in alto resta", "if (p.posto.scala && y < 30) continue;   // la scala dei rilevamenti in alto resta")
uno("if (b <= inizio) continue;", "if (b <= inizio || !p.posto.vignetta) continue;")
f.write_text(s)
# --- periscopio.cpp
f = R / "src/periscopio.cpp"
s = f.read_text()
testa, coda = s[:s.index("void Periscopio::disegna_reticolo(Tela& t")], s[s.index("void Periscopio::disegna_reticolo(Tela& t"):]
s = testa
uno("    const double el = radianti(v.oculare.elevazione_gradi) + std::atan((RIGA_OCCHIO - (y + 0.5))", "    const double el = radianti(v.oculare.elevazione_gradi) + std::atan((v.oculare.posto.cy - (y + 0.5))")
s = s.replace("CENTRO_X + std::tan", "v.oculare.posto.cx + std::tan")
uno("if (xl < 0.0 || xl >= LARGHEZZA_TELA) continue;", "if (xl < v.oculare.posto.tela.x || xl >= v.oculare.posto.destra()) continue;")
uno("int lim = ALTEZZA_VISTA;", "int lim = v.oculare.posto.fondo();", 2)
uno(": ALTEZZA_VISTA;", ": v.oculare.posto.fondo();", 3)
# il riflesso dei fanali: la riga dell'occhio e il fondo della vista
uno("std::uint32_t seme, int riga_min);", "std::uint32_t seme, int riga_min, const PostoOculare& posto);")
uno("std::uint32_t seme, int riga_min) {", "std::uint32_t seme, int riga_min, const PostoOculare& posto) {")
uno("std::atan((y - RIGA_OCCHIO) / ppr) - elevazione_ottica : (y - RIGA_OCCHIO) / ppr;", "std::atan((y - posto.cy) / ppr) - elevazione_ottica : (y - posto.cy) / ppr;")
uno("    const int y0 = std::max(riga_min, 0);\n    for (int y = y0; y < ALTEZZA_VISTA; ++y) {", "    const int y0 = std::max(riga_min, posto.tela.y);\n    for (int y = y0; y < posto.fondo(); ++y) {")
uno("static_cast<int>(std::ceil(std::max(riga_mare, yo))) + 1);", "static_cast<int>(std::ceil(std::max(riga_mare, yo))) + 1, v.oculare.posto);")
uno("static_cast<int>(std::ceil(std::max(riga_mare(rl), yo))) + 1);", "static_cast<int>(std::ceil(std::max(riga_mare(rl), yo))) + 1, v.oculare.posto);")
uno("    return RIGA_OCCHIO + depressione_orizzonte", "    return v.oculare.posto.cy + depressione_orizzonte")
uno("    return RIGA_OCCHIO - std::tan(elevazione - e)", "    return v.oculare.posto.cy - std::tan(elevazione - e)")
uno("    q.cx = CENTRO_X;\n    q.cy = RIGA_OCCHIO;", "    q.cx = v.oculare.posto.cx;\n    q.cy = v.oculare.posto.cy;")
uno("oculare::area(v.oculare) : Rettangolo{0, 0, LARGHEZZA_TELA, ALTEZZA_VISTA};", "oculare::area(v.oculare) : v.oculare.posto.tela;")
uno("    t.imposta_ritaglio({0, 0, LARGHEZZA_TELA, ALTEZZA_VISTA});", "    t.imposta_ritaglio(v.oculare.posto.tela);")
uno("    t.rettangolo_pieno(0, 0, LARGHEZZA_TELA, 30, colori::NERO);\n    disegna_scala(t, v);\n    t.togli_ritaglio();", "    if (v.oculare.posto.scala) {\n        t.rettangolo_pieno(0, 0, LARGHEZZA_TELA, 30, colori::NERO);\n        disegna_scala(t, v);\n    }\n    t.togli_ritaglio();")
uno("    for (int y = 0; y < ALTEZZA_VISTA; ++y) {\n        const double indice = indice_fondo(v, y, yo);\n        for (int x = 0; x < LARGHEZZA_TELA; ++x)", "    const Rettangolo& r = v.oculare.posto.tela;\n    for (int y = r.y; y < r.y + r.h; ++y) {\n        const double indice = indice_fondo(v, y, yo);\n        for (int x = r.x; x < r.x + r.w; ++x)")
uno("return v.oculare.attivo ? riga_elevazione(v, -d) : RIGA_OCCHIO + d * ppr;", "return v.oculare.attivo ? riga_elevazione(v, -d) : v.oculare.posto.cy + d * ppr;")
f.write_text(s + coda)
