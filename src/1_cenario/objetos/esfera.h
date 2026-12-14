// ===========================================================================
//  esfera.h - (requisito 1.3.1) Esfera canônica: centro na origem, raio 1.
//  Equação: x² + y² + z² = 1
// ===========================================================================
#pragma once

#include "1_cenario/objetos/primitiva.h"

namespace cg {

class Esfera : public Primitiva {
public:
    const char* tipo() const override { return "esfera"; }
    bool intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const override;
    void caixaLocal(Vec3& mn, Vec3& mx) const override;
};

} // namespace cg
