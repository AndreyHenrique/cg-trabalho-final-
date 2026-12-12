// ===========================================================================
//  camera.h - Câmera e projeções (requisitos 2 e 3)
//
//  Parâmetros (como na disciplina):
//    eye  - posição do observador
//    at   - ponto para onde se olha
//    up   - "up point": ponto que define o lado de cima (vup = up - eye)
//    d    - distância focal: distância do eye até o plano da janela
//    xmin, xmax, ymin, ymax - janela no plano z = -d (coordenadas de câmera)
//
//  Sistema de coordenadas da câmera (vetores unitários i, j, k):
//    k = (eye - at) / |eye - at|     (aponta para TRÁS do observador)
//    i = (vup × k) / |vup × k|       (direita)
//    j = k × i                       (cima)
//
//  Zoom: diminuir a janela = zoom in (menos campo de visão);
//        aumentar a janela = zoom out (mais campo de visão).
// ===========================================================================
#pragma once

#include "matematica/raio.h"

namespace cg {

enum TipoProjecao { PERSPECTIVA = 0, ORTOGRAFICA = 1, OBLIQUA = 2 };

class Camera {
public:
    Vec3 eye = Vec3(10, 14, 26);
    Vec3 at  = Vec3(10, 5, 10);
    Vec3 up  = Vec3(10, 15, 26);

    double d = 2.0;
    double xmin = -1, xmax = 1, ymin = -1, ymax = 1;

    TipoProjecao projecao = PERSPECTIVA;
    double obliquaAngulo = 45;    // direção da inclinação na imagem (graus)
    double obliquaFator = 0.5;    // 1 = cavaleira, 0.5 = gabinete

    // Base da câmera (i, j, k) calculada a partir de eye, at, up
    void base(Vec3& i, Vec3& j, Vec3& k) const;

    // Raio que passa pelo pixel (px, py) de uma imagem largura x altura.
    // px, py podem ter fração (ex.: 10.5 = centro do pixel 10).
    Raio gerarRaio(double px, double py, int largura, int altura) const;

    void zoom(double fator);      // fator < 1: zoom in; fator > 1: zoom out
};

} // namespace cg
