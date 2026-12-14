// Aba Câmera (requisito 2)
#include "5_interatividade/interface/interface.h"

namespace cg {

void Interface::abaCamera() {
    ui.titulo("Posição da câmera (Eye)");
    ui.campo("Eye x", camera.eye.x, -10, 40, 0.5);
    ui.campo("Eye y", camera.eye.y, -10, 40, 0.5);
    ui.campo("Eye z", camera.eye.z, -10, 40, 0.5);

    ui.titulo("Direcionamento de visada (At)");
    ui.campo("At x", camera.at.x, -10, 40, 0.5);
    ui.campo("At y", camera.at.y, -10, 40, 0.5);
    ui.campo("At z", camera.at.z, -10, 40, 0.5);

    ui.titulo("Orientação da câmera (Up)");
    ui.marcar("Câmera em pé: Up = Eye + (0, 1, 0)", cameraEmPe);
    if (cameraEmPe) {
        ui.texto(TextFormat("Up = (%.2f, %.2f, %.2f).  Desmarque para escolher outro ponto.",
                            camera.up.x, camera.up.y, camera.up.z));
    } else {
        ui.campo("Up x", camera.up.x, -10, 41, 0.5);
        ui.campo("Up y", camera.up.y, -10, 41, 0.5);
        ui.campo("Up z", camera.up.z, -10, 41, 0.5);
    }

    ui.titulo("Distância focal");
    ui.campo("d", camera.d, 0.2, 8, 0.1);

    ui.titulo("Campo de visão (janela)");
    ui.campo("xmin", camera.xmin, -4, -0.05, 0.05);
    ui.campo("xmax", camera.xmax, 0.05, 4, 0.05);
    ui.campo("ymin", camera.ymin, -4, -0.05, 0.05);
    ui.campo("ymax", camera.ymax, 0.05, 4, 0.05);
}

} // namespace cg
