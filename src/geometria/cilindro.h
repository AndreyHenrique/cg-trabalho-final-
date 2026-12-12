// ===========================================================================
//  cilindro.h - Cilindro canônico: raio 1, eixo Y, de y = 0 a y = 1, com tampas.
//  Superfície lateral: x² + z² = 1,  0 <= y <= 1
// ===========================================================================
#pragma once

#include "geometria/primitiva.h"

namespace cg {

class Cilindro : public Primitiva {
public:
    const char* tipo() const override { return "Cilindro"; }
    bool intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const override;
    void caixaLocal(Vec3& mn, Vec3& mx) const override;
    std::unique_ptr<Primitiva> clonar() const override { return std::unique_ptr<Primitiva>(new Cilindro(*this)); }
};

} // namespace cg
