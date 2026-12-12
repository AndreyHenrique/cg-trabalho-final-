// ===========================================================================
//  esfera.h - Esfera canônica: centro na origem, raio 1.
//  Equação: x² + y² + z² = 1
// ===========================================================================
#pragma once

#include "geometria/primitiva.h"

namespace cg {

class Esfera : public Primitiva {
public:
    const char* tipo() const override { return "Esfera"; }
    bool intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const override;
    void caixaLocal(Vec3& mn, Vec3& mx) const override;
    std::unique_ptr<Primitiva> clonar() const override { return std::unique_ptr<Primitiva>(new Esfera(*this)); }
};

} // namespace cg
