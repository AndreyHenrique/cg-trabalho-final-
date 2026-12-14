// Requisito 1.4.5 - Espelho em relação a um plano arbitrário
#include "1_cenario/transformacoes/transformacoes.h"

namespace cg {

// Plano: passa por p0 e tem normal unitária n.  P' = P - 2((P - p0)·n) n
//   parte linear:      I - 2 n nᵀ
//   parte translação:  2 (p0·n) n
Mat4 espelho(const Vec3& pontoDoPlano, const Vec3& normal) {
    Vec3 n = normalizar(normal);
    double d = produtoEscalar(pontoDoPlano, n);
    Mat4 r;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) r.m[i][j] -= 2.0 * n[i] * n[j];
        r.m[i][3] = 2.0 * d * n[i];
    }
    return r;
}

} // namespace cg
