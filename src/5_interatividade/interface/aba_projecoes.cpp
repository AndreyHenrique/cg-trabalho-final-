// Aba Projeções (requisito 3)
#include "5_interatividade/interface/interface.h"
#include "3_projecoes/projecoes.h"

namespace cg {

void Interface::abaProjecoes() {
    ui.titulo("Tipo de projeção");
    int tipo = camera.projecao;
    if (ui.opcoes("Perspectiva;Ortográfica;Oblíqua", 3, 1, tipo)) {
        camera.projecao = (TipoProjecao)tipo;
        ui.alterou = true;
    }

    if (camera.projecao == OBLIQUA) {
        int qual = ui.botoes("Cavaleira (fator 1);Cabinet (fator 0.5)", 2);
        if (qual >= 0) { camera.obliquaFator = qual == 0 ? 1 : 0.5; ui.alterou = true; }
        ui.campo("Fator", camera.obliquaFator, 0, 1, 0.05);
        ui.campo("Ângulo (graus)", camera.obliquaAngulo, 0, 360, 5);
    }

    ui.titulo("Campo de visão");
    int z = ui.botoes("Zoom out (aumentar);Zoom in (diminuir)", 2);
    if (z >= 0) { zoom(camera, z == 0 ? 1.25 : 0.8); ui.alterou = true; }
    ui.texto("A roda do mouse sobre a imagem também faz zoom.");

    ui.titulo("Pontos de fuga (perspectiva)");
    int p = ui.botoes("1 ponto;2 pontos;3 pontos", 3);
    if (p == 0) usarCamera(cameraUmPontoDeFuga());
    if (p == 1) usarCamera(cameraDoisPontosDeFuga());
    if (p == 2) usarCamera(cameraTresPontosDeFuga());
}

} // namespace cg
