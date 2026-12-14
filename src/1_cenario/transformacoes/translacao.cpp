// Requisito 1.4.1 - Translação
#include "1_cenario/transformacoes/transformacoes.h"

namespace cg {

//  | 1  0  0  dx |
//  | 0  1  0  dy |
//  | 0  0  1  dz |
//  | 0  0  0  1  |
Mat4 translacao(const Vec3& d) {
    Mat4 r;
    r.m[0][3] = d.x;
    r.m[1][3] = d.y;
    r.m[2][3] = d.z;
    return r;
}

Mat4 comPivo(const Mat4& M, const Vec3& pivo) {
    return translacao(pivo) * M * translacao(-pivo);
}

} // namespace cg
