// Requisito 1.5.1 - Luz pontual: brilha igualmente em todas as direções
#include "1_cenario/luzes/luz.h"

namespace cg {

bool LuzPontual::iluminar(const Vec3& ponto, Iluminacao& saida) const {
    Vec3 l = posicao - ponto;
    saida.distancia = norma(l);
    saida.direcaoParaLuz = l / saida.distancia;
    saida.intensidade = intensidade;
    return true;
}

} // namespace cg
