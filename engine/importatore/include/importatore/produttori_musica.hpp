#pragma once
// Il passo della tappa C dell'importatore (src/produttori_musica.cpp): la musica dei titoli (AdLib, Covox, Tandy)
// dal sequencer di CALLS.EXE.

#include "importatore/importatore.hpp"

namespace m688::importatore {

std::vector<Produttore> produttori_musica();

}  // namespace m688::importatore
