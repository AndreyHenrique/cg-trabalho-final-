#include "1_cenario/objetos/cone.h"

namespace cg {

bool Cone::intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const {
    const Vec3& O = r.origem;
    const Vec3& D = r.direcao;
    bool achou = false;
    double melhor = tMax;

    // 1) Lateral: (Ox + t Dx)² + (Oz + t Dz)² = (h - t Dy)²,  com h = 1 - Oy
    double h = 1.0 - O.y;
    double A = D.x * D.x + D.z * D.z - D.y * D.y;
    double B = 2 * (O.x * D.x + O.z * D.z + h * D.y);
    double C = O.x * O.x + O.z * O.z - h * h;

    double ts[2];
    int n = 0;
    if (std::fabs(A) > 1e-12) {
        double delta = B * B - 4 * A * C;
        if (delta >= 0) {
            double raiz = std::sqrt(delta);
            double t1 = (-B - raiz) / (2 * A), t2 = (-B + raiz) / (2 * A);
            ts[0] = std::fmin(t1, t2);
            ts[1] = std::fmax(t1, t2);
            n = 2;
        }
    } else if (std::fabs(B) > 1e-12) {   // raio paralelo à geratriz: equação linear
        ts[0] = -C / B;
        n = 1;
    }
    for (int i = 0; i < n; i++) {
        double t = ts[i];
        if (t <= tMin || t >= melhor) continue;
        Vec3 p = r.ponto(t);
        if (p.y < 0 || p.y > 1) continue;    // descarta a "folha" de cima do cone duplo
        melhor = t; achou = true;
        a.t = t;
        a.normal = Vec3(p.x, 1.0 - p.y, p.z);   // gradiente de x² + z² - (1-y)²
        a.u = 0.5 + std::atan2(p.z, p.x) / (2 * PI_CG);
        a.v = p.y;
        break;
    }

    // 2) Base: disco em y = 0
    if (std::fabs(D.y) > 1e-12) {
        double t = -O.y / D.y;
        if (t > tMin && t < melhor) {
            Vec3 p = r.ponto(t);
            if (p.x * p.x + p.z * p.z <= 1) {
                achou = true;
                a.t = t;
                a.normal = Vec3(0, -1, 0);
                a.u = 0.5 + p.x * 0.5;
                a.v = 0.5 + p.z * 0.5;
            }
        }
    }
    return achou;
}

void Cone::caixaLocal(Vec3& mn, Vec3& mx) const {
    mn = Vec3(-1, 0, -1);
    mx = Vec3(1, 1, 1);
}

} // namespace cg
