// ===========================================================================
//  interface.h - Janela do programa (raylib + raygui).
//
//  À esquerda: a imagem gerada pelo ray caster (clique para fazer o PICK).
//  À direita: abas para mexer na cena ao vivo:
//    Objeto   - transformações do objeto selecionado e troca de material
//    Câmera   - eye, at, up, d, janela (xmin..ymax), zoom
//    Projeção - perspectiva / ortográfica / oblíqua e pontos de fuga
//    Luzes    - liga/desliga e ajusta cada fonte de luz
//    Cena     - sombras, antisserrilhamento, salvar PNG, ajuda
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
    // ---- estado principal ----
    Cena cena;
    Camera camera;
    Renderizador render;
    ::Texture2D texturaTela;
    std::vector<::Color> pixelsTela;
    ::Font fonte;
    bool fontePropria = false;

    int selecionado = -1;   // índice do objeto escolhido pelo pick
    int aba = 0;
    bool alterou = false;   // algo mudou neste quadro -> renderizar de novo

    // ---- parâmetros da aba Objeto ----
    int tipoTransf = 0;
    float trans[3] = {1, 0, 0};
    int eixoRotacao = 1;
    float anguloRotacao = 45;
    float eixoArbitrario[3] = {1, 1, 0};
    int metodoArbitrario = 1;           // 0 = mudança de base, 1 = quatérnio
    float escalaXYZ[3] = {1.5f, 1.5f, 1.5f};
    bool escalaUniforme = true;
    int tipoCisalhamento = 0;
    float anguloCisalhamento = 20;
    float planoPonto[3] = {10, 0, 10};
    float planoNormal[3] = {1, 0, 0};
    bool temUltimaMatriz = false;
    Mat4 ultimaMatriz;
    std::string nomeUltimaMatriz;

    // ---- luzes: intensidade original de cada luz e multiplicador ----
    std::vector<Vec3> corOriginalLuz;
    std::vector<float> forcaLuz;

    std::string mensagem;
    double tempoMensagem = 0;
    std::string nomesMateriais;

    // ---- partes do quadro ----
    void tratarEntrada();
    void atualizarImagem();
    void desenharPainel();
    void abaObjeto();
    void abaCamera();
    void abaProjecao();
    void abaLuzes();
    void abaCena();

    void aplicarTransformacao();
    void restaurarCena();
    void salvarImagem();
    void avisar(const std::string& texto);

    // ---- auxiliares de layout ----
    float px = 0, py = 0, pw = 0;       // cursor do painel
    ::Rectangle linha(float altura = 26);
    void titulo(const char* texto);
    void texto(const char* texto, ::Color cor);
    void slider(const char* rotulo, double& valor, float minimo, float maximo);
    void slider(const char* rotulo, float& valor, float minimo, float maximo);
    bool checkbox(const char* rotulo, bool& valor);
};

} // namespace cg
