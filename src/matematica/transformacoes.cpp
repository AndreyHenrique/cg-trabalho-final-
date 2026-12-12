#include "matematica/transformacoes.h"

namespace cg {

Mat4 translacao(double dx, double dy, double dz) {
    Mat4 r;
    r.m[0][3] = dx;
    r.m[1][3] = dy;
    r.m[2][3] = dz;
    return r;
}

Mat4 translacao(const Vec3& d) { return translacao(d.x, d.y, d.z); }

Mat4 escala(double sx, double sy, double sz) {
    Mat4 r;
    r.m[0][0] = sx;
    r.m[1][1] = sy;
    r.m[2][2] = sz;
    return r;
}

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

Mat4 rotacaoEixo(Eixo eixo, double graus) {
    if (eixo == EIXO_X) return rotacaoX(graus);
    if (eixo == EIXO_Y) return rotacaoY(graus);
    return rotacaoZ(graus);
}

// ---------------------------------------------------------------------------
//  Método 1: mudança de sistema de coordenadas
//
//  1) Monta uma base ortonormal (u, v, w) com w = direção do eixo.
//  2) B = matriz cujas LINHAS são u, v, w: leva do mundo para a base (u,v,w).
//     Nessa base o eixo de rotação é o próprio eixo z.
//  3) Gira em torno de z e volta:  R = Bᵀ * Rz(θ) * B   (Bᵀ = B⁻¹, pois B é ortonormal)
//  4) Como o eixo passa por 'ponto':  M = T(ponto) * R * T(-ponto)
// ---------------------------------------------------------------------------
Mat4 rotacaoArbitrariaMudancaDeBase(const Vec3& ponto, const Vec3& direcao, double graus) {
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

// ---------------------------------------------------------------------------
//  Método 2: quatérnio  q = (cos θ/2, sen θ/2 · u)
// ---------------------------------------------------------------------------
Mat4 rotacaoArbitrariaQuaternio(const Vec3& ponto, const Vec3& direcao, double graus) {
    Quaternio q = Quaternio::deEixoAngulo(direcao, graus);
    return translacao(ponto) * q.paraMatriz() * translacao(-ponto);
}

Mat4 cisalhamento(Eixo afetado, Eixo referencia, double anguloGraus) {
    Mat4 r;
    if (afetado != referencia)
        r.m[afetado][referencia] = std::tan(grausParaRadianos(anguloGraus));
    return r;
}

// Parte linear: I - 2 n nᵀ ;  parte de translação: 2 (p0·n) n
Mat4 espelho(const Vec3& pontoDoPlano, const Vec3& normal) {
    Vec3 n = normalizar(normal);
    double nn[3] = {n.x, n.y, n.z};
    Mat4 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r.m[i][j] = (i == j ? 1.0 : 0.0) - 2.0 * nn[i] * nn[j];
    double d = produtoEscalar(pontoDoPlano, n);
    r.m[0][3] = 2.0 * d * n.x;
    r.m[1][3] = 2.0 * d * n.y;
    r.m[2][3] = 2.0 * d * n.z;
    return r;
}

Mat4 comPivo(const Mat4& M, const Vec3& pivo) {
    return translacao(pivo) * M * translacao(-pivo);
}

Mat4 alinharEixoYCom(const Vec3& direcao) {
    Vec3 y(0, 1, 0);
    Vec3 d = normalizar(direcao);
    double c = produtoEscalar(y, d);
    if (c > 0.999999) return Mat4();                 // já alinhado
    if (c < -0.999999) return rotacaoX(180);         // sentido oposto
    Vec3 eixo = produtoVetorial(y, d);
    double graus = radianosParaGraus(std::acos(c));
    return Quaternio::deEixoAngulo(eixo, graus).paraMatriz();
}

} // namespace cg
