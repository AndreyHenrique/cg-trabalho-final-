// Requisito 1.5.2 - Luz spot: só ilumina dentro de um cone
#include "1_cenario/luzes/luz.h"

namespace cg {

bool LuzSpot::iluminar(const Vec3& ponto, Iluminacao& saida) const {
    Vec3 l = posicao - ponto;
    saida.distancia = norma(l);
    saida.direcaoParaLuz = l / saida.distancia;

    // ângulo entre o eixo do spot e o vetor (luz -> ponto)
    double cosAngulo = produtoEscalar(normalizar(direcao), -saida.direcaoParaLuz);
    double cosBorda = std::cos(grausParaRadianos(aberturaGraus));
    if (cosAngulo <= cosBorda) return false;            // fora do cone de luz

    // esmaece perto da borda (de 'aberturaGraus*(1-suavidade)' até 'aberturaGraus')
    double cosInterno = std::cos(grausParaRadianos(aberturaGraus * (1.0 - suavidade)));
    double f = 1.0;
    if (cosAngulo < cosInterno) {
        f = (cosAngulo - cosBorda) / (cosInterno - cosBorda);
        f = f * f * (3 - 2 * f);                        // curva suave (smoothstep)
    }
    saida.intensidade = intensidade * f;
    return true;
}

} // namespace cg
