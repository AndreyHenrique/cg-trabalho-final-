// ===========================================================================
//  pick.h - Função de pick (requisito 5.1)
// ===========================================================================
#pragma once

#include "1_cenario/cena.h"
#include "2_camera/camera.h"

namespace cg {

// Índice do objeto visto no pixel (px, py) da imagem (-1 = nenhum)
int pick(const Cena& cena, const Camera& camera, double px, double py, int largura, int altura);

} // namespace cg
