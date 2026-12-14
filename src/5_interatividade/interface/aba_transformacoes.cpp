// Aba Transformar - Transformações do objeto selecionado (requisito 1.4)
//
// Os campos mostram os valores atuais do objeto (Objeto::ajustes). Mudar um
// campo muda o objeto na hora; restaurar volta todos para o valor neutro.
#include "5_interatividade/interface/interface.h"

namespace cg {

void Interface::abaTransformacoes() {
    if (selecionado < 0) {
        ui.titulo("Nenhum objeto selecionado");
        ui.texto("Clique em um objeto da imagem.", COR_TEXTO);
        return;
    }
    Objeto& o = *cena.objetos[selecionado];
    Ajustes& a = o.ajustes;

    ui.titulo("Objeto: " + o.nome);
    ui.opcoes("Translação;Rotação;Escala;Cisalham.;Espelho", 5, 1, transformacao);

    switch (transformacao) {
    case 0:     // 1.4.1 Translação
        ui.campo("dx", a.translacao.x, -20, 20, 0.5);
        ui.campo("dy", a.translacao.y, -20, 20, 0.5);
        ui.campo("dz", a.translacao.z, -20, 20, 0.5);
        ui.texto("Teclado: setas, PageUp e PageDown também movem o objeto.");
        break;

    case 1:     // 1.4.2 Rotação
        ui.titulo("Em torno dos eixos x, y e z (graus)");
        ui.campo("Ângulo em x", a.rotacao.x, -180, 180, 5);
        ui.campo("Ângulo em y", a.rotacao.y, -180, 180, 5);
        ui.campo("Ângulo em z", a.rotacao.z, -180, 180, 5);
        ui.titulo("Em torno de um eixo arbitrário");
        ui.campo("Ângulo (graus)", a.anguloEixo, -180, 180, 5);
        ui.campo("Eixo x", a.eixo.x, -1, 1, 0.1);
        ui.campo("Eixo y", a.eixo.y, -1, 1, 0.1);
        ui.campo("Eixo z", a.eixo.z, -1, 1, 0.1);
        if (norma(a.eixo) == 0) ui.texto("O eixo não pode ser (0, 0, 0).", COR_ERRO);
        break;

    case 2: {   // 1.4.3 Escala
        bool antes = a.escalaUniforme;
        ui.marcar("Uniforme: mesmo fator em x, y e z", a.escalaUniforme);
        // ao separar os fatores, todos partem do tamanho atual
        if (antes && !a.escalaUniforme) a.escala = Vec3(a.escala.x, a.escala.x, a.escala.x);
        if (a.escalaUniforme) {
            ui.campo("sx = sy = sz", a.escala.x, 0.1, 3, 0.1);
        } else {
            ui.campo("sx", a.escala.x, 0.1, 3, 0.1);
            ui.campo("sy", a.escala.y, 0.1, 3, 0.1);
            ui.campo("sz", a.escala.z, 0.1, 3, 0.1);
        }
        break;
    }

    case 3:     // 1.4.4 Cisalhamento, na mesma ordem de CISALHAMENTOS (ajustes.cpp)
        if (ui.opcoes("x += tg(θ)·y;y += tg(θ)·x;z += tg(θ)·x\nx += tg(θ)·z;y += tg(θ)·z;z += tg(θ)·y",
                      3, 2, a.cisalhamento))
            ui.alterou = true;
        ui.campo("Ângulo θ (graus)", a.anguloCisalhamento, -60, 60, 5);
        break;

    case 4:     // 1.4.5 Espelho em relação a um plano arbitrário
        ui.marcar("Espelhar em relação ao plano", a.espelhar);
        ui.campo("Ponto do plano x", a.pontoPlano.x, 0, 20, 0.5);
        ui.campo("Ponto do plano y", a.pontoPlano.y, 0, 20, 0.5);
        ui.campo("Ponto do plano z", a.pontoPlano.z, 0, 20, 0.5);
        ui.campo("Normal x", a.normalPlano.x, -1, 1, 0.1);
        ui.campo("Normal y", a.normalPlano.y, -1, 1, 0.1);
        ui.campo("Normal z", a.normalPlano.z, -1, 1, 0.1);
        if (norma(a.normalPlano) == 0) ui.texto("A normal não pode ser (0, 0, 0).", COR_ERRO);
        break;
    }

    // altura fixa, para o botão não mudar de lugar entre uma transformação e outra
    ui.descerAte(400);
    if (ui.botao("Restaurar objeto")) { a = Ajustes(); ui.alterou = true; }
}

} // namespace cg
