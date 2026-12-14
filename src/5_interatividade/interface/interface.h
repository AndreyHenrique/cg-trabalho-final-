// ===========================================================================
//  interface.h - Janela do programa (requisito 5.2).
//
//  À esquerda: a imagem gerada pelo ray caster (clique nela para o PICK).
//  À direita: uma aba para cada grupo de requisitos, cada uma no seu arquivo:
//
//    aba_cenario.cpp         1.1 a 1.3  objetos e materiais
//    aba_transformacoes.cpp  1.4        translação, rotação, escala, ...
//    aba_luzes.cpp           1.5 e 4    luzes e sombra
//    aba_camera.cpp          2          eye, at, up, d e janela
//    aba_projecoes.cpp       3          perspectiva, ortográfica e oblíqua
//
//  A raylib só mostra a imagem pronta e lê mouse/teclado.
// ===========================================================================
#pragma once

#include <string>
#include <vector>
#include "raylib.h"
#include "1_cenario/cena.h"
#include "2_camera/camera.h"
#include "5_interatividade/interface/controles.h"
#include "6_ray_casting/renderizador.h"

namespace cg {

class Interface {
public:
    Interface();
    ~Interface();
    void quadro();                  // lê a entrada, desenha e avança o render

private:
    Cena cena;
    Camera camera;
    Renderizador render;
    Controles ui;

    ::Texture2D texturaTela;        // mostra na janela a imagem do ray caster
    std::vector<::Color> pixelsTela;

    int aba = 0;
    int transformacao = 0;          // qual transformação está aberta na aba Transformar
    int selecionado = -1;           // objeto escolhido pelo pick (-1 = nenhum)
    bool cameraEmPe = true;         // Up acompanha o Eye: Up = Eye + (0, 1, 0)
    bool salvarPendente = false;    // salvar assim que a imagem ficar pronta
    std::string mensagem;

    void restaurarTudo();
    void usarCamera(const Camera& nova);
    void selecionar(int indice);

    void tratarEntrada();
    void desenharRodape();
    void montarPixels(bool comContorno);
    void salvarImagem();

    void abaCenario();
    void abaTransformacoes();
    void abaLuzes();
    void abaCamera();
    void abaProjecoes();
};

} // namespace cg
