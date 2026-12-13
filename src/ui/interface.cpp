#include "ui/interface.h"

#include <cstdio>
#include "cena/cena_xadrez.h"
#include "render/raycaster.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

namespace cg {

static const int TAM_IMAGEM = 600;              // imagem 600 x 600 (requisito: >= 500 x 500)
static const ::Rectangle AREA_IMAGEM = {20, 46, (float)TAM_IMAGEM, (float)TAM_IMAGEM};
static const float PAINEL_X = 645, PAINEL_L = 625;

static const ::Color COR_FUNDO    = {22, 24, 30, 255};
static const ::Color COR_TEXTO    = {220, 222, 228, 255};
static const ::Color COR_SUAVE    = {150, 156, 170, 255};
static const ::Color COR_DESTAQUE = {255, 200, 60, 255};
static const ::Color COR_OK       = {110, 210, 130, 255};
static const ::Color COR_ERRO     = {240, 100, 90, 255};

static void aplicarTemaEscuro() {
    GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, ColorToInt(::Color{78, 84, 98, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_NORMAL, ColorToInt(::Color{42, 46, 56, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, ColorToInt(COR_TEXTO));
    GuiSetStyle(DEFAULT, BORDER_COLOR_FOCUSED, ColorToInt(::Color{130, 160, 220, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_FOCUSED, ColorToInt(::Color{58, 66, 84, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, ColorToInt(WHITE));
    GuiSetStyle(DEFAULT, BORDER_COLOR_PRESSED, ColorToInt(::Color{160, 185, 240, 255}));
    GuiSetStyle(DEFAULT, BASE_COLOR_PRESSED, ColorToInt(::Color{70, 100, 170, 255}));
    GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, ColorToInt(WHITE));
    GuiSetStyle(TOGGLE, GROUP_PADDING, 4);
}

Aplicacao::Aplicacao() : render(TAM_IMAGEM, TAM_IMAGEM) {}

void Aplicacao::iniciar() {
    // fonte com acentos (se o arquivo não existir, a raylib usa a fonte padrão)
    std::vector<int> codigos;
    for (int c = 32; c < 256; c++) codigos.push_back(c);
    fonte = LoadFontEx("C:/Windows/Fonts/segoeui.ttf", 18, codigos.data(), (int)codigos.size());
    SetTextureFilter(fonte.texture, TEXTURE_FILTER_BILINEAR);   // texto mais suave
    GuiSetFont(fonte);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 18);
    aplicarTemaEscuro();

    // textura da raylib que mostra o resultado do ray caster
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
    nomesMateriais.clear();
    for (auto& m : cena.materiais) {
        if (!nomesMateriais.empty()) nomesMateriais += ";";
        nomesMateriais += m->nome;
    }
    mensagem = "Clique em um objeto da imagem para selecioná-lo (pick).";
    render.reiniciar();
}

void Aplicacao::finalizar() {
    UnloadTexture(texturaTela);
    UnloadFont(fonte);
}

// ===========================================================================
//  Quadro: entrada -> desenho -> um pedaço do render
// ===========================================================================
void Aplicacao::quadro() {
    alterou = false;
    tratarEntrada();

    BeginDrawing();
    ClearBackground(COR_FUNDO);
    DrawTextEx(fonte, "Mesa de Xadrez  -  Ray Casting (CG I)", ::Vector2{20, 12}, 22, 1, COR_TEXTO);
    DrawTexture(texturaTela, (int)AREA_IMAGEM.x, (int)AREA_IMAGEM.y, WHITE);

    float yEstado = AREA_IMAGEM.y + AREA_IMAGEM.height + 8;
    bool pronto = render.concluido();
    DrawTextEx(fonte, pronto ? "Pronto (600x600 px)" : "Renderizando...", ::Vector2{20, yEstado}, 18, 1,
               pronto ? COR_OK : COR_DESTAQUE);
    DrawTextEx(fonte, mensagem.c_str(), ::Vector2{20, yEstado + 22}, 18, 1, COR_DESTAQUE);

    float larguraAba = (PAINEL_L - 4 * 4) / 5;
    aba = GuiToggleGroup(::Rectangle{PAINEL_X, 12, larguraAba, 28}, "Objeto;Câmera;Projeção;Luzes;Cena", aba);
    py = 50;
    switch (aba) {
        case 0: abaObjeto(); break;
        case 1: abaCamera(); break;
        case 2: abaProjecao(); break;
        case 3: abaLuzes(); break;
        case 4: abaCena(); break;
    }
    EndDrawing();

    if (alterou) render.reiniciar();        // qualquer mudança recomeça a imagem
    render.trabalhar(cena, camera, 0.03);
    atualizarImagem();
}

void Aplicacao::tratarEntrada() {
    ::Vector2 m = GetMousePosition();
    if (CheckCollisionPointRec(m, AREA_IMAGEM)) {
        // PICK: clique na imagem -> raio pelo pixel -> objeto mais próximo
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            selecionado = pick(cena, camera, m.x - AREA_IMAGEM.x, m.y - AREA_IMAGEM.y, TAM_IMAGEM, TAM_IMAGEM);
            mensagem = selecionado >= 0 ? "Selecionado: " + cena.objetos[selecionado]->nome : "Nenhum objeto nesse pixel.";
            if (selecionado >= 0) aba = 0;
        }
        // roda do mouse: zoom (muda o tamanho da janela da câmera)
        float roda = GetMouseWheelMove();
        if (roda != 0) { camera.zoom(roda > 0 ? 0.9 : 1.0 / 0.9); alterou = true; }
    }

    // teclado: setas movem o objeto uma casa; PageUp/PageDown sobem/descem
    if (selecionado >= 0) {
        Vec3 d;
        if (IsKeyPressed(KEY_RIGHT)) d.x += 1;
        if (IsKeyPressed(KEY_LEFT))  d.x -= 1;
        if (IsKeyPressed(KEY_UP))    d.z -= 1;
        if (IsKeyPressed(KEY_DOWN))  d.z += 1;
        if (IsKeyPressed(KEY_PAGE_UP))   d.y += 0.25;
        if (IsKeyPressed(KEY_PAGE_DOWN)) d.y -= 0.25;
        if (norma(d) > 0) transformarSelecionado(translacao(d));
    }
}

// Converte as cores (0..1) para pixels e desenha o contorno do objeto selecionado
void Aplicacao::atualizarImagem() {
    const int N = TAM_IMAGEM;
    auto canal = [](double v) { return (unsigned char)(std::fmin(1.0, std::fmax(0.0, v)) * 255 + 0.5); };
    auto dentro = [&](int x, int y) {
        return x >= 0 && x < N && y >= 0 && y < N && render.idObjeto[y * N + x] == selecionado;
    };
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            const Vec3& c = render.cor[y * N + x];
            pixelsTela[y * N + x] = ::Color{canal(c.x), canal(c.y), canal(c.z), 255};
            if (selecionado >= 0 && dentro(x, y) &&
                !(dentro(x - 1, y) && dentro(x + 1, y) && dentro(x, y - 1) && dentro(x, y + 1)))
                pixelsTela[y * N + x] = COR_DESTAQUE;
        }
    UpdateTexture(texturaTela, pixelsTela.data());
}

void Aplicacao::salvarImagem() {
    if (!render.concluido()) { mensagem = "Espere a imagem ficar pronta para salvar."; return; }
    selecionado = -1;           // tira o contorno amarelo da imagem salva
    atualizarImagem();
    ::Image img = {pixelsTela.data(), TAM_IMAGEM, TAM_IMAGEM, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};

    char nome[64];
    int n = 1;
    do std::snprintf(nome, sizeof nome, "renders/render_%03d.png", n++); while (FileExists(nome));
    mensagem = ExportImage(img, nome) ? std::string("Imagem salva em ") + nome : "Não consegui salvar a imagem.";
}

// ===========================================================================
//  Auxiliares de layout do painel
// ===========================================================================
::Rectangle Aplicacao::linha(float altura) {
    ::Rectangle r = {PAINEL_X, py, PAINEL_L, altura - 4};
    py += altura;
    return r;
}

void Aplicacao::titulo(const char* t) {
    py += 6;
    ::Rectangle r = linha(26);
    DrawTextEx(fonte, t, ::Vector2{r.x, r.y}, 19, 1, COR_DESTAQUE);
}

void Aplicacao::texto(const char* t, ::Color cor) {
    ::Rectangle r = linha(22);
    DrawTextEx(fonte, t, ::Vector2{r.x, r.y}, 17, 1, cor);
}

bool Aplicacao::botao(const char* rotulo) { return GuiButton(linha(32), rotulo); }

void Aplicacao::slider(const char* rotulo, float& valor, float minimo, float maximo) {
    ::Rectangle r = linha();
    DrawTextEx(fonte, rotulo, ::Vector2{r.x, r.y + 2}, 17, 1, COR_TEXTO);
    float novo = GuiSliderBar(::Rectangle{r.x + 150, r.y, r.width - 220, r.height}, nullptr, nullptr, valor, minimo, maximo);
    if (novo != valor) { valor = novo; alterou = true; }
    DrawTextEx(fonte, TextFormat("%.2f", valor), ::Vector2{r.x + r.width - 62, r.y + 2}, 17, 1, COR_TEXTO);
}

void Aplicacao::slider(const char* rotulo, double& valor, float minimo, float maximo) {
    float f = (float)valor, antes = f;
    slider(rotulo, f, minimo, maximo);
    if (f != antes) valor = f;
}

void Aplicacao::checkbox(const char* rotulo, bool& valor) {
    ::Rectangle r = linha();
    bool novo = GuiCheckBox(::Rectangle{r.x, r.y + 2, 18, 18}, rotulo, valor);
    if (novo != valor) { valor = novo; alterou = true; }
}

// Grupo de botões em que só um fica marcado; 'rotulos' separados por ';'
void Aplicacao::opcoes(const char* rotulos, int quantas, int& valor) {
    ::Rectangle r = linha(32);
    r.width = (r.width - 4 * (quantas - 1)) / quantas;
    valor = GuiToggleGroup(r, rotulos, valor);
}

// ===========================================================================
//  ABA OBJETO: pick + transformações (requisitos 1.4 e 5)
// ===========================================================================
void Aplicacao::abaObjeto() {
    if (selecionado < 0) {
        titulo("Nenhum objeto selecionado");
        texto("Clique em um objeto da imagem (função de pick).", COR_TEXTO);
        texto("Setas: movem o objeto.  PageUp / PageDown: sobem / descem.", COR_SUAVE);
        texto("Roda do mouse sobre a imagem: zoom.", COR_SUAVE);
        return;
    }

    Objeto& o = *cena.objetos[selecionado];
    titulo(o.nome.c_str());
    texto(TextFormat("Partes: %s", o.resumoPartes().c_str()), COR_TEXTO);
    int atual = cena.indiceDoMaterial(o.material);
    int novo = GuiComboBox(linha(32), nomesMateriais.c_str(), atual);
    if (novo != atual) { o.material = cena.materiais[novo].get(); alterou = true; }

    py += 6;
    opcoes("Translação;Rotação;Escala;Cisalham.;Espelho", 5, tipoTransf);
    switch (tipoTransf) {
    case 0:
        slider("dx", trans[0], -5, 5);
        slider("dy", trans[1], -5, 5);
        slider("dz", trans[2], -5, 5);
        break;
    case 1:
        opcoes("Eixo X;Eixo Y;Eixo Z;Arbitrário", 4, eixoRotacao);
        slider("Ângulo (graus)", anguloRotacao, -180, 180);
        if (eixoRotacao == 3) {
            slider("Eixo: x", eixoArbitrario[0], -1, 1);
            slider("Eixo: y", eixoArbitrario[1], -1, 1);
            slider("Eixo: z", eixoArbitrario[2], -1, 1);
        }
        texto("O eixo passa pelo centro do objeto.", COR_SUAVE);
        break;
    case 2:
        slider("sx", fatorEscala[0], 0.2f, 3);
        slider("sy", fatorEscala[1], 0.2f, 3);
        slider("sz", fatorEscala[2], 0.2f, 3);
        texto("Ponto fixo: centro da base do objeto.", COR_SUAVE);
        break;
    case 3:
        opcoes("x += tg(a)·y;z += tg(a)·y;x += tg(a)·z", 3, tipoCisalhamento);
        slider("Ângulo a (graus)", anguloCisalhamento, -60, 60);
        texto("Ponto fixo: centro da base do objeto.", COR_SUAVE);
        break;
    case 4:
        slider("Ponto P0: x", planoPonto[0], 0, 20);
        slider("Ponto P0: y", planoPonto[1], 0, 20);
        slider("Ponto P0: z", planoPonto[2], 0, 20);
        slider("Normal n: x", planoNormal[0], -1, 1);
        slider("Normal n: y", planoNormal[1], -1, 1);
        slider("Normal n: z", planoNormal[2], -1, 1);
        break;
    }

    py += 6;
    if (botao("APLICAR TRANSFORMAÇÃO")) aplicarTransformacao();
    if (botao("Restaurar objeto")) { o.restaurar(); alterou = true; }

    titulo("Última matriz aplicada");
    for (int i = 0; i < 4; i++) {
        const double* m = ultimaMatriz.m[i];
        texto(TextFormat("[ %7.3f  %7.3f  %7.3f  %7.3f ]", m[0], m[1], m[2], m[3]), COR_TEXTO);
    }
}

void Aplicacao::aplicarTransformacao() {
    const Objeto& o = *cena.objetos[selecionado];
    Vec3 centro = o.centro();
    Vec3 centroBase(centro.x, o.caixaMin.y, centro.z);
    Vec3 eixo(eixoArbitrario[0], eixoArbitrario[1], eixoArbitrario[2]);
    Vec3 normal(planoNormal[0], planoNormal[1], planoNormal[2]);
    if ((tipoTransf == 1 && eixoRotacao == 3 && norma(eixo) < 1e-6) || (tipoTransf == 4 && norma(normal) < 1e-6)) {
        mensagem = "O vetor não pode ser (0, 0, 0).";
        return;
    }

    Mat4 M;
    switch (tipoTransf) {
    case 0:
        M = translacao(trans[0], trans[1], trans[2]);
        break;
    case 1:
        if (eixoRotacao == 3) M = rotacaoArbitraria(centro, eixo, anguloRotacao);
        else                  M = comPivo(rotacaoEixo((Eixo)eixoRotacao, anguloRotacao), centro);
        break;
    case 2:
        M = comPivo(escala(fatorEscala[0], fatorEscala[1], fatorEscala[2]), centroBase);
        break;
    case 3: {
        Eixo afetado[3] = {EIXO_X, EIXO_Z, EIXO_X};
        Eixo referencia[3] = {EIXO_Y, EIXO_Y, EIXO_Z};
        M = comPivo(cisalhamento(afetado[tipoCisalhamento], referencia[tipoCisalhamento], anguloCisalhamento), centroBase);
        break;
    }
    case 4:
        M = espelho(Vec3(planoPonto[0], planoPonto[1], planoPonto[2]), normal);
        break;
    }
    transformarSelecionado(M);
}

void Aplicacao::transformarSelecionado(const Mat4& M) {
    Objeto& o = *cena.objetos[selecionado];
    o.aplicar(M);
    ultimaMatriz = M;
    alterou = true;
    mensagem = "Selecionado: " + o.nome;
    std::string fora;
    if (!cena.tudoNoPrimeiroOctante(&fora)) mensagem = "ATENÇÃO: \"" + fora + "\" saiu do 1º octante!";
}

// ===========================================================================
//  ABA CÂMERA (requisito 2)
// ===========================================================================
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
    if (botao("Up = Eye + (0, 1, 0)   (deixa a câmera \"em pé\")")) { camera.up = camera.eye + Vec3(0, 1, 0); alterou = true; }

    titulo("Distância focal e janela (campo de visão)");
    slider("d", camera.d, 0.3f, 8);
    slider("xmin", camera.xmin, -4, 0);
    slider("xmax", camera.xmax, 0, 4);
    slider("ymin", camera.ymin, -4, 0);
    slider("ymax", camera.ymax, 0, 4);
    if (botao("Zoom in (janela menor)"))  { camera.zoom(0.8);  alterou = true; }
    if (botao("Zoom out (janela maior)")) { camera.zoom(1.25); alterou = true; }
}

// ===========================================================================
//  ABA PROJEÇÃO (requisito 3)
// ===========================================================================
void Aplicacao::abaProjecao() {
    titulo("Tipo de projeção");
    int tipo = camera.projecao;
    opcoes("Perspectiva;Ortográfica;Oblíqua", 3, tipo);
    if (tipo != camera.projecao) { camera.projecao = (TipoProjecao)tipo; alterou = true; }
    if (camera.projecao == OBLIQUA) {
        slider("Ângulo (graus)", camera.obliquaAngulo, 0, 360);
        slider("Fator", camera.obliquaFator, 0.1f, 1.0f);
        texto("Fator 1 = cavaleira;  fator 0.5 = cabinet.", COR_SUAVE);
    }

    titulo("Pontos de fuga (perspectiva)");
    if (botao("1 ponto de fuga: olhar paralelo ao eixo z"))     { camera = cameraUmPontoDeFuga();    alterou = true; }
    if (botao("2 pontos de fuga: olhar horizontal, na diagonal")) { camera = cameraDoisPontosDeFuga(); alterou = true; }
    if (botao("3 pontos de fuga: olhar na diagonal e de cima"))  { camera = cameraTresPontosDeFuga(); alterou = true; }
    if (botao("Câmera padrão"))                                  { camera = cameraPadrao();           alterou = true; }
}

// ===========================================================================
//  ABA LUZES (requisito 1.5)
// ===========================================================================
void Aplicacao::abaLuzes() {
    titulo("Luz ambiente");
    checkbox("Ligada", cena.ambiente.ligada);

    for (auto& luz : cena.luzes) {
        titulo(TextFormat("%s  [%s]", luz->nome.c_str(), luz->tipo()));
        checkbox("Ligada", luz->ligada);
        if (LuzSpot* s = dynamic_cast<LuzSpot*>(luz.get())) {
            slider("Abertura (graus)", s->aberturaGraus, 5, 85);
        } else if (LuzPontual* p = dynamic_cast<LuzPontual*>(luz.get())) {
            slider("Posição x", p->posicao.x, 0, 30);
            slider("Posição y", p->posicao.y, 0, 30);
            slider("Posição z", p->posicao.z, 0, 30);
        } else if (LuzDirecional* d = dynamic_cast<LuzDirecional*>(luz.get())) {
            slider("Direção x", d->direcao.x, -1, 1);
            slider("Direção y", d->direcao.y, -1, -0.05f);
            slider("Direção z", d->direcao.z, -1, 1);
        }
    }
}

// ===========================================================================
//  ABA CENA: sombras, antisserrilhamento, salvar e restaurar
// ===========================================================================
void Aplicacao::abaCena() {
    titulo("Opções do ray casting");
    checkbox("Sombras (raio de sombra até cada luz)", cena.sombrasLigadas);
    checkbox("Antisserrilhamento (4 raios por pixel, mais lento)", render.antisserrilhamento);
    if (botao("Salvar imagem (PNG)")) salvarImagem();
    if (botao("Restaurar cena inteira")) restaurarCena();

    titulo("Verificação");
    std::string fora;
    if (cena.tudoNoPrimeiroOctante(&fora))
        texto("Todos os objetos estão no 1º octante (x, y, z >= 0).", COR_OK);
    else
        texto(TextFormat("\"%s\" está fora do 1º octante!", fora.c_str()), COR_ERRO);
}

} // namespace cg
