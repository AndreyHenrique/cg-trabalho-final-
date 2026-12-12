#include "ui/interface.h"

#include <cstdio>
#include "cena/cena_xadrez.h"
#include "render/raycaster.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

namespace cg {

// ---------------------------------------------------------------------------
//  Tamanhos da janela
// ---------------------------------------------------------------------------
static const int LARGURA_JANELA = 1290;
static const int ALTURA_JANELA  = 700;
static const int TAM_IMAGEM     = 600;           // imagem 600 x 600 (requisito: >= 500 x 500)
static const ::Rectangle AREA_IMAGEM = {20, 46, (float)TAM_IMAGEM, (float)TAM_IMAGEM};
static const float PAINEL_X = 645, PAINEL_L = 625;

// cores da interface
static const ::Color COR_FUNDO   = {22, 24, 30, 255};
static const ::Color COR_TEXTO   = {220, 222, 228, 255};
static const ::Color COR_SUAVE   = {150, 156, 170, 255};
static const ::Color COR_DESTAQUE = {255, 200, 60, 255};
static const ::Color COR_OK      = {110, 210, 130, 255};
static const ::Color COR_ERRO    = {240, 100, 90, 255};

static void aplicarTemaEscuro() {
    GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(COR_FUNDO));
    GuiSetStyle(DEFAULT, LINE_COLOR, ColorToInt(::Color{80, 86, 100, 255}));
    GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, ColorToInt(::Color{78, 84, 98, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_NORMAL, ColorToInt(::Color{42, 46, 56, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, ColorToInt(COR_TEXTO));
    GuiSetStyle(DEFAULT, BORDER_COLOR_FOCUSED, ColorToInt(::Color{130, 160, 220, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_FOCUSED, ColorToInt(::Color{58, 66, 84, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, ColorToInt(WHITE));
    GuiSetStyle(DEFAULT, BORDER_COLOR_PRESSED, ColorToInt(::Color{160, 185, 240, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_PRESSED, ColorToInt(::Color{70, 100, 170, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, ColorToInt(WHITE));
    GuiSetStyle(DEFAULT, BORDER_COLOR_DISABLED, ColorToInt(::Color{60, 62, 70, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_DISABLED, ColorToInt(::Color{36, 38, 44, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_DISABLED, ColorToInt(::Color{100, 100, 110, 255}));
}

Aplicacao::Aplicacao() : render(TAM_IMAGEM, TAM_IMAGEM) {}

void Aplicacao::iniciar() {
    // Fonte com acentos (Segoe UI do Windows); se não existir, usa a padrão
    std::vector<int> codigos;
    for (int c = 32; c < 256; c++) codigos.push_back(c);
    const char* fontes[] = {"C:/Windows/Fonts/segoeui.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"};
    fonte = GetFontDefault();
    for (const char* f : fontes) {
        if (FileExists(f)) {
            fonte = LoadFontEx(f, 18, codigos.data(), (int)codigos.size());
            SetTextureFilter(fonte.texture, TEXTURE_FILTER_BILINEAR);
            fontePropria = true;
            break;
        }
    }
    GuiSetFont(fonte);
    GuiSetStyle(DEFAULT, TEXT_SIZE, fontePropria ? 18 : 10);
    aplicarTemaEscuro();

    // imagem que mostra o resultado do ray caster
    ::Image img = GenImageColor(TAM_IMAGEM, TAM_IMAGEM, BLACK);
    texturaTela = LoadTextureFromImage(img);
    UnloadImage(img);
    pixelsTela.resize((size_t)TAM_IMAGEM * TAM_IMAGEM);

    restaurarCena();
}

void Aplicacao::restaurarCena() {
    cena = Cena();
    montarCenaXadrez(cena);
    camera = cameraPadrao();
    selecionado = -1;
    temUltimaMatriz = false;

    corOriginalLuz.clear();
    forcaLuz.clear();
    for (auto& l : cena.luzes) {
        corOriginalLuz.push_back(l->intensidade);
        forcaLuz.push_back(1.0f);
    }
    nomesMateriais.clear();
    for (auto& m : cena.materiais) {
        if (!nomesMateriais.empty()) nomesMateriais += ";";
        nomesMateriais += m->nome;
    }
    std::string fora;
    if (!cena.tudoNoPrimeiroOctante(&fora))
        avisar("ATENÇÃO: \"" + fora + "\" está fora do 1º octante!");
    render.reiniciar();
}

void Aplicacao::finalizar() {
    UnloadTexture(texturaTela);
    if (fontePropria) UnloadFont(fonte);
}

void Aplicacao::avisar(const std::string& t) {
    mensagem = t;
    tempoMensagem = GetTime();
}

// ===========================================================================
//  Quadro: entrada -> render progressivo -> desenho
// ===========================================================================
void Aplicacao::quadro() {
    alterou = false;
    tratarEntrada();

    BeginDrawing();
    ClearBackground(COR_FUNDO);

    DrawTextEx(fonte, "Mesa de Xadrez  -  Ray Casting (CG I)", ::Vector2{20, 12}, 22, 1, COR_TEXTO);

    // a imagem é desenhada antes do painel; o painel pode marcar 'alterou'
    DrawTexture(texturaTela, (int)AREA_IMAGEM.x, (int)AREA_IMAGEM.y, WHITE);
    DrawRectangleLinesEx(::Rectangle{AREA_IMAGEM.x - 1, AREA_IMAGEM.y - 1, AREA_IMAGEM.width + 2, AREA_IMAGEM.height + 2}, 1, ::Color{70, 76, 90, 255});

    desenharPainel();

    // barra de estado abaixo da imagem
    float yEstado = AREA_IMAGEM.y + AREA_IMAGEM.height + 10;
    const char* estado;
    if (render.concluido())
        estado = TextFormat("Pronto em %.2f s  |  %dx%d px  |  %s  |  %d thread(s)", render.tempoTotal(),
                            render.largura, render.altura,
                            render.antisserrilhamento ? "4 raios/pixel" : "1 raio/pixel",
                            Renderizador::numeroDeThreads());
    else
        estado = TextFormat("Renderizando... %d%%", (int)(render.progresso() * 100));
    DrawTextEx(fonte, estado, ::Vector2{AREA_IMAGEM.x, yEstado}, 18, 1, render.concluido() ? COR_OK : COR_DESTAQUE);

    if (selecionado >= 0 && selecionado < (int)cena.objetos.size())
        DrawTextEx(fonte, TextFormat("Selecionado: %s", cena.objetos[selecionado]->nome.c_str()),
                   ::Vector2{AREA_IMAGEM.x, yEstado + 22}, 18, 1, COR_DESTAQUE);
    else
        DrawTextEx(fonte, "Clique em um objeto da imagem para selecioná-lo (pick).",
                   ::Vector2{AREA_IMAGEM.x, yEstado + 22}, 18, 1, COR_SUAVE);

    if (!mensagem.empty() && GetTime() - tempoMensagem < 4.0) {
        ::Vector2 tam = MeasureTextEx(fonte, mensagem.c_str(), 18, 1);
        float x = AREA_IMAGEM.x + (AREA_IMAGEM.width - tam.x) / 2;
        DrawRectangle((int)x - 10, (int)AREA_IMAGEM.y + 10, (int)tam.x + 20, 30, ::Color{0, 0, 0, 200});
        DrawTextEx(fonte, mensagem.c_str(), ::Vector2{x, AREA_IMAGEM.y + 16}, 18, 1, COR_DESTAQUE);
    }

    EndDrawing();

    // qualquer mudança feita no painel recomeça a imagem
    if (alterou) render.reiniciar();
    render.trabalhar(cena, camera, 0.03);
    atualizarImagem();
}

// Mouse e teclado sobre a imagem
void Aplicacao::tratarEntrada() {
    ::Vector2 m = GetMousePosition();
    bool sobreImagem = CheckCollisionPointRec(m, AREA_IMAGEM);

    // PICK: clique na imagem -> raio pelo pixel -> objeto mais próximo
    if (sobreImagem && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        double pxImg = (m.x - AREA_IMAGEM.x) * render.largura / AREA_IMAGEM.width;
        double pyImg = (m.y - AREA_IMAGEM.y) * render.altura / AREA_IMAGEM.height;
        selecionado = pick(cena, camera, pxImg, pyImg, render.largura, render.altura);
        if (selecionado >= 0) aba = 0;
    }

    // roda do mouse sobre a imagem: zoom (muda o tamanho da janela da câmera)
    float roda = GetMouseWheelMove();
    if (sobreImagem && roda != 0) {
        camera.zoom(roda > 0 ? 0.9 : 1.0 / 0.9);
        alterou = true;
    }

    // setas: move a peça selecionada uma casa; PageUp/PageDown: sobe/desce
    if (selecionado >= 0) {
        Vec3 d;
        if (IsKeyPressed(KEY_RIGHT)) d.x += 1;
        if (IsKeyPressed(KEY_LEFT))  d.x -= 1;
        if (IsKeyPressed(KEY_UP))    d.z -= 1;
        if (IsKeyPressed(KEY_DOWN))  d.z += 1;
        if (IsKeyPressed(KEY_PAGE_UP))   d.y += 0.25;
        if (IsKeyPressed(KEY_PAGE_DOWN)) d.y -= 0.25;
        if (norma(d) > 0) {
            cena.objetos[selecionado]->aplicar(translacao(d));
            ultimaMatriz = translacao(d);
            nomeUltimaMatriz = "Translação (teclado)";
            temUltimaMatriz = true;
            alterou = true;
        }
        if (IsKeyPressed(KEY_ESCAPE)) selecionado = -1;
    }
}

// Converte as cores (0..1) para pixels e desenha o contorno do objeto selecionado
void Aplicacao::atualizarImagem() {
    int W = render.largura, H = render.altura;
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            size_t i = (size_t)y * W + x;
            const Vec3& c = render.cor[i];
            auto canal = [](double v) { return (unsigned char)(std::fmin(1.0, std::fmax(0.0, v)) * 255 + 0.5); };
            ::Color px = {canal(c.x), canal(c.y), canal(c.z), 255};

            if (selecionado >= 0 && render.idObjeto[i] == selecionado) {
                bool borda = (x == 0 || render.idObjeto[i - 1] != selecionado) ||
                             (x == W - 1 || render.idObjeto[i + 1] != selecionado) ||
                             (y == 0 || render.idObjeto[i - W] != selecionado) ||
                             (y == H - 1 || render.idObjeto[i + W] != selecionado);
                if (borda) px = COR_DESTAQUE;
            }
            pixelsTela[i] = px;
        }
    }
    UpdateTexture(texturaTela, pixelsTela.data());
}

// ===========================================================================
//  Auxiliares de layout do painel
// ===========================================================================
::Rectangle Aplicacao::linha(float altura) {
    ::Rectangle r = {px, py, pw, altura - 4};
    py += altura;
    return r;
}

void Aplicacao::titulo(const char* t) {
    py += 6;
    ::Rectangle r = linha(24);
    DrawTextEx(fonte, t, ::Vector2{r.x, r.y}, 19, 1, COR_DESTAQUE);
    DrawLine((int)r.x, (int)(r.y + 21), (int)(r.x + r.width), (int)(r.y + 21), ::Color{70, 76, 90, 255});
}

void Aplicacao::texto(const char* t, ::Color cor) {
    ::Rectangle r = linha(22);
    DrawTextEx(fonte, t, ::Vector2{r.x, r.y}, 17, 1, cor);
}

void Aplicacao::slider(const char* rotulo, float& valor, float minimo, float maximo) {
    ::Rectangle r = linha();
    DrawTextEx(fonte, rotulo, ::Vector2{r.x, r.y + 2}, 17, 1, COR_TEXTO);
    ::Rectangle barra = {r.x + 150, r.y, r.width - 150 - 70, r.height};
    float novo = GuiSliderBar(barra, nullptr, nullptr, valor, minimo, maximo);
    DrawTextEx(fonte, TextFormat("%.2f", valor), ::Vector2{barra.x + barra.width + 8, r.y + 2}, 17, 1, COR_TEXTO);
    if (novo != valor) { valor = novo; alterou = true; }
}

void Aplicacao::slider(const char* rotulo, double& valor, float minimo, float maximo) {
    float f = (float)valor;
    float antes = f;
    slider(rotulo, f, minimo, maximo);
    if (f != antes) valor = f;
}

bool Aplicacao::checkbox(const char* rotulo, bool& valor) {
    ::Rectangle r = linha();
    bool novo = GuiCheckBox(::Rectangle{r.x, r.y + 2, 18, 18}, rotulo, valor);
    if (novo != valor) { valor = novo; alterou = true; return true; }
    return false;
}

// ===========================================================================
//  Painel com abas
// ===========================================================================
void Aplicacao::desenharPainel() {
    float larguraAba = (PAINEL_L - 4 * 4) / 5.0f;
    GuiSetStyle(TOGGLE, GROUP_PADDING, 4);
    aba = GuiToggleGroup(::Rectangle{PAINEL_X, 12, larguraAba, 28}, "Objeto;Câmera;Projeção;Luzes;Cena", aba);

    px = PAINEL_X;
    py = 50;
    pw = PAINEL_L;
    switch (aba) {
        case 0: abaObjeto(); break;
        case 1: abaCamera(); break;
        case 2: abaProjecao(); break;
        case 3: abaLuzes(); break;
        case 4: abaCena(); break;
    }
}

// ---------------------------------------------------------------------------
//  ABA OBJETO: pick + transformações (requisitos 1.4 e 5.1)
// ---------------------------------------------------------------------------
void Aplicacao::abaObjeto() {
    if (selecionado < 0 || selecionado >= (int)cena.objetos.size()) {
        titulo("Nenhum objeto selecionado");
        texto("Clique em um objeto da imagem (função de pick).", COR_TEXTO);
        texto("O pick lança um raio pelo pixel clicado e pega o", COR_SUAVE);
        texto("primeiro objeto atingido.", COR_SUAVE);
        py += 10;
        titulo("Atalhos");
        texto("Setas: move a peça selecionada uma casa", COR_SUAVE);
        texto("PageUp / PageDown: sobe / desce a peça", COR_SUAVE);
        texto("Roda do mouse sobre a imagem: zoom", COR_SUAVE);
        texto("Esc: tira a seleção", COR_SUAVE);
        return;
    }

    Objeto& o = *cena.objetos[selecionado];
    titulo(o.nome.c_str());
    texto(TextFormat("Partes: %s", o.resumoPartes().c_str()), COR_TEXTO);
    texto(TextFormat("Centro: (%.2f, %.2f, %.2f)", o.centro().x, o.centro().y, o.centro().z), COR_TEXTO);
    bool noOctante = o.caixaMin.x >= -1e-9 && o.caixaMin.y >= -1e-9 && o.caixaMin.z >= -1e-9;
    texto(TextFormat("Caixa mín: (%.2f, %.2f, %.2f)  %s", o.caixaMin.x, o.caixaMin.y, o.caixaMin.z,
                     noOctante ? "-> no 1º octante" : "-> FORA do 1º octante!"),
          noOctante ? COR_OK : COR_ERRO);

    // material principal
    {
        ::Rectangle r = linha(30);
        DrawTextEx(fonte, "Material:", ::Vector2{r.x, r.y + 4}, 17, 1, COR_TEXTO);
        int atual = cena.indiceDoMaterial(o.material);
        int novo = GuiComboBox(::Rectangle{r.x + 150, r.y, r.width - 150, r.height}, nomesMateriais.c_str(), atual);
        if (novo != atual && novo >= 0) { o.material = cena.materiais[novo].get(); alterou = true; }
    }

    // escolha da transformação
    py += 4;
    {
        ::Rectangle r = linha(30);
        float l = (r.width - 4 * 4) / 5.0f;
        tipoTransf = GuiToggleGroup(::Rectangle{r.x, r.y, l, r.height}, "Translação;Rotação;Escala;Cisalham.;Espelho", tipoTransf);
    }
    py += 2;

    switch (tipoTransf) {
    case 0:
        slider("dx", trans[0], -5, 5);
        slider("dy", trans[1], -5, 5);
        slider("dz", trans[2], -5, 5);
        texto("Dica: as setas do teclado também transladam.", COR_SUAVE);
        break;
    case 1: {
        ::Rectangle r = linha(30);
        float l = (r.width - 3 * 4) / 4.0f;
        eixoRotacao = GuiToggleGroup(::Rectangle{r.x, r.y, l, r.height}, "Eixo X;Eixo Y;Eixo Z;Arbitrário", eixoRotacao);
        slider("Ângulo (graus)", anguloRotacao, -180, 180);
        if (eixoRotacao == 3) {
            slider("Eixo: x", eixoArbitrario[0], -1, 1);
            slider("Eixo: y", eixoArbitrario[1], -1, 1);
            slider("Eixo: z", eixoArbitrario[2], -1, 1);
            ::Rectangle r2 = linha(30);
            float l2 = (r2.width - 4) / 2.0f;
            metodoArbitrario = GuiToggleGroup(::Rectangle{r2.x, r2.y, l2, r2.height}, "Mudança de base;Quatérnio", metodoArbitrario);
        }
        texto("O eixo passa pelo centro do objeto.", COR_SUAVE);
        break;
    }
    case 2:
        checkbox("Escala uniforme", escalaUniforme);
        slider(escalaUniforme ? "Fator" : "sx", escalaXYZ[0], 0.2f, 3);
        if (escalaUniforme) { escalaXYZ[1] = escalaXYZ[2] = escalaXYZ[0]; }
        else { slider("sy", escalaXYZ[1], 0.2f, 3); slider("sz", escalaXYZ[2], 0.2f, 3); }
        texto("Pivô: centro da base do objeto (fica apoiado).", COR_SUAVE);
        break;
    case 3: {
        ::Rectangle r = linha(30);
        float l = (r.width - 2 * 4) / 3.0f;
        tipoCisalhamento = GuiToggleGroup(::Rectangle{r.x, r.y, l, r.height}, "x += tg(a)·y;z += tg(a)·y;x += tg(a)·z", tipoCisalhamento);
        slider("Ângulo a (graus)", anguloCisalhamento, -60, 60);
        texto("Pivô: centro da base do objeto.", COR_SUAVE);
        break;
    }
    case 4:
        texto("Plano: ponto P0 e normal n", COR_TEXTO);
        slider("P0 x", planoPonto[0], 0, 20);
        slider("P0 y", planoPonto[1], 0, 20);
        slider("P0 z", planoPonto[2], 0, 20);
        slider("n x", planoNormal[0], -1, 1);
        slider("n y", planoNormal[1], -1, 1);
        slider("n z", planoNormal[2], -1, 1);
        texto("Padrão: plano x = 10 (meio do tabuleiro).", COR_SUAVE);
        break;
    }

    py += 6;
    {
        ::Rectangle r = linha(34);
        if (GuiButton(r, "APLICAR TRANSFORMAÇÃO")) aplicarTransformacao();
    }
    {
        ::Rectangle r = linha(30);
        float l = (r.width - 8) / 3.0f;
        if (GuiButton(::Rectangle{r.x, r.y, l, r.height}, "Restaurar objeto")) {
            o.restaurar(); alterou = true; temUltimaMatriz = false;
        }
        if (GuiButton(::Rectangle{r.x + l + 4, r.y, l, r.height}, "Duplicar")) {
            std::unique_ptr<Objeto> copia = o.clonar();
            copia->nome = o.nome + " (cópia)";
            copia->aplicar(translacao(1, 0, 0));
            copia->fixarEstadoInicial();
            cena.objetos.push_back(std::move(copia));
            selecionado = (int)cena.objetos.size() - 1;
            alterou = true;
            return;
        }
        if (GuiButton(::Rectangle{r.x + 2 * (l + 4), r.y, l, r.height}, "Remover")) {
            cena.objetos.erase(cena.objetos.begin() + selecionado);
            selecionado = -1;
            alterou = true;
            return;
        }
    }

    // mostra a última matriz aplicada (útil para explicar na apresentação)
    if (temUltimaMatriz) {
        py += 4;
        texto(TextFormat("Última matriz: %s", nomeUltimaMatriz.c_str()), COR_DESTAQUE);
        for (int i = 0; i < 4; i++) {
            const double* m = ultimaMatriz.m[i];
            texto(TextFormat("[ %7.3f  %7.3f  %7.3f  %7.3f ]", m[0], m[1], m[2], m[3]), COR_TEXTO);
        }
    }
}

void Aplicacao::aplicarTransformacao() {
    if (selecionado < 0) return;
    Objeto& o = *cena.objetos[selecionado];
    Vec3 centro = o.centro();
    Vec3 centroBase(centro.x, o.caixaMin.y, centro.z);
    Mat4 M;

    switch (tipoTransf) {
    case 0:
        M = translacao(trans[0], trans[1], trans[2]);
        nomeUltimaMatriz = "Translação";
        break;
    case 1:
        if (eixoRotacao < 3) {
            M = comPivo(rotacaoEixo((Eixo)eixoRotacao, anguloRotacao), centro);
            nomeUltimaMatriz = TextFormat("Rotação em %c (pivô no centro)", "XYZ"[eixoRotacao]);
        } else {
            Vec3 eixo(eixoArbitrario[0], eixoArbitrario[1], eixoArbitrario[2]);
            if (norma(eixo) < 1e-6) { avisar("O eixo não pode ser (0, 0, 0)."); return; }
            if (metodoArbitrario == 0) {
                M = rotacaoArbitrariaMudancaDeBase(centro, eixo, anguloRotacao);
                nomeUltimaMatriz = "Rotação arbitrária (mudança de base)";
            } else {
                M = rotacaoArbitrariaQuaternio(centro, eixo, anguloRotacao);
                nomeUltimaMatriz = "Rotação arbitrária (quatérnio)";
            }
        }
        break;
    case 2:
        M = comPivo(escala(escalaXYZ[0], escalaXYZ[1], escalaXYZ[2]), centroBase);
        nomeUltimaMatriz = "Escala (pivô no centro da base)";
        break;
    case 3: {
        Eixo afetado[3] = {EIXO_X, EIXO_Z, EIXO_X};
        Eixo referencia[3] = {EIXO_Y, EIXO_Y, EIXO_Z};
        M = comPivo(cisalhamento(afetado[tipoCisalhamento], referencia[tipoCisalhamento], anguloCisalhamento), centroBase);
        nomeUltimaMatriz = "Cisalhamento";
        break;
    }
    case 4: {
        Vec3 n(planoNormal[0], planoNormal[1], planoNormal[2]);
        if (norma(n) < 1e-6) { avisar("A normal do plano não pode ser (0, 0, 0)."); return; }
        M = espelho(Vec3(planoPonto[0], planoPonto[1], planoPonto[2]), n);
        nomeUltimaMatriz = "Espelho";
        break;
    }
    }

    o.aplicar(M);
    ultimaMatriz = M;
    temUltimaMatriz = true;
    alterou = true;

    std::string fora;
    if (!cena.tudoNoPrimeiroOctante(&fora))
        avisar("ATENÇÃO: \"" + fora + "\" saiu do 1º octante!");
}

// ---------------------------------------------------------------------------
//  ABA CÂMERA (requisito 2)
// ---------------------------------------------------------------------------
void Aplicacao::abaCamera() {
    titulo("Posição e orientação");
    slider("Eye x", camera.eye.x, -10, 40);
    slider("Eye y", camera.eye.y, -10, 40);
    slider("Eye z", camera.eye.z, -10, 40);
    slider("At x", camera.at.x, 0, 20);
    slider("At y", camera.at.y, 0, 20);
    slider("At z", camera.at.z, 0, 20);
    slider("Up x", camera.up.x, -10, 40);
    slider("Up y", camera.up.y, -10, 40);
    slider("Up z", camera.up.z, -10, 40);
    {
        ::Rectangle r = linha(30);
        if (GuiButton(r, "Up = Eye + (0, 1, 0)   (deixa a câmera \"em pé\")")) {
            camera.up = camera.eye + Vec3(0, 1, 0);
            alterou = true;
        }
    }

    titulo("Distância focal e janela (campo de visão)");
    slider("d", camera.d, 0.3f, 8);
    slider("xmin", camera.xmin, -4, 0);
    slider("xmax", camera.xmax, 0, 4);
    slider("ymin", camera.ymin, -4, 0);
    slider("ymax", camera.ymax, 0, 4);
    {
        ::Rectangle r = linha(32);
        float l = (r.width - 8) / 3.0f;
        if (GuiButton(::Rectangle{r.x, r.y, l, r.height}, "Zoom in (janela -20%)")) { camera.zoom(0.8); alterou = true; }
        if (GuiButton(::Rectangle{r.x + l + 4, r.y, l, r.height}, "Zoom out (janela +25%)")) { camera.zoom(1.25); alterou = true; }
        if (GuiButton(::Rectangle{r.x + 2 * (l + 4), r.y, l, r.height}, "Câmera padrão")) {
            TipoProjecao p = camera.projecao;
            camera = cameraPadrao();
            camera.projecao = p;
            alterou = true;
        }
    }
    double fov = 2 * radianosParaGraus(std::atan(((camera.xmax - camera.xmin) / 2) / camera.d));
    texto(TextFormat("Campo de visão horizontal: %.1f°", fov), COR_SUAVE);
}

// ---------------------------------------------------------------------------
//  ABA PROJEÇÃO (requisito 3)
// ---------------------------------------------------------------------------
void Aplicacao::abaProjecao() {
    titulo("Tipo de projeção");
    {
        ::Rectangle r = linha(32);
        float l = (r.width - 8) / 3.0f;
        int novo = GuiToggleGroup(::Rectangle{r.x, r.y, l, r.height}, "Perspectiva;Ortográfica;Oblíqua", camera.projecao);
        if (novo != camera.projecao) { camera.projecao = (TipoProjecao)novo; alterou = true; }
    }
    if (camera.projecao == PERSPECTIVA)
        texto("Raios saem do eye e passam pela janela em z = -d.", COR_SUAVE);
    else if (camera.projecao == ORTOGRAFICA)
        texto("Raios paralelos, perpendiculares ao plano de projeção.", COR_SUAVE);
    else {
        texto("Raios paralelos, inclinados em relação ao plano.", COR_SUAVE);
        slider("Ângulo (graus)", camera.obliquaAngulo, 0, 360);
        slider("Fator", camera.obliquaFator, 0.1f, 1.0f);
        ::Rectangle r = linha(30);
        float l = (r.width - 4) / 2.0f;
        if (GuiButton(::Rectangle{r.x, r.y, l, r.height}, "Cavaleira (fator 1)")) { camera.obliquaFator = 1.0; alterou = true; }
        if (GuiButton(::Rectangle{r.x + l + 4, r.y, l, r.height}, "Gabinete (fator 0.5)")) { camera.obliquaFator = 0.5; alterou = true; }
    }

    titulo("Pontos de fuga (perspectiva)");
    struct Preset { const char* nome; const char* explicacao; Camera (*fn)(); };
    Preset presets[4] = {
        {"1 ponto de fuga", "Olhar paralelo ao eixo z: só as arestas em z convergem.", cameraUmPontoDeFuga},
        {"2 pontos de fuga", "Olhar horizontal e na diagonal: x e z convergem.", cameraDoisPontosDeFuga},
        {"3 pontos de fuga", "Olhar na diagonal e de cima: x, y e z convergem.", cameraTresPontosDeFuga},
        {"Câmera padrão", "Vista inicial da cena.", cameraPadrao},
    };
    for (const Preset& p : presets) {
        ::Rectangle r = linha(32);
        if (GuiButton(::Rectangle{r.x, r.y, 200, r.height}, p.nome)) {
            camera = p.fn();
            camera.projecao = PERSPECTIVA;
            alterou = true;
        }
        DrawTextEx(fonte, p.explicacao, ::Vector2{r.x + 210, r.y + 6}, 16, 1, COR_SUAVE);
    }

    py += 6;
    texto("Dica: um cubo (o tabuleiro, a mesa) mostra bem os pontos", COR_SUAVE);
    texto("de fuga. Ajuste eye/at na aba Câmera para ver a diferença.", COR_SUAVE);
}

// ---------------------------------------------------------------------------
//  ABA LUZES (requisito 1.5)
// ---------------------------------------------------------------------------
void Aplicacao::abaLuzes() {
    titulo("Luz ambiente");
    checkbox("Ligada", cena.ambiente.ligada);
    {
        double nivel = cena.ambiente.intensidade.x;
        double antes = nivel;
        slider("Intensidade", nivel, 0, 0.6f);
        if (nivel != antes) cena.ambiente.intensidade = Vec3(nivel, nivel, nivel * 1.08);
    }

    for (size_t i = 0; i < cena.luzes.size(); i++) {
        Luz& l = *cena.luzes[i];
        titulo(TextFormat("%s  [%s]", l.nome.c_str(), l.tipo()));
        checkbox("Ligada", l.ligada);
        float antes = forcaLuz[i];
        slider("Intensidade", forcaLuz[i], 0, 3);
        if (forcaLuz[i] != antes) l.intensidade = corOriginalLuz[i] * forcaLuz[i];

        if (LuzSpot* s = dynamic_cast<LuzSpot*>(&l)) {
            slider("Abertura (graus)", s->aberturaGraus, 5, 85);
        } else if (LuzPontual* p = dynamic_cast<LuzPontual*>(&l)) {
            slider("Posição x", p->posicao.x, 0, 30);
            slider("Posição y", p->posicao.y, 0, 30);
            slider("Posição z", p->posicao.z, 0, 30);
        } else if (LuzDirecional* d = dynamic_cast<LuzDirecional*>(&l)) {
            slider("Direção x", d->direcao.x, -1, 1);
            slider("Direção y", d->direcao.y, -1, -0.05f);
            slider("Direção z", d->direcao.z, -1, 1);
        }
    }
}

// ---------------------------------------------------------------------------
//  ABA CENA: opções gerais, salvar imagem, ajuda
// ---------------------------------------------------------------------------
void Aplicacao::abaCena() {
    titulo("Opções do ray casting");
    checkbox("Sombras (raio de sombra até cada luz)", cena.sombrasLigadas);
    if (checkbox("Antisserrilhamento (4 raios por pixel, mais lento)", render.antisserrilhamento))
        alterou = true;

    py += 4;
    {
        ::Rectangle r = linha(34);
        float l = (r.width - 4) / 2.0f;
        if (GuiButton(::Rectangle{r.x, r.y, l, r.height}, "Salvar imagem (PNG)")) salvarImagem();
        if (GuiButton(::Rectangle{r.x + l + 4, r.y, l, r.height}, "Restaurar cena inteira")) {
            restaurarCena();
            avisar("Cena restaurada.");
        }
    }

    titulo("Verificação dos requisitos");
    int partes = 0;
    for (auto& o : cena.objetos) partes += (int)o->partes.size();
    texto(TextFormat("Objetos: %d   Partes (primitivas): %d   Materiais: %d   Texturas: %d",
                     (int)cena.objetos.size(), partes, (int)cena.materiais.size(), (int)cena.texturas.size()),
          COR_TEXTO);
    std::string fora;
    if (cena.tudoNoPrimeiroOctante(&fora))
        texto("Todos os objetos estão no 1º octante (x, y, z >= 0).", COR_OK);
    else
        texto(TextFormat("\"%s\" está fora do 1º octante!", fora.c_str()), COR_ERRO);
    texto(TextFormat("Imagem: %d x %d pixels, gerada por ray casting.", render.largura, render.altura), COR_OK);

    titulo("Como usar");
    texto("1. Clique numa peça da imagem para selecioná-la (pick).", COR_TEXTO);
    texto("2. Na aba Objeto, escolha a transformação e clique Aplicar.", COR_TEXTO);
    texto("3. Setas movem a peça; PageUp/PageDown sobem/descem.", COR_TEXTO);
    texto("4. Roda do mouse sobre a imagem = zoom (muda a janela).", COR_TEXTO);
    texto("5. Abas Câmera/Projeção: eye, at, up, d, janela, projeções.", COR_TEXTO);
    texto("6. A imagem aparece primeiro em baixa resolução e depois", COR_TEXTO);
    texto("    é refinada. Espere \"Pronto\" antes de salvar o PNG.", COR_TEXTO);
}

void Aplicacao::salvarImagem() {
    if (!render.concluido()) { avisar("Espere a imagem ficar pronta para salvar."); return; }
    ::Image img = GenImageColor(render.largura, render.altura, BLACK);
    for (int y = 0; y < render.altura; y++)
        for (int x = 0; x < render.largura; x++) {
            const Vec3& c = render.cor[(size_t)y * render.largura + x];
            auto canal = [](double v) { return (unsigned char)(std::fmin(1.0, std::fmax(0.0, v)) * 255 + 0.5); };
            ImageDrawPixel(&img, x, y, ::Color{canal(c.x), canal(c.y), canal(c.z), 255});
        }
    char nome[64];
    for (int n = 1; n < 1000; n++) {
        std::snprintf(nome, sizeof nome, "renders/render_%03d.png", n);
        if (!FileExists(nome)) break;
    }
    if (ExportImage(img, nome)) avisar(std::string("Imagem salva em ") + nome);
    else avisar("Não consegui salvar a imagem (a pasta renders existe?).");
    UnloadImage(img);
}

} // namespace cg
