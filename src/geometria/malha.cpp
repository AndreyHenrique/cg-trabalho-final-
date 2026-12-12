#include "geometria/malha.h"

namespace cg {

void Malha::adicionarTriangulo(const Triangulo& t) {
    triangulos.push_back(t);
    cxMin = minimo(cxMin, minimo(t.a, minimo(t.b, t.c)));
    cxMax = maximo(cxMax, maximo(t.a, maximo(t.b, t.c)));
}

// Adiciona o quadrilátero p0 p1 p2 p3 (sentido anti-horário visto de fora)
// como dois triângulos, com as coordenadas de textura dadas.
static void adicionarQuad(Malha& m, Vec3 p0, Vec3 p1, Vec3 p2, Vec3 p3,
                          double u0, double v0, double u1, double v1,
                          double u2, double v2, double u3, double v3) {
    Triangulo t1; t1.a = p0; t1.b = p1; t1.c = p2;
    t1.ua = u0; t1.va = v0; t1.ub = u1; t1.vb = v1; t1.uc = u2; t1.vc = v2;
    Triangulo t2; t2.a = p0; t2.b = p2; t2.c = p3;
    t2.ua = u0; t2.va = v0; t2.ub = u2; t2.vb = v2; t2.uc = u3; t2.vc = v3;
    m.adicionarTriangulo(t1);
    m.adicionarTriangulo(t2);
}

void Malha::adicionarCaixa(const Vec3& mn, const Vec3& mx, double s) {
    // os 8 vértices
    Vec3 v000(mn.x, mn.y, mn.z), v100(mx.x, mn.y, mn.z), v110(mx.x, mx.y, mn.z), v010(mn.x, mx.y, mn.z);
    Vec3 v001(mn.x, mn.y, mx.z), v101(mx.x, mn.y, mx.z), v111(mx.x, mx.y, mx.z), v011(mn.x, mx.y, mx.z);

    // u e v de cada vértice, por face (coordenadas relativas ao canto mínimo / s)
    auto U = [&](double x) { return (x - mn.x) / s; };
    auto W = [&](double z) { return (z - mn.z) / s; };
    auto V = [&](double y) { return (mx.y - y) / s; };

    // topo (y = max): u = x, v = z  -> a imagem é "deitada" sobre a face de cima
    adicionarQuad(*this, v010, v011, v111, v110,
                  U(mn.x), W(mn.z), U(mn.x), W(mx.z), U(mx.x), W(mx.z), U(mx.x), W(mn.z));
    // base (y = min)
    adicionarQuad(*this, v000, v100, v101, v001,
                  U(mn.x), W(mn.z), U(mx.x), W(mn.z), U(mx.x), W(mx.z), U(mn.x), W(mx.z));
    // frente (z = max)
    adicionarQuad(*this, v001, v101, v111, v011,
                  U(mn.x), V(mn.y), U(mx.x), V(mn.y), U(mx.x), V(mx.y), U(mn.x), V(mx.y));
    // trás (z = min)
    adicionarQuad(*this, v100, v000, v010, v110,
                  U(mx.x), V(mn.y), U(mn.x), V(mn.y), U(mn.x), V(mx.y), U(mx.x), V(mx.y));
    // direita (x = max)
    adicionarQuad(*this, v101, v100, v110, v111,
                  W(mx.z), V(mn.y), W(mn.z), V(mn.y), W(mn.z), V(mx.y), W(mx.z), V(mx.y));
    // esquerda (x = min)
    adicionarQuad(*this, v000, v001, v011, v010,
                  W(mn.z), V(mn.y), W(mx.z), V(mn.y), W(mx.z), V(mx.y), W(mn.z), V(mx.y));
}

// Teste rápido "raio x caixa" (método das placas / slabs) para descartar a malha toda
bool Malha::raioTocaCaixa(const Raio& r, double tMax) const {
    double t0 = 0, t1 = tMax;
    for (int i = 0; i < 3; i++) {
        double o = r.origem[i], d = r.direcao[i];
        double lo = cxMin[i], hi = cxMax[i];
        if (std::fabs(d) < 1e-14) {
            if (o < lo || o > hi) return false;
            continue;
        }
        double ta = (lo - o) / d, tb = (hi - o) / d;
        if (ta > tb) { double tmp = ta; ta = tb; tb = tmp; }
        t0 = std::fmax(t0, ta);
        t1 = std::fmin(t1, tb);
        if (t0 > t1) return false;
    }
    return true;
}

// Interseção raio-triângulo de Möller-Trumbore:
//   O + tD = (1-β-γ)A + βB + γC
bool Malha::intersectar(const Raio& r, double tMin, double tMax, AcertoLocal& a) const {
    if (triangulos.empty() || !raioTocaCaixa(r, tMax)) return false;

    bool achou = false;
    double melhor = tMax;
    for (const Triangulo& tri : triangulos) {
        Vec3 e1 = tri.b - tri.a;
        Vec3 e2 = tri.c - tri.a;
        Vec3 p = produtoVetorial(r.direcao, e2);
        double det = produtoEscalar(e1, p);
        if (std::fabs(det) < 1e-14) continue;      // raio paralelo ao triângulo
        double inv = 1.0 / det;
        Vec3 s = r.origem - tri.a;
        double beta = produtoEscalar(s, p) * inv;
        if (beta < 0 || beta > 1) continue;
        Vec3 q = produtoVetorial(s, e1);
        double gama = produtoEscalar(r.direcao, q) * inv;
        if (gama < 0 || beta + gama > 1) continue;
        double t = produtoEscalar(e2, q) * inv;
        if (t <= tMin || t >= melhor) continue;

        melhor = t; achou = true;
        double alfa = 1 - beta - gama;
        a.t = t;
        a.normal = produtoVetorial(e1, e2);
        a.u = alfa * tri.ua + beta * tri.ub + gama * tri.uc;
        a.v = alfa * tri.va + beta * tri.vb + gama * tri.vc;
    }
    return achou;
}

void Malha::caixaLocal(Vec3& mn, Vec3& mx) const {
    mn = cxMin;
    mx = cxMax;
}

} // namespace cg
