// ===========================================================================
//  quaternio.h - Quatérnio q = (s, v) = s + v.x i + v.y j + v.z k
//
//  Rotação de um ângulo θ em torno do eixo unitário u:
//      q = ( cos(θ/2),  sen(θ/2) * u )
//      p' = q * p * q⁻¹     (p é o ponto escrito como quatérnio (0, p))
//  Para q unitário, q⁻¹ = conjugado(q) = (s, -v).
// ===========================================================================
#pragma once

#include "matematica/vetor.h"
#include "matematica/matriz.h"

namespace cg {

struct Quaternio {
    double s = 1;   // parte escalar
    Vec3 v;         // parte vetorial

    Quaternio() {}
    Quaternio(double s_, const Vec3& v_) : s(s_), v(v_) {}

    // Quatérnio de rotação: ângulo em graus, eixo qualquer (é normalizado aqui)
    static Quaternio deEixoAngulo(const Vec3& eixo, double anguloGraus);

    Quaternio operator*(const Quaternio& o) const;   // produto de Hamilton
    Quaternio conjugado() const { return Quaternio(s, -v); }
    double norma() const;

    Vec3 rotacionar(const Vec3& p) const;            // q p q*
    Mat4 paraMatriz() const;                         // matriz de rotação 4x4 equivalente
};

} // namespace cg
