// ===========================================================================
//  objeto.h - Um objeto da cena (ex.: "Rei branco") é um GRUPO de partes.
//
//  Cada Parte é uma primitiva (esfera, cilindro, cone ou malha) com:
//    - uma matriz 'base' que a posiciona dentro do objeto
//    - um material
//
//  O objeto inteiro tem uma matriz 'transformacao', alterada pela interface
//  (translação, rotação, escala, cisalhamento, espelho). Assim o pick e as
//  transformações agem na peça inteira, e não só em um pedaço dela.
//
//      matriz final da parte = transformacao * base
// ===========================================================================
#pragma once

#include <memory>
#include <string>
#include <vector>
#include "matematica/transformacoes.h"
#include "geometria/primitiva.h"
#include "geometria/malha.h"
#include "cena/material.h"

namespace cg {

// Resultado de uma interseção no MUNDO
struct Acerto {
    double t = 1e30;
    Vec3 ponto;
    Vec3 normal;                    // unitária, no mundo
    double u = 0, v = 0;
    const Material* material = nullptr;
    int indiceObjeto = -1;
    bool emissivaSemSombra = false;
};

struct Parte {
    std::unique_ptr<Primitiva> forma;
    Mat4 base;
    Material* material = nullptr;   // nullptr = usa o material do objeto

    // calculadas em Objeto::atualizar()
    Mat4 mundo, inversa, matrizNormal;
};

class Objeto {
public:
    std::string nome;
    std::vector<Parte> partes;
    Material* material = nullptr;   // material principal (pode ser trocado na interface)
    Mat4 transformacao;             // transformações aplicadas ao objeto
    bool projetaSombra = true;      // falso para a lâmpada (a luz fica dentro dela)

    // Caixa envolvente no mundo (usada para acelerar e para checar o 1º octante)
    Vec3 caixaMin, caixaMax;

    // ---- montagem (coordenadas do MUNDO, já no 1º octante) ----
    void adicionarEsfera(const Vec3& centro, double raio, Material* m = nullptr);
    void adicionarElipsoide(const Vec3& centro, const Vec3& raios, Material* m = nullptr);
    void adicionarCilindro(const Vec3& centroBase, const Vec3& eixo, double raio, double altura, Material* m = nullptr);
    void adicionarCone(const Vec3& centroBase, const Vec3& eixo, double raio, double altura, Material* m = nullptr);
    void adicionarMalha(std::unique_ptr<Malha> malha, Material* m = nullptr);

    // ---- transformações ----
    void aplicar(const Mat4& T);    // transformacao = T * transformacao
    void fixarEstadoInicial();      // o estado atual passa a ser o "original"
    void restaurar();               // volta ao estado original
    void atualizar();               // recalcula matrizes e caixa envolvente
    Vec3 centro() const { return (caixaMin + caixaMax) * 0.5; }

    // ---- ray casting ----
    bool intersectar(const Raio& raio, double tMin, double tMax, Acerto& acerto) const;
    bool raioTocaCaixa(const Raio& raio, double tMax) const;

    std::unique_ptr<Objeto> clonar() const;
    std::string resumoPartes() const;   // ex.: "2 Cilindro, 1 Cone, 1 Esfera"

private:
    Mat4 transformacaoInicial;
    void adicionarParte(std::unique_ptr<Primitiva> forma, const Mat4& base, Material* m);
};

} // namespace cg
