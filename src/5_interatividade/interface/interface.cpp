#include "5_interatividade/interface/interface.h"

#include "raygui.h"
#include "1_cenario/cena_xadrez.h"
#include "3_projecoes/projecoes.h"
#include "5_interatividade/pick.h"

namespace cg {

static const int TAM_IMAGEM = 600;      // imagem 600 x 600 (requisito 6: >= 500 x 500)
static const ::Rectangle AREA_IMAGEM = {20, 46, (float)TAM_IMAGEM, (float)TAM_IMAGEM};
static const float PAINEL_X = 645, PAINEL_LARGURA = 625;

Interface::Interface() : render(TAM_IMAGEM, TAM_IMAGEM), pixelsTela((size_t)TAM_IMAGEM * TAM_IMAGEM) {
    ui.iniciar();
    ::Image img = GenImageColor(TAM_IMAGEM, TAM_IMAGEM, BLACK);
    texturaTela = LoadTextureFromImage(img);
    UnloadImage(img);
    restaurarTudo();
}

Interface::~Interface() {
    UnloadTexture(texturaTela);
    UnloadFont(ui.fonte);
}

void Interface::restaurarTudo() {
    cena = montarCenaXadrez();
    usarCamera(cameraPadrao());
    selecionar(-1);
}

void Interface::usarCamera(const Camera& nova) {
    camera = nova;
    cameraEmPe = true;
    ui.alterou = true;
}

void Interface::selecionar(int indice) {
    selecionado = indice;
    mensagem = indice >= 0 ? "Selecionado: " + cena.objetos[indice]->nome
                           : "Clique em um objeto da imagem para selecioná-lo.";
}

// ===========================================================================
//  Quadro: entrada -> controles -> um pedaço do render
// ===========================================================================
void Interface::quadro() {
    ui.iniciarQuadro();
    tratarEntrada();

    BeginDrawing();
    ClearBackground(COR_FUNDO);
    ui.escrever("Xeque-mate  -  Ray Casting (CG I)", 20, 12, COR_TEXTO, 21);
    DrawTexture(texturaTela, (int)AREA_IMAGEM.x, (int)AREA_IMAGEM.y, WHITE);
    desenharRodape();

    ui.posicionar(PAINEL_X, 10, PAINEL_LARGURA);
    ui.opcoes("Cenário;Transformar;Luzes;Câmera;Projeção", 5, 1, aba);
    switch (aba) {
        case 0: abaCenario(); break;
        case 1: abaTransformacoes(); break;
        case 2: abaLuzes(); break;
        case 3: abaCamera(); break;
        case 4: abaProjecoes(); break;
    }
    EndDrawing();

    if (ui.alterou) {                   // qualquer mudança refaz a imagem
        for (auto& o : cena.objetos) o->atualizar();
        if (cameraEmPe) camera.up = camera.eye + Vec3(0, 1, 0);
        render.reiniciar();
    }
    render.trabalhar(cena, camera, 0.03);
    if (salvarPendente && render.concluido()) salvarImagem();

    montarPixels(true);
    UpdateTexture(texturaTela, pixelsTela.data());
}

void Interface::tratarEntrada() {
    ::Vector2 m = GetMousePosition();
    if (CheckCollisionPointRec(m, AREA_IMAGEM)) {
        // 5.1 PICK: clique na imagem -> raio pelo pixel -> objeto mais próximo
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            selecionar(pick(cena, camera, m.x - AREA_IMAGEM.x, m.y - AREA_IMAGEM.y, TAM_IMAGEM, TAM_IMAGEM));

        float roda = GetMouseWheelMove();
        if (roda != 0) { zoom(camera, roda > 0 ? 0.9 : 1 / 0.9); ui.alterou = true; }
    }

    // teclado: setas movem o objeto uma casa; PageUp / PageDown sobem e descem
    if (selecionado >= 0 && !ui.editando()) {
        Vec3 d;
        if (IsKeyPressed(KEY_RIGHT)) d.x += 1;
        if (IsKeyPressed(KEY_LEFT))  d.x -= 1;
        if (IsKeyPressed(KEY_UP))    d.z -= 1;
        if (IsKeyPressed(KEY_DOWN))  d.z += 1;
        if (IsKeyPressed(KEY_PAGE_UP))   d.y += 0.5;
        if (IsKeyPressed(KEY_PAGE_DOWN)) d.y -= 0.5;
        if (norma(d) > 0) { cena.objetos[selecionado]->ajustes.translacao += d; ui.alterou = true; }
    }
}

// Embaixo da imagem: estado do render, avisos, salvar e restaurar
void Interface::desenharRodape() {
    float y = AREA_IMAGEM.y + AREA_IMAGEM.height + 8;
    if (render.concluido()) ui.escrever("Imagem pronta (600 x 600)", 20, y + 5, COR_OK);
    else                    ui.escrever("Renderizando...", 20, y + 5, COR_DESTAQUE);

    const Objeto* fora = cena.foraDoPrimeiroOctante();
    if (fora) ui.escrever("Atenção: " + fora->nome + " saiu do 1º octante", 20, y + 35, COR_ERRO);
    else      ui.escrever(mensagem, 20, y + 35, COR_TEXTO);

    if (GuiButton(::Rectangle{320, y, 146, 28}, "Salvar PNG")) {
        salvarPendente = true;
        mensagem = "A imagem será salva quando ficar pronta.";
    }
    if (GuiButton(::Rectangle{474, y, 146, 28}, "Restaurar tudo")) restaurarTudo();
}

// Converte as cores (0..1) para pixels, com o contorno do objeto selecionado
void Interface::montarPixels(bool comContorno) {
    const int N = TAM_IMAGEM;
    auto canal = [](double v) { return (unsigned char)(std::fmin(1.0, v) * 255 + 0.5); };
    auto dentro = [&](int x, int y) {
        return x >= 0 && x < N && y >= 0 && y < N && render.idObjeto[y * N + x] == selecionado;
    };
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            const Vec3& c = render.cor[y * N + x];
            bool borda = comContorno && selecionado >= 0 && dentro(x, y) &&
                         !(dentro(x - 1, y) && dentro(x + 1, y) && dentro(x, y - 1) && dentro(x, y + 1));
            pixelsTela[y * N + x] = borda ? COR_DESTAQUE : ::Color{canal(c.x), canal(c.y), canal(c.z), 255};
        }
}

// 6: grava a imagem do ray casting em renders/, sem o contorno da seleção
void Interface::salvarImagem() {
    salvarPendente = false;
    montarPixels(false);
    ::Image img = {pixelsTela.data(), TAM_IMAGEM, TAM_IMAGEM, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    std::string nome;
    int n = 1;
    do nome = TextFormat("renders/render_%03d.png", n++); while (FileExists(nome.c_str()));
    mensagem = ExportImage(img, nome.c_str()) ? "Imagem salva em " + nome : "Não consegui salvar a imagem.";
}

} // namespace cg
