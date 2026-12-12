#include "matematica/quaternio.h"

namespace cg {

Quaternio Quaternio::deEixoAngulo(const Vec3& eixo, double anguloGraus) {
    double meio = grausParaRadianos(anguloGraus) / 2.0;
    return Quaternio(std::cos(meio), normalizar(eixo) * std::sin(meio));
}

// (s1, v1)(s2, v2) = (s1 s2 - v1·v2,  s1 v2 + s2 v1 + v1 × v2)
Quaternio Quaternio::operator*(const Quaternio& o) const {
    return Quaternio(s * o.s - produtoEscalar(v, o.v),
                     o.v * s + v * o.s + produtoVetorial(v, o.v));
}

double Quaternio::norma() const {
    return std::sqrt(s * s + produtoEscalar(v, v));
}

Vec3 Quaternio::rotacionar(const Vec3& p) const {
    Quaternio pq(0, p);
    Quaternio r = (*this) * pq * conjugado();
    return r.v;
}

// Matriz obtida expandindo q p q* (para q = (w, x, y, z) unitário)
Mat4 Quaternio::paraMatriz() const {
    double w = s, x = v.x, y = v.y, z = v.z;
    Mat4 r;
    r.m[0][0] = 1 - 2 * (y * y + z * z); r.m[0][1] = 2 * (x * y - w * z);     r.m[0][2] = 2 * (x * z + w * y);
    r.m[1][0] = 2 * (x * y + w * z);     r.m[1][1] = 1 - 2 * (x * x + z * z); r.m[1][2] = 2 * (y * z - w * x);
    r.m[2][0] = 2 * (x * z - w * y);     r.m[2][1] = 2 * (y * z + w * x);     r.m[2][2] = 1 - 2 * (x * x + y * y);
    return r;
}

} // namespace cg
