// ===========================================================================
//  cone.h - Cone canônico: base de raio 1 em y = 0, vértice em (0, 1, 0).
//  Superfície lateral: x² + z² = (1 - y)²,  0 <= y <= 1  (com o disco da base)
// ===========================================================================
#pragma once

#include "geometria/primitiva.h"

namespace cg {

class Cone : public Primitiva {
public:
    const char* tipo() const override { return "Cone"; }
    bool intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const override;
    void caixaLocal(Vec3& mn, Vec3& mx) const override;
    std::unique_ptr<Primitiva> clonar() const override { return std::unique_ptr<Primitiva>(new Cone(*this)); }
};

} // namespace cg
