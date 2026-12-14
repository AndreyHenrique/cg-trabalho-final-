// ===========================================================================
//  ajustes.h - Os valores das transformações de UM objeto (requisito 1.4).
//
//  São exatamente os números que aparecem na aba Transformações. A matriz do
//  objeto é sempre recalculada a partir deles, nesta ordem:
//
//      M = Espelho · Translação · Cisalhamento · Rotação · Escala
//
//  Por isso os valores da interface e o objeto nunca ficam diferentes:
//  restaurar o objeto é só voltar aos valores neutros (Ajustes()).
// ===========================================================================
#pragma once

#include "1_cenario/transformacoes/transformacoes.h"

namespace cg {

struct Ajustes {
    Vec3 translacao;                        // 1.4.1

    Vec3 rotacao;                           // 1.4.2: graus em torno de x, y e z
    Vec3 eixo = Vec3(1, 1, 0);              // 1.4.2: direção do eixo arbitrário
    double anguloEixo = 0;                  //        graus em torno dele

    Vec3 escala = Vec3(1, 1, 1);            // 1.4.3
    bool escalaUniforme = true;             //        usa escala.x nos três eixos

    int cisalhamento = 0;                   // 1.4.4: índice em CISALHAMENTOS
    double anguloCisalhamento = 0;

    bool espelhar = false;                  // 1.4.5
    Vec3 pontoPlano = Vec3(10, 0, 10);
    Vec3 normalPlano = Vec3(1, 0, 0);

    // 'centro' é o ponto fixo da rotação; 'base' (centro da base) é o ponto
    // fixo da escala e do cisalhamento, para o objeto não afundar na mesa.
    Mat4 matriz(const Vec3& centro, const Vec3& base) const;
};

// Os 6 cisalhamentos possíveis: 'afetado' += tg(θ) · 'referencia'
struct TipoCisalhamento { Eixo afetado, referencia; };
extern const TipoCisalhamento CISALHAMENTOS[6];

} // namespace cg
