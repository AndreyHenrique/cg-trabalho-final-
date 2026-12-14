// ===========================================================================
//  camera.h - Câmera (requisito 2)
//
//    2.1.1 eye - posição do observador
//    2.1.2 at  - ponto para onde se olha
//    2.1.3 up  - "up point": ponto que define o lado de cima (vup = up - eye)
//    2.2.1 d   - distância focal: distância do eye até o plano da janela
//    2.2.2 xmin, xmax, ymin, ymax - janela no plano z = -d (coord. de câmera)
//
//  Como os raios saem da câmera: ver 3_projecoes/projecoes.cpp.
// ===========================================================================
#pragma once

#include "matematica/vetor.h"

namespace cg {

enum TipoProjecao { PERSPECTIVA = 0, ORTOGRAFICA = 1, OBLIQUA = 2 };

struct Camera {
    Vec3 eye, at, up;

    double d = 2.0;
    double xmin = -0.7, xmax = 0.7, ymin = -0.7, ymax = 0.7;

    TipoProjecao projecao = PERSPECTIVA;
    double obliquaAngulo = 45;    // direção da inclinação na imagem (graus)
    double obliquaFator = 0.5;    // 1 = cavaleira, 0.5 = cabinet

    // Sistema de coordenadas da câmera (vetores unitários, no mundo):
    //   k = (eye - at) / |eye - at|     (aponta para TRÁS do observador)
    //   i = (vup × k) / |vup × k|       (direita)
    //   j = k × i                       (cima)
    void base(Vec3& i, Vec3& j, Vec3& k) const;
};

} // namespace cg
