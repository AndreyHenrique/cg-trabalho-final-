#include "1_cenario/transformacoes/ajustes.h"

namespace cg {

const TipoCisalhamento CISALHAMENTOS[6] = {
    {EIXO_X, EIXO_Y}, {EIXO_Y, EIXO_X}, {EIXO_Z, EIXO_X},
    {EIXO_X, EIXO_Z}, {EIXO_Y, EIXO_Z}, {EIXO_Z, EIXO_Y},
};

Mat4 Ajustes::matriz(const Vec3& centro, const Vec3& base) const {
    Vec3 fatores = escalaUniforme ? Vec3(escala.x, escala.x, escala.x) : escala;
    const TipoCisalhamento& c = CISALHAMENTOS[cisalhamento];

    Mat4 S = comPivo(cg::escala(fatores), base);
    Mat4 R = comPivo(rotacaoZ(rotacao.z) * rotacaoY(rotacao.y) * rotacaoX(rotacao.x), centro);
    if (norma(eixo) > 0) R = rotacaoArbitraria(centro, eixo, anguloEixo) * R;
    Mat4 C = comPivo(cg::cisalhamento(c.afetado, c.referencia, anguloCisalhamento), base);
    Mat4 T = cg::translacao(translacao);
    Mat4 E;                                             // identidade = sem espelho
    if (espelhar && norma(normalPlano) > 0) E = espelho(pontoPlano, normalPlano);

    return E * T * C * R * S;
}

} // namespace cg
