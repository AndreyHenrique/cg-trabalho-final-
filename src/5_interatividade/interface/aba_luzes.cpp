// Aba Luzes - Fontes luminosas (requisito 1.5) e sombra (requisito 4)
#include "5_interatividade/interface/interface.h"

namespace cg {

void Interface::abaLuzes() {
    ui.titulo("Pontual");
    ui.marcar("Ligada", cena.pontual.ligada);
    ui.campo("Posição x", cena.pontual.posicao.x, 0, 30, 0.5);
    ui.campo("Posição y", cena.pontual.posicao.y, 0, 30, 0.5);
    ui.campo("Posição z", cena.pontual.posicao.z, 0, 30, 0.5);

    ui.titulo("Spot");
    ui.marcar("Ligada", cena.spot.ligada);
    ui.campo("Abertura (graus)", cena.spot.aberturaGraus, 5, 85, 5);
    ui.campo("Direção x", cena.spot.direcao.x, -1, 1, 0.1);
    ui.campo("Direção y", cena.spot.direcao.y, -1, 1, 0.1);
    ui.campo("Direção z", cena.spot.direcao.z, -1, 1, 0.1);

    ui.titulo("Direcional");
    ui.marcar("Ligada", cena.direcional.ligada);
    ui.campo("Direção x", cena.direcional.direcao.x, -1, 1, 0.1);
    ui.campo("Direção y", cena.direcional.direcao.y, -1, 1, 0.1);
    ui.campo("Direção z", cena.direcional.direcao.z, -1, 1, 0.1);

    ui.titulo("Ambiente");
    ui.marcar("Ligada", cena.ambiente.ligada);

    ui.titulo("Sombra");
    ui.marcar("Ligada", cena.sombras);
}

} // namespace cg
