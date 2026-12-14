// Requisito 1.4.2 - Rotação: eixos x, y, z e eixo arbitrário
#include "1_cenario/transformacoes/transformacoes.h"

namespace cg {

//  Rx:  | 1   0     0  |
//       | 0  cos  -sen |
//       | 0  sen   cos |
Mat4 rotacaoX(double graus) {
    double c = std::cos(grausParaRadianos(graus)), s = std::sin(grausParaRadianos(graus));
    Mat4 r;
    r.m[1][1] = c; r.m[1][2] = -s;
    r.m[2][1] = s; r.m[2][2] = c;
    return r;
}

//  Ry:  |  cos  0  sen |
//       |   0   1   0  |
//       | -sen  0  cos |
Mat4 rotacaoY(double graus) {
    double c = std::cos(grausParaRadianos(graus)), s = std::sin(grausParaRadianos(graus));
    Mat4 r;
    r.m[0][0] = c;  r.m[0][2] = s;
    r.m[2][0] = -s; r.m[2][2] = c;
    return r;
}

//  Rz:  | cos  -sen  0 |
//       | sen   cos  0 |
//       |  0     0   1 |
Mat4 rotacaoZ(double graus) {
    double c = std::cos(grausParaRadianos(graus)), s = std::sin(grausParaRadianos(graus));
    Mat4 r;
    r.m[0][0] = c; r.m[0][1] = -s;
    r.m[1][0] = s; r.m[1][1] = c;
    return r;
}

// ---------------------------------------------------------------------------
//  Rotação em eixo arbitrário por mudança de sistema de coordenadas
//
//  1) Monta uma base ortonormal (u, v, w) com w = direção do eixo.
//  2) B = matriz cujas LINHAS são u, v, w: leva do mundo para a base (u,v,w).
//     Nessa base o eixo de rotação é o próprio eixo z.
//  3) Gira em torno de z e volta:  R = Bᵀ * Rz(θ) * B   (Bᵀ = B⁻¹, pois B é ortonormal)
//  4) Como o eixo passa por 'ponto':  M = T(ponto) * R * T(-ponto)
// ---------------------------------------------------------------------------
Mat4 rotacaoArbitraria(const Vec3& ponto, const Vec3& direcao, double graus) {
    Vec3 w = normalizar(direcao);
    // escolhe um vetor auxiliar que não seja paralelo a w
    Vec3 aux = (std::fabs(w.x) < 0.9) ? Vec3(1, 0, 0) : Vec3(0, 1, 0);
    Vec3 u = normalizar(produtoVetorial(aux, w));
    Vec3 v = produtoVetorial(w, u);

    Mat4 B;   // mundo -> base (u, v, w)
    B.m[0][0] = u.x; B.m[0][1] = u.y; B.m[0][2] = u.z;
    B.m[1][0] = v.x; B.m[1][1] = v.y; B.m[1][2] = v.z;
    B.m[2][0] = w.x; B.m[2][1] = w.y; B.m[2][2] = w.z;

    Mat4 R = B.transposta() * rotacaoZ(graus) * B;
    return translacao(ponto) * R * translacao(-ponto);
}

} // namespace cg
