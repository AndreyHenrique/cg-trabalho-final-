// Requisito 1.5.3 - Luz direcional: raios paralelos, fonte "no infinito"
#include "1_cenario/luzes/luz.h"

namespace cg {

bool LuzDirecional::iluminar(const Vec3&, Iluminacao& saida) const {
    saida.direcaoParaLuz = -normalizar(direcao);
    saida.distancia = 1e30;
    saida.intensidade = intensidade;
    return true;
}

} // namespace cg
