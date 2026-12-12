// ===========================================================================
//  vetor.h - Vetor 3D (pontos, direções e cores RGB).
//
//  O mesmo tipo Vec3 é usado para:
//    - pontos      (x, y, z) no mundo
//    - direções    (normais, raios, eixos)
//    - cores       (r, g, b) com valores de 0 a 1
// ===========================================================================
#pragma once

#include <cmath>

namespace cg {

constexpr double PI_CG = 3.14159265358979323846;

inline double grausParaRadianos(double graus) { return graus * PI_CG / 180.0; }
inline double radianosParaGraus(double rad)   { return rad * 180.0 / PI_CG; }

struct Vec3 {
    double x = 0, y = 0, z = 0;

    Vec3() {}
    Vec3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator-() const              { return Vec3(-x, -y, -z); }
    Vec3 operator*(double s) const      { return Vec3(x * s, y * s, z * s); }
    Vec3 operator/(double s) const      { return Vec3(x / s, y / s, z / s); }

    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    Vec3& operator*=(double s)      { x *= s; y *= s; z *= s; return *this; }

    double operator[](int i) const { return i == 0 ? x : (i == 1 ? y : z); }
};

inline Vec3 operator*(double s, const Vec3& v) { return v * s; }

// Produto escalar: a·b = |a||b|cos(ângulo)
inline double produtoEscalar(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Produto vetorial: vetor perpendicular a a e b (regra da mão direita)
inline Vec3 produtoVetorial(const Vec3& a, const Vec3& b) {
    return Vec3(a.y * b.z - a.z * b.y,
                a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x);
}

inline double norma(const Vec3& v) { return std::sqrt(produtoEscalar(v, v)); }

inline Vec3 normalizar(const Vec3& v) {
    double n = norma(v);
    return n > 0 ? v / n : v;
}

// Multiplicação componente a componente (usada com cores: luz * material)
inline Vec3 multiplicarCor(const Vec3& a, const Vec3& b) {
    return Vec3(a.x * b.x, a.y * b.y, a.z * b.z);
}

// Reflete o vetor l em relação à normal n:  r = 2(n·l)n - l
inline Vec3 refletir(const Vec3& l, const Vec3& n) {
    return n * (2.0 * produtoEscalar(n, l)) - l;
}

inline Vec3 minimo(const Vec3& a, const Vec3& b) {
    return Vec3(std::fmin(a.x, b.x), std::fmin(a.y, b.y), std::fmin(a.z, b.z));
}
inline Vec3 maximo(const Vec3& a, const Vec3& b) {
    return Vec3(std::fmax(a.x, b.x), std::fmax(a.y, b.y), std::fmax(a.z, b.z));
}

// Interpolação linear: t=0 -> a, t=1 -> b
inline Vec3 misturar(const Vec3& a, const Vec3& b, double t) { return a * (1.0 - t) + b * t; }

} // namespace cg
