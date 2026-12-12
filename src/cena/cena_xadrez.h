// ===========================================================================
//  cena_xadrez.h - Monta a cena "Mesa de Xadrez" e as câmeras de exemplo.
//
//  É AQUI que vocês mudam a cena: posição das peças, materiais, luzes...
//  Unidade: 1 casa do tabuleiro = 1 unidade. Tudo fica no 1º octante.
// ===========================================================================
#pragma once

#include "cena/cena.h"
#include "camera/camera.h"

namespace cg {

void montarCenaXadrez(Cena& cena);

// Centro (no topo do tabuleiro) da casa indicada, ex.: casa('e', 4)
Vec3 casa(char coluna, int linha);

// Câmeras prontas para a apresentação (requisito 3.1.2)
Camera cameraPadrao();
Camera cameraUmPontoDeFuga();
Camera cameraDoisPontosDeFuga();
Camera cameraTresPontosDeFuga();

} // namespace cg
