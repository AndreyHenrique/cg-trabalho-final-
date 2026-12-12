#include "luzes/luz.h"

namespace cg {

bool LuzPontual::iluminar(const Vec3& ponto, Iluminacao& saida) const {
    Vec3 l = posicao - ponto;
    saida.distancia = norma(l);
    saida.direcaoParaLuz = l / saida.distancia;
    saida.intensidade = intensidade;
    return true;
}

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

bool LuzDirecional::iluminar(const Vec3&, Iluminacao& saida) const {
    saida.direcaoParaLuz = -normalizar(direcao);
    saida.distancia = 1e30;
    saida.intensidade = intensidade;
    return true;
}

} // namespace cg
