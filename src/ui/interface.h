// ===========================================================================
//  interface.h - Janela do programa (raylib + raygui).
//
//  À esquerda: a imagem gerada pelo ray caster (clique para fazer o PICK).
//  À direita: abas Objeto, Câmera, Projeção, Luzes e Cena.
//
//  A raylib aqui só mostra a imagem e lê mouse/teclado: TODA a imagem 3D é
//  calculada pelo nosso ray caster (src/render).
// ===========================================================================
#pragma once

#include <string>
#include <vector>
#include "raylib.h"
#include "cena/cena.h"
#include "camera/camera.h"
#include "render/renderizador.h"

namespace cg {

class Aplicacao {
public:
    Aplicacao();
    void iniciar();
    void quadro();          // atualiza e desenha um quadro
    void finalizar();

private:
    Cena cena;
    Camera camera;
    Renderizador render;
    ::Texture2D texturaTela;
    std::vector<::Color> pixelsTela;
    ::Font fonte;

    int selecionado = -1;   // índice do objeto escolhido pelo pick (-1 = nenhum)
    int aba = 0;
    bool alterou = false;   // algo mudou neste quadro -> renderizar de novo
    std::string mensagem;   // aviso mostrado embaixo da imagem
    std::string nomesMateriais;

    // parâmetros da aba Objeto
    int tipoTransf = 0;
    float trans[3] = {1, 0, 0};
    int eixoRotacao = 1;                // 0, 1, 2 = x, y, z;  3 = arbitrário
    float anguloRotacao = 45;
    float eixoArbitrario[3] = {1, 1, 0};
    float fatorEscala[3] = {1.5f, 1.5f, 1.5f};
    int tipoCisalhamento = 0;
    float anguloCisalhamento = 20;
    float planoPonto[3] = {10, 0, 10};
    float planoNormal[3] = {1, 0, 0};
    Mat4 ultimaMatriz;                  // última transformação aplicada

    void restaurarCena();
    void tratarEntrada();
    void atualizarImagem();
    void salvarImagem();
    void transformarSelecionado(const Mat4& M);
    void aplicarTransformacao();

    void abaObjeto();
    void abaCamera();
    void abaProjecao();
    void abaLuzes();
    void abaCena();

    // auxiliares de layout: cada um ocupa uma linha do painel
    float py = 0;                       // altura da próxima linha
    ::Rectangle linha(float altura = 26);
    void titulo(const char* t);
    void texto(const char* t, ::Color cor);
    bool botao(const char* rotulo);
    void slider(const char* rotulo, float& valor, float minimo, float maximo);
    void slider(const char* rotulo, double& valor, float minimo, float maximo);
    void checkbox(const char* rotulo, bool& valor);
    void opcoes(const char* rotulos, int quantas, int& valor);
};

} // namespace cg
