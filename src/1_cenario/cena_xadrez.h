// ===========================================================================
//  cena_xadrez.h - Monta a cena "Xeque-mate" (requisitos 1.1, 1.2 e 1.3)
//
//  É AQUI que se muda a cena: peças, posições, materiais e luzes.
//  Unidade: 1 casa do tabuleiro = 1 unidade. Tudo fica no 1º octante.
// ===========================================================================
#pragma once

#include "1_cenario/cena.h"
#include "2_camera/camera.h"

namespace cg {

Cena montarCenaXadrez();
Camera cameraPadrao();

} // namespace cg
