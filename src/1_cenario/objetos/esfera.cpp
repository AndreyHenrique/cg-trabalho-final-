#include "1_cenario/objetos/esfera.h"

namespace cg {

// Substituindo P(t) = O + tD em |P|² = 1:
//   (D·D) t² + 2(O·D) t + (O·O - 1) = 0
bool Esfera::intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const {
    double A = produtoEscalar(r.direcao, r.direcao);
    double B = 2.0 * produtoEscalar(r.origem, r.direcao);
    double C = produtoEscalar(r.origem, r.origem) - 1.0;
    double delta = B * B - 4 * A * C;
    if (delta < 0) return false;

    double raiz = std::sqrt(delta);
    double t = (-B - raiz) / (2 * A);          // raiz menor (mais próxima)
    if (t <= tMin || t >= tMax) {
        t = (-B + raiz) / (2 * A);             // tenta a outra
        if (t <= tMin || t >= tMax) return false;
    }

    Vec3 p = r.ponto(t);
    a.t = t;
    a.normal = p;                              // na esfera unitária, normal = ponto
    a.u = 0.5 + std::atan2(p.z, p.x) / (2 * PI_CG);
    a.v = std::acos(std::fmax(-1.0, std::fmin(1.0, p.y))) / PI_CG;
    return true;
}

void Esfera::caixaLocal(Vec3& mn, Vec3& mx) const {
    mn = Vec3(-1, -1, -1);
    mx = Vec3(1, 1, 1);
}

} // namespace cg
