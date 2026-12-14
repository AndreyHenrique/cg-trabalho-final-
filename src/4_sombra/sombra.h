// ===========================================================================
//  sombra.h - Sombra (requisito 4)
//
//  De cada ponto visível sai um "raio de sombra" até cada luz. Se houver um
//  objeto no caminho, aquela luz não ilumina o ponto.
// ===========================================================================
#pragma once

#include "1_cenario/cena.h"

namespace cg {

// Existe algum objeto entre o ponto (com normal n) e a luz?
bool estaNaSombra(const Cena& cena, const Vec3& ponto, const Vec3& n, const Iluminacao& luz);

} // namespace cg
