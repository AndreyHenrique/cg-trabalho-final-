#include "5_interatividade/pick.h"
#include "3_projecoes/projecoes.h"

namespace cg {

// Lança o raio do pixel clicado: o primeiro objeto atingido é o escolhido
int pick(const Cena& cena, const Camera& camera, double px, double py, int largura, int altura) {
    Acerto a;
    return cena.intersectar(gerarRaio(camera, px, py, largura, altura), 1e30, a) ? a.indiceObjeto : -1;
}

} // namespace cg
