// ===========================================================================
//  objeto.h - Um objeto da cena (ex.: "Rei branco") é um GRUPO de partes.
//
//  Cada parte é uma primitiva (esfera, cilindro, cone ou malha) com uma matriz
//  'base', que a posiciona no objeto, e um material.
//
//  As transformações da interface agem no objeto inteiro:
//
//      matriz final da parte = ajustes.matriz() * base
// ===========================================================================
#pragma once

#include <memory>
#include <string>
#include <vector>
#include "1_cenario/transformacoes/ajustes.h"
#include "1_cenario/objetos/primitiva.h"
#include "1_cenario/materiais/material.h"

namespace cg {

// Resultado de uma interseção no MUNDO
struct Acerto {
    double t = 1e30;
    Vec3 ponto;
    Vec3 normal;                    // unitária, no mundo
    double u = 0, v = 0;
    const Material* material = nullptr;
    int indiceObjeto = -1;
};

struct Parte {
    std::unique_ptr<Primitiva> forma;
    Mat4 base;
    Material* material = nullptr;   // nullptr = usa o material do objeto

    Mat4 inversa, matrizNormal;     // calculadas em Objeto::atualizar()
};

class Objeto {
public:
    std::string nome;
    std::vector<Parte> partes;
    Material* material = nullptr;
    bool projetaSombra = true;      // falso para a lâmpada (a luz fica dentro dela)

    Ajustes ajustes;                // transformações escolhidas na interface
    Mat4 transformacao;             // = ajustes.matriz(); ver atualizar()

    // Caixa envolvente no mundo (acelera o ray casting e checa o 1º octante)
    Vec3 caixaMin, caixaMax;

    // ---- montagem, em coordenadas do mundo (1º octante) ----
    void adicionarEsfera(const Vec3& centro, double raio, Material* m = nullptr);
    void adicionarCilindro(const Vec3& centroBase, double raio, double altura, Material* m = nullptr);
    // altura negativa = cone de cabeça para baixo
    void adicionarCone(const Vec3& centroBase, double raio, double altura, Material* m = nullptr);
    // malha de 12 triângulos; a imagem da textura cobre 'tamanhoTextura' unidades
    void adicionarCaixa(const Vec3& minimo, const Vec3& maximo, Material* m = nullptr, double tamanhoTextura = 1);

    void atualizar();               // chame depois de mudar 'ajustes'

    bool intersectar(const Raio& raio, double tMin, double tMax, Acerto& acerto) const;

    std::string resumoPartes() const;   // ex.: "3 cilindros, 2 cones, 1 esfera"

private:
    Vec3 centro, centroBase;        // pontos fixos, medidos no objeto original
    void adicionarParte(Primitiva* forma, const Mat4& base, Material* m);
    bool raioTocaCaixa(const Raio& raio, double tMax) const;
};

} // namespace cg
