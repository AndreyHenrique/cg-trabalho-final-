#include "1_cenario/objetos/cilindro.h"

namespace cg {

bool Cilindro::intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const {
    const Vec3& O = r.origem;
    const Vec3& D = r.direcao;
    bool achou = false;
    double melhor = tMax;

    // 1) Superfície lateral: (Ox + t Dx)² + (Oz + t Dz)² = 1
    double A = D.x * D.x + D.z * D.z;
    if (A > 1e-12) {
        double B = 2 * (O.x * D.x + O.z * D.z);
        double C = O.x * O.x + O.z * O.z - 1;
        double delta = B * B - 4 * A * C;
        if (delta >= 0) {
            double raiz = std::sqrt(delta);
            double ts[2] = {(-B - raiz) / (2 * A), (-B + raiz) / (2 * A)};
            for (double t : ts) {
                if (t <= tMin || t >= melhor) continue;
                Vec3 p = r.ponto(t);
                if (p.y < 0 || p.y > 1) continue;     // fora da altura
                melhor = t; achou = true;
                a.t = t;
                a.normal = Vec3(p.x, 0, p.z);
                a.u = 0.5 + std::atan2(p.z, p.x) / (2 * PI_CG);
                a.v = p.y;
                break;
            }
        }
    }

    // 2) Tampas: planos y = 0 (normal para baixo) e y = 1 (normal para cima)
    if (std::fabs(D.y) > 1e-12) {
        for (int k = 0; k < 2; k++) {
            double yPlano = (double)k;
            double t = (yPlano - O.y) / D.y;
            if (t <= tMin || t >= melhor) continue;
            Vec3 p = r.ponto(t);
            if (p.x * p.x + p.z * p.z > 1) continue;  // fora do disco
            melhor = t; achou = true;
            a.t = t;
            a.normal = Vec3(0, k == 0 ? -1 : 1, 0);
            a.u = 0.5 + p.x * 0.5;
            a.v = 0.5 + p.z * 0.5;
        }
    }
    return achou;
}

void Cilindro::caixaLocal(Vec3& mn, Vec3& mx) const {
    mn = Vec3(-1, 0, -1);
    mx = Vec3(1, 1, 1);
}

} // namespace cg
