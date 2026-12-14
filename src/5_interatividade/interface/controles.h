// ===========================================================================
//  controles.h - Os controles do painel (títulos, botões, campos de valor).
//
//  Cada controle ocupa uma linha do painel, de cima para baixo. Quando um
//  valor muda, 'alterou' vira true e a interface refaz a imagem.
// ===========================================================================
#pragma once

#include <string>
#include "raylib.h"

namespace cg {

const ::Color COR_FUNDO    = {22, 24, 30, 255};
const ::Color COR_BORDA    = {78, 84, 98, 255};
const ::Color COR_TEXTO    = {220, 222, 228, 255};
const ::Color COR_SUAVE    = {150, 156, 170, 255};
const ::Color COR_DESTAQUE = {255, 200, 60, 255};
const ::Color COR_OK       = {110, 210, 130, 255};
const ::Color COR_ERRO     = {240, 100, 90, 255};

class Controles {
public:
    ::Font fonte;
    bool alterou = false;           // algum valor mudou neste quadro

    void iniciar();                 // carrega a fonte e as cores
    void iniciarQuadro();           // chame antes de desenhar os controles
    void posicionar(float x, float y, float largura);   // onde começa a próxima linha
    void descerAte(float novoY) { y = novoY; }

    void escrever(const std::string& t, float x, float y, ::Color cor, float tamanho = 17);

    // ---- um controle por linha ----
    void titulo(const std::string& t);
    void texto(const std::string& t, ::Color cor = COR_SUAVE);
    bool botao(const char* rotulo);
    int  botoes(const char* rotulos, int quantos);      // qual foi clicado (-1 = nenhum)
    void marcar(const char* rotulo, bool& valor);

    // Escolha de uma opção; devolve true se mudou.
    // Rótulos separados por ';' na mesma linha e por '\n' entre linhas.
    bool opcoes(const std::string& rotulos, int colunas, int linhas, int& escolhida);
    bool lista(const std::string& itens, int quantos, int& escolhido);

    // Campo de valor:   rótulo   [-] [ número ] [+]   =====o-------
    //   número: clique para digitar (Enter confirma, Tab vai para o próximo,
    //           Esc cancela);  - e +: somam um passo;  barra: anda em passos.
    void campo(const char* rotulo, double& valor, double minimo, double maximo, double passo);

    bool editando() const { return editado != nullptr; }

private:
    float x = 0, y = 0, largura = 0;
    ::Rectangle linha(float altura);

    // campo em que se está digitando (nullptr = nenhum)
    double* editado = nullptr;
    double editadoMin = 0, editadoMax = 0;
    ::Rectangle editadoArea;
    std::string digitado;
    bool substituir = false;        // a próxima tecla apaga o valor antigo
    bool teclaTab = false, focarProximo = false;

    double* arrastado = nullptr;    // barra que está sendo arrastada

    void mudar(double& valor, double novo, double minimo, double maximo);
    void lerTeclado();
    void confirmarEdicao();
};

} // namespace cg
