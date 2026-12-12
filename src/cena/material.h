// ===========================================================================
//  material.h - Material para o modelo de iluminação de Phong (requisito 1.3.2)
//
//    ka  - reflexão ambiente   (cor sob a luz ambiente)
//    kd  - reflexão difusa     (cor "fosca")
//    ks  - reflexão especular  (cor do brilho)
//    brilho (m) - expoente especular: maior = brilho menor e mais concentrado
//    textura - se existir, a cor da imagem substitui kd e ka
//    emissao - cor que o objeto emite sozinho (ex.: lâmpada acesa)
// ===========================================================================
#pragma once

#include <string>
#include "matematica/vetor.h"
#include "cena/textura.h"

namespace cg {

struct Material {
    std::string nome;
    Vec3 ka = Vec3(0.2, 0.2, 0.2);
    Vec3 kd = Vec3(0.7, 0.7, 0.7);
    Vec3 ks = Vec3(0.3, 0.3, 0.3);
    double brilho = 20;
    const Textura* textura = nullptr;
    Vec3 emissao;
};

} // namespace cg
