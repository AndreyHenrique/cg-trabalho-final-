// Requisito 1.4.3 - Escala
#include "1_cenario/transformacoes/transformacoes.h"

namespace cg {

//  | sx  0   0   0 |
//  | 0   sy  0   0 |
//  | 0   0   sz  0 |
//  | 0   0   0   1 |
Mat4 escala(const Vec3& s) {
    Mat4 r;
    r.m[0][0] = s.x;
    r.m[1][1] = s.y;
    r.m[2][2] = s.z;
    return r;
}

} // namespace cg
