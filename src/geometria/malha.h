// ===========================================================================
//  malha.h - Malha de triângulos (requisito 1.3.1 "Malha").
//
//  Cada triângulo guarda 3 vértices e as coordenadas de textura (u,v) de
//  cada vértice. Use adicionarCaixa() para montar paralelepípedos, ou
//  adicionarTriangulo() para qualquer outra forma.
// ===========================================================================
#pragma once

#include <vector>
#include "geometria/primitiva.h"

namespace cg {

struct Triangulo {
    Vec3 a, b, c;
    double ua = 0, va = 0, ub = 0, vb = 0, uc = 0, vc = 0;
};

class Malha : public Primitiva {
public:
    std::vector<Triangulo> triangulos;

    const char* tipo() const override { return "Malha"; }
    bool intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const override;
    void caixaLocal(Vec3& mn, Vec3& mx) const override;
    std::unique_ptr<Primitiva> clonar() const override { return std::unique_ptr<Primitiva>(new Malha(*this)); }

    void adicionarTriangulo(const Triangulo& t);

    // Paralelepípedo de 'minimo' a 'maximo' (12 triângulos, 8 vértices).
    // Textura: cada face usa as coordenadas do mundo divididas por 'tamanhoTextura'
    // (a imagem inteira cobre um quadrado de lado 'tamanhoTextura').
    void adicionarCaixa(const Vec3& minimo, const Vec3& maximo, double tamanhoTextura = 1.0);

    int numeroDeVertices() const { return (int)triangulos.size() * 3; }

private:
    Vec3 cxMin = Vec3(1e30, 1e30, 1e30), cxMax = Vec3(-1e30, -1e30, -1e30);
    bool raioTocaCaixa(const Raio& r, double tMax) const;
};

} // namespace cg
