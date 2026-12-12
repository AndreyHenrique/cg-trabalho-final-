// ===========================================================================
//  raio.h - Raio (semirreta):  P(t) = origem + t * direcao,  t >= 0
// ===========================================================================
#pragma once

#include "matematica/vetor.h"

namespace cg {

struct Raio {
    Vec3 origem;
    Vec3 direcao;

    Raio() {}
    Raio(const Vec3& o, const Vec3& d) : origem(o), direcao(d) {}

    Vec3 ponto(double t) const { return origem + direcao * t; }
};

} // namespace cg
