// ===========================================================================
//  cena.h - Tudo o que existe no mundo: objetos, materiais, textura e luzes.
//  O conteúdo da cena (o que é colocado onde) está em cena_xadrez.cpp.
// ===========================================================================
#pragma once

#include <memory>
#include <string>
#include <vector>
#include "1_cenario/objetos/objeto.h"
#include "1_cenario/materiais/material.h"
#include "1_cenario/materiais/textura.h"
#include "1_cenario/luzes/luz.h"

namespace cg {

class Cena {
public:
    std::vector<std::unique_ptr<Objeto>> objetos;
    std::vector<std::unique_ptr<Material>> materiais;
    std::unique_ptr<Textura> textura;

    LuzPontual pontual;             // 1.5.1
    LuzSpot spot;                   // 1.5.2
    LuzDirecional direcional;       // 1.5.3
    LuzAmbiente ambiente;           // 1.5.4
    bool sombras = true;            // 4

    // 'cor' vale para ka e kd (com textura, a cor vem da imagem)
    Material* novoMaterial(const std::string& nome, const Vec3& cor, const Vec3& ks, double brilho);
    Objeto* novoObjeto(const std::string& nome, Material* material);

    // Primeiro objeto atingido pelo raio com t < tMax (a base do ray casting)
    bool intersectar(const Raio& raio, double tMax, Acerto& acerto) const;

    // Requisito 1.2: devolve o primeiro objeto fora do 1º octante (nullptr = nenhum)
    const Objeto* foraDoPrimeiroOctante() const;
};

} // namespace cg
