// ===========================================================================
//  matriz.h - Matriz 4x4 em coordenadas homogêneas.
//
//  Um ponto  (x, y, z) vira (x, y, z, 1)  -> sofre translação.
//  Um vetor  (x, y, z) vira (x, y, z, 0)  -> NÃO sofre translação.
//
//  Composição: (A * B) aplicada em p = A(B(p)), ou seja, B é aplicada primeiro.
// ===========================================================================
#pragma once

#include "matematica/vetor.h"

namespace cg {

struct Mat4 {
    double m[4][4];   // m[linha][coluna]

    Mat4();                        // começa como identidade
    static Mat4 identidade();

    Mat4 operator*(const Mat4& o) const;

    Vec3 aplicarEmPonto(const Vec3& p) const;    // usa w = 1
    Vec3 aplicarEmVetor(const Vec3& v) const;    // usa w = 0

    Mat4 transposta() const;
    Mat4 inversa() const;                        // inversa geral (cofatores)
    double determinante() const;
};

} // namespace cg
