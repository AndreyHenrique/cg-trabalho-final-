// ===========================================================================
//  projecoes.h - Projeções (requisito 3)
//
//  No ray casting, a projeção é a escolha dos raios: cada tipo de projeção
//  define de onde sai o raio de cada pixel e para que lado ele vai.
// ===========================================================================
#pragma once

#include "2_camera/camera.h"
#include "matematica/raio.h"

namespace cg {

// Raio que passa pelo ponto (px, py) de uma imagem largura x altura.
// px, py podem ter fração (ex.: 10.5 = centro do pixel 10).
// Perspectiva (3.1), ortográfica (3.2) ou oblíqua (3.3), conforme a câmera.
Raio gerarRaio(const Camera& camera, double px, double py, int largura, int altura);

// 3.1.1 Muda o campo de visão mantendo o centro da janela no lugar.
// fator > 1: janela maior = zoom out;  fator < 1: janela menor = zoom in.
void zoom(Camera& camera, double fator);

// 3.1.2 Posições de câmera que mostram 1, 2 e 3 pontos de fuga
Camera cameraUmPontoDeFuga();
Camera cameraDoisPontosDeFuga();
Camera cameraTresPontosDeFuga();

} // namespace cg
