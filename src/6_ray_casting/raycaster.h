// ===========================================================================
//  raycaster.h - Cor vista por um raio (requisito 6)
//
//  Para cada raio: acha o primeiro objeto atingido e calcula a cor com o
//  modelo de Phong, somando cada luz que não está bloqueada (sombra):
//
//      I = ka·Ia + Σ [ kd·Il·max(0, n·l) + ks·Il·max(0, r·v)^m ]
// ===========================================================================
#pragma once

#include "1_cenario/cena.h"

namespace cg {

// 'indiceObjeto' recebe o objeto atingido (-1 = fundo)
Vec3 corDoRaio(const Cena& cena, const Raio& raio, int& indiceObjeto);

} // namespace cg
