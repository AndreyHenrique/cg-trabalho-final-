// ===========================================================================
//  cilindro.h - (requisito 1.3.1) Cilindro canônico: raio 1, eixo Y, de y = 0 a y = 1, com tampas.
//  Superfície lateral: x² + z² = 1,  0 <= y <= 1
// ===========================================================================
#pragma once

#include "1_cenario/objetos/primitiva.h"

namespace cg {

class Cilindro : public Primitiva {
public:
    const char* tipo() const override { return "cilindro"; }
    bool intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const override;
    void caixaLocal(Vec3& mn, Vec3& mx) const override;
};

} // namespace cg
