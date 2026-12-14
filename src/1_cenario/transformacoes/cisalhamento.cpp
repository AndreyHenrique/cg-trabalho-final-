// Requisito 1.4.4 - Cisalhamento
#include "1_cenario/transformacoes/transformacoes.h"

namespace cg {

//  Exemplo, x' = x + tg(θ)·y  (afetado = x, referência = y):
//  | 1  tg(θ)  0  0 |
//  | 0    1    0  0 |
//  | 0    0    1  0 |
//  | 0    0    0  1 |
Mat4 cisalhamento(Eixo afetado, Eixo referencia, double graus) {
    Mat4 r;
    if (afetado != referencia)
        r.m[afetado][referencia] = std::tan(grausParaRadianos(graus));
    return r;
}

} // namespace cg
