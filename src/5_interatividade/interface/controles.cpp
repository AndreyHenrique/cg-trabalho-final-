#include "5_interatividade/interface/controles.h"

#include <cmath>
#include <cstdlib>
#include <vector>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

namespace cg {

static const float ESPACO = 4;          // entre um controle e outro
static const float ALTURA_BOTAO = 28;
static const float ENTRELETRAS = 0.5f;

void Controles::iniciar() {
    // fonte com acentos (se o arquivo não existir, a raylib usa a fonte padrão)
    std::vector<int> codigos;
    for (int c = 32; c < 256; c++) codigos.push_back(c);
    codigos.push_back(0x03B8);          // θ
    fonte = LoadFontEx("C:/Windows/Fonts/segoeui.ttf", 18, codigos.data(), (int)codigos.size());
    SetTextureFilter(fonte.texture, TEXTURE_FILTER_BILINEAR);
    GuiSetFont(fonte);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 17);
    GuiSetStyle(TOGGLE, GROUP_PADDING, (int)ESPACO);

    GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, ColorToInt(COR_BORDA));
    GuiSetStyle(DEFAULT, BASE_COLOR_NORMAL, ColorToInt(::Color{42, 46, 56, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, ColorToInt(COR_TEXTO));
    GuiSetStyle(DEFAULT, BORDER_COLOR_FOCUSED, ColorToInt(::Color{130, 160, 220, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_FOCUSED, ColorToInt(::Color{58, 66, 84, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, ColorToInt(WHITE));
    GuiSetStyle(DEFAULT, BORDER_COLOR_PRESSED, ColorToInt(::Color{160, 185, 240, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_PRESSED, ColorToInt(::Color{70, 100, 170, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, ColorToInt(WHITE));
}

void Controles::iniciarQuadro() {
    alterou = false;
    focarProximo = false;
    teclaTab = IsKeyPressed(KEY_TAB);

    if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        arrastado = nullptr;
        // destrava só no quadro seguinte ao de soltar o mouse, para o "soltar"
        // da barra não clicar em um botão que esteja embaixo dela
        if (!IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) GuiUnlock();
    }
    // clicar fora do campo confirma o que foi digitado
    if (editando() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        !CheckCollisionPointRec(GetMousePosition(), editadoArea))
        confirmarEdicao();
}

void Controles::posicionar(float novoX, float novoY, float novaLargura) {
    x = novoX;
    y = novoY;
    largura = novaLargura;
}

::Rectangle Controles::linha(float altura) {
    ::Rectangle r = {x, y, largura, altura};
    y += altura + ESPACO;
    return r;
}

// ===========================================================================
//  Controles simples
// ===========================================================================
void Controles::escrever(const std::string& t, float px, float py, ::Color cor, float tamanho) {
    DrawTextEx(fonte, t.c_str(), ::Vector2{px, py}, tamanho, ENTRELETRAS, cor);
}

void Controles::titulo(const std::string& t) {
    y += 6;
    ::Rectangle r = linha(22);
    escrever(t, r.x, r.y, COR_DESTAQUE, 18);
}

void Controles::texto(const std::string& t, ::Color cor) {
    ::Rectangle r = linha(18);
    escrever(t, r.x, r.y, cor);
}

bool Controles::botao(const char* rotulo) { return GuiButton(linha(ALTURA_BOTAO), rotulo); }

int Controles::botoes(const char* rotulos, int quantos) {
    ::Rectangle r = linha(ALTURA_BOTAO);
    r.width = (r.width - ESPACO * (quantos - 1)) / quantos;
    int n = 0, clicado = -1;
    const char** textos = TextSplit(rotulos, ';', &n);
    for (int i = 0; i < n; i++, r.x += r.width + ESPACO)
        if (GuiButton(r, textos[i])) clicado = i;
    return clicado;
}

void Controles::marcar(const char* rotulo, bool& valor) {
    ::Rectangle r = linha(22);
    bool novo = GuiCheckBox(::Rectangle{r.x, r.y + 2, 18, 18}, rotulo, valor);
    if (novo != valor) { valor = novo; alterou = true; }
}

bool Controles::opcoes(const std::string& rotulos, int colunas, int linhas, int& escolhida) {
    ::Rectangle r = linha(ALTURA_BOTAO * linhas + ESPACO * (linhas - 1));
    r.width = (r.width - ESPACO * (colunas - 1)) / colunas;
    r.height = ALTURA_BOTAO;
    int antes = escolhida;
    escolhida = GuiToggleGroup(r, rotulos.c_str(), antes);
    return escolhida != antes;
}

bool Controles::lista(const std::string& itens, int quantos, int& escolhido) {
    GuiSetStyle(TOGGLE, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
    GuiSetStyle(TOGGLE, TEXT_PADDING, 10);
    bool mudou = opcoes(itens, 1, quantos, escolhido);
    GuiSetStyle(TOGGLE, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
    GuiSetStyle(TOGGLE, TEXT_PADDING, 0);
    return mudou;
}

// ===========================================================================
//  Campo de valor
// ===========================================================================
void Controles::campo(const char* rotulo, double& valor, double minimo, double maximo, double passo) {
    ::Rectangle r = linha(24);
    ::Rectangle menos  = {r.x + 160, r.y, 26, r.height};
    ::Rectangle numero = {menos.x + 28, r.y, 74, r.height};
    ::Rectangle mais   = {numero.x + 76, r.y, 26, r.height};
    ::Rectangle barra  = {mais.x + 42, r.y, r.x + r.width - mais.x - 50, r.height};
    ::Vector2 mouse = GetMousePosition();
    bool clicou = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    escrever(rotulo, r.x, r.y + 3, COR_TEXTO);

    // ---- [-] e [+] ----
    if (GuiButton(menos, "-")) mudar(valor, valor - passo, minimo, maximo);
    if (GuiButton(mais, "+"))  mudar(valor, valor + passo, minimo, maximo);

    // ---- número: começa a edição com um clique, ou com Tab no campo anterior ----
    bool mouseNoNumero = CheckCollisionPointRec(mouse, numero);
    if (focarProximo || (clicou && mouseNoNumero && editado != &valor)) {
        focarProximo = false;
        while (GetCharPressed() > 0) {}         // descarta teclas antigas
        editado = &valor;
        editadoMin = minimo;
        editadoMax = maximo;
        editadoArea = numero;
        digitado = TextFormat("%.2f", valor);
        substituir = true;
    } else if (editado == &valor) {
        lerTeclado();
        if (IsKeyPressed(KEY_ESCAPE)) editado = nullptr;
        else if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) confirmarEdicao();
        else if (teclaTab) { confirmarEdicao(); teclaTab = false; focarProximo = true; }
    }

    bool ativo = editado == &valor;
    std::string t = ativo ? digitado : TextFormat("%.2f", valor);
    float larguraTexto = MeasureTextEx(fonte, t.c_str(), 17, ENTRELETRAS).x;
    float tx = numero.x + (numero.width - larguraTexto) / 2;
    DrawRectangleRec(numero, ativo ? ::Color{12, 13, 17, 255} : ::Color{32, 35, 43, 255});
    DrawRectangleLinesEx(numero, 1, ativo || mouseNoNumero ? COR_DESTAQUE : COR_BORDA);
    if (ativo && substituir)    // valor "selecionado": a próxima tecla o substitui
        DrawRectangleRec(::Rectangle{tx - 2, r.y + 3, larguraTexto + 4, 18}, ::Color{70, 100, 170, 255});
    escrever(t, tx, r.y + 3, COR_TEXTO);
    if (ativo && !substituir)   // cursor
        DrawRectangleRec(::Rectangle{tx + larguraTexto + 1, r.y + 4, 1, 16}, COR_DESTAQUE);

    // ---- barra: enquanto o botão estiver apertado, só ela recebe o mouse ----
    if (clicou && CheckCollisionPointRec(mouse, barra)) { arrastado = &valor; GuiLock(); }
    if (arrastado == &valor) {
        double f = (mouse.x - barra.x) / barra.width;
        mudar(valor, std::round((minimo + f * (maximo - minimo)) / passo) * passo, minimo, maximo);
    }
    float f = (float)std::fmin(1, std::fmax(0, (valor - minimo) / (maximo - minimo)));
    float meio = barra.y + barra.height / 2;
    DrawRectangleRec(::Rectangle{barra.x, meio - 2, barra.width, 4}, ::Color{58, 63, 76, 255});
    DrawRectangleRec(::Rectangle{barra.x, meio - 2, barra.width * f, 4}, ::Color{90, 125, 205, 255});
    DrawCircleV(::Vector2{barra.x + barra.width * f, meio}, 7,
                arrastado == &valor ? COR_DESTAQUE : ::Color{170, 190, 235, 255});
}

void Controles::mudar(double& valor, double novo, double minimo, double maximo) {
    novo = std::fmin(maximo, std::fmax(minimo, novo));
    if (std::fabs(novo) < 1e-9) novo = 0;       // evita mostrar "-0.00"
    if (novo != valor) { valor = novo; alterou = true; }
}

// Aceita dígitos, sinal e ponto (ou vírgula)
void Controles::lerTeclado() {
    for (int c = GetCharPressed(); c > 0; c = GetCharPressed()) {
        if (c == ',') c = '.';
        if (!((c >= '0' && c <= '9') || c == '.' || c == '-')) continue;
        if (substituir) digitado.clear();
        substituir = false;
        if (digitado.size() < 8) digitado += (char)c;
    }
    if (IsKeyPressed(KEY_BACKSPACE)) {
        if (substituir) digitado.clear();
        else if (!digitado.empty()) digitado.pop_back();
        substituir = false;
    }
}

void Controles::confirmarEdicao() {
    char* fim;
    double novo = std::strtod(digitado.c_str(), &fim);
    bool numeroValido = fim != digitado.c_str() && *fim == '\0';
    // 'substituir' ainda ligado = nada foi digitado: o valor fica como estava
    if (!substituir && numeroValido) mudar(*editado, novo, editadoMin, editadoMax);
    editado = nullptr;
}

} // namespace cg
