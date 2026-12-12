// ===========================================================================
//  textura.h - Imagem usada como textura (requisito 1.3.3).
//
//  A primitiva devolve coordenadas (u, v) no ponto atingido; a textura
//  devolve a cor da imagem nessa posição (u: esquerda->direita,
//  v: cima->baixo). Valores fora de [0,1] repetem a imagem.
// ===========================================================================
#pragma once

#include <string>
#include <vector>
#include "matematica/vetor.h"

namespace cg {

class Textura {
public:
    std::string nome;
    int largura = 0, altura = 0;
    std::vector<Vec3> pixels;     // cores 0..1, linha por linha

    // Carrega PNG/JPG/BMP. Se falhar, gera um xadrez magenta (fácil de notar).
    bool carregar(const std::string& arquivo);

    // Cor em (u, v) com interpolação bilinear
    Vec3 amostrar(double u, double v) const;

private:
    Vec3 pixel(int x, int y) const;
};

} // namespace cg
