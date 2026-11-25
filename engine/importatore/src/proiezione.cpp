// La proiezione azimutale equidistante WGS84 dei teatri come la calcola pyproj (PROJ 9.8.1, src/projections/aeqd.cpp,
// modo obliquo ellissoidico): gradi -> radianti (unitconvert), meno la longitudine d'origine, di nuovo gradi, problema
// inverso della geodetica di Karney (terzi/geodesic, la stessa di PROJ) sulla sfera unitaria con l'appiattimento WGS84,
// poi x = a s sin(az), y = a s cos(az). I passaggi sono gli stessi per avere le stesse cifre alla quarta decimale.

#include "importatore/produttori_scene.hpp"

#include "scena_lua.hpp"

extern "C" {
#include "geodesic.h"
}

#include <cmath>
#include <memory>

namespace m688::importatore {

namespace {
constexpr double DEG_TO_RAD = .017453292519943296;   // come proj_internal.h
constexpr double A_WGS84 = 6378137.0, RF_WGS84 = 298.257223563;
constexpr double EPS10 = 1.e-10;
}  // namespace

std::function<std::function<std::pair<double, double>(double, double)>(const scena::Teatro&)> proiezione_teatro() {
    return [](const scena::Teatro& t) -> std::function<std::pair<double, double>(double, double)> {
        auto g = std::make_shared<geod_geodesic>();
        geod_init(g.get(), 1, 1 / RF_WGS84);
        const double phi0 = t.lat_0 * DEG_TO_RAD, lam0 = t.lon_0 * DEG_TO_RAD;
        return [g, phi0, lam0](double lon, double lat) -> std::pair<double, double> {
            double lam = lon * DEG_TO_RAD - lam0;
            const double phi = lat * DEG_TO_RAD;
            if (std::fabs(lam) > M_PI) lam = std::remainder(lam, 2 * M_PI);   // adjlon (non capita nei teatri)
            if (std::fabs(lam) < EPS10 && std::fabs(phi - phi0) < EPS10) return {0.0, 0.0};
            double s12 = 0, azi1 = 0, azi2 = 0;
            geod_inverse(g.get(), phi0 / DEG_TO_RAD, 0, phi / DEG_TO_RAD, lam / DEG_TO_RAD, &s12, &azi1, &azi2);
            azi1 *= DEG_TO_RAD;
            return {A_WGS84 * (s12 * std::sin(azi1)), A_WGS84 * (s12 * std::cos(azi1))};
        };
    };
}

}  // namespace m688::importatore
