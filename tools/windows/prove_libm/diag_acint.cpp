// Diagnostico (docs/32_windows.md): le ipotesi della classificazione del Charlie II, Linux contro Windows
#include <cstdio>
#include "nucleo/acint.hpp"
using namespace m688;
int main(int, char** argv) {
    const CatalogoAcustico c = carica_acustica(argv[1]);
    std::vector<RigaOsservata> righe;
    for (const auto& r : voce_libreria(c, "charlie2")->righe) { righe.push_back({r.hz, 10.0 + r.db_relativo}); std::printf("riga %.17g %.17g\n", r.hz, r.db_relativo); }
    for (const auto& x : confronta_rapporti(righe, c, 5)) std::printf("%s p=%.17g conf=%.6g k=%.17g conc=%zu\n", x.id.c_str(), x.punteggio, x.confidenza, x.fattore_doppler, x.concordi.size());
}
