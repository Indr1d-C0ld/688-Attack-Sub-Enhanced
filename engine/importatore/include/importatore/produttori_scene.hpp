#pragma once
// I passi della tappa B dell'importatore (src/produttori_scene.cpp): i 22 scenari e i kit delle missioni rapide.

#include "importatore/importatore.hpp"

#include <functional>

namespace m688::importatore {

const std::vector<std::string>& scene_originali();   // SCENE0A ... SCENE9C
std::vector<Produttore> produttori_scene();

// La proiezione azimutale equidistante WGS84 dei teatri (src/proiezione.cpp), come la calcola pyproj; vuota finche'
// manca la geodetica: le scene georeferenziate allora non si importano
namespace scena { struct Teatro; }
std::function<std::function<std::pair<double, double>(double, double)>(const scena::Teatro&)> proiezione_teatro();

}  // namespace m688::importatore
