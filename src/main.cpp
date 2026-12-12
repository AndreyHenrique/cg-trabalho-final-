// ===========================================================================
//  Trabalho final de Computação Gráfica I - "Mesa de Xadrez"
//  Imagem gerada por ray casting próprio; raylib/raygui só para a janela.
//
//  Por onde começar a ler o código:
//    1. src/cena/cena_xadrez.cpp   - o que existe na cena
//    2. src/render/raycaster.cpp   - como a cor de cada pixel é calculada
//    3. src/camera/camera.cpp      - como os raios são gerados
//    4. src/geometria/*.cpp        - interseção raio x esfera/cilindro/cone/malha
//    5. src/matematica/transformacoes.cpp - matrizes das transformações
//    6. src/ui/interface.cpp       - a janela e os controles
//
//  Uso sem janela (gera só o PNG):
//    xadrez.exe --salvar renders/teste.png [--camera padrao|1|2|3]
//               [--projecao perspectiva|ortografica|obliqua] [--aa] [--tamanho 800]
// ===========================================================================
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>
#include "raylib.h"
#include "ui/interface.h"
#include "cena/cena_xadrez.h"
#include "render/renderizador.h"

static int renderizarParaArquivo(int argc, char** argv) {
    std::string arquivo = "renders/render.png", cam = "padrao", proj = "perspectiva";
    bool aa = false;
    int tamanho = 600;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "--salvar" && i + 1 < argc) arquivo = argv[++i];
        else if (a == "--camera" && i + 1 < argc) cam = argv[++i];
        else if (a == "--projecao" && i + 1 < argc) proj = argv[++i];
        else if (a == "--tamanho" && i + 1 < argc) tamanho = std::atoi(argv[++i]);
        else if (a == "--aa") aa = true;
    }

    SetTraceLogLevel(LOG_WARNING);
    cg::Cena cena;
    cg::montarCenaXadrez(cena);
    cg::Camera camera = cam == "1" ? cg::cameraUmPontoDeFuga()
                      : cam == "2" ? cg::cameraDoisPontosDeFuga()
                      : cam == "3" ? cg::cameraTresPontosDeFuga()
                      : cg::cameraPadrao();
    if (proj == "ortografica") camera.projecao = cg::ORTOGRAFICA;
    if (proj == "obliqua") camera.projecao = cg::OBLIQUA;

    cg::Renderizador r(tamanho, tamanho);
    r.antisserrilhamento = aa;
    r.renderizarTudo(cena, camera);

    Image img = GenImageColor(tamanho, tamanho, BLACK);
    for (int y = 0; y < tamanho; y++)
        for (int x = 0; x < tamanho; x++) {
            const cg::Vec3& c = r.cor[(size_t)y * tamanho + x];
            auto canal = [](double v) { return (unsigned char)(std::fmin(1.0, std::fmax(0.0, v)) * 255 + 0.5); };
            ImageDrawPixel(&img, x, y, Color{canal(c.x), canal(c.y), canal(c.z), 255});
        }
    bool ok = ExportImage(img, arquivo.c_str());
    UnloadImage(img);
    std::printf("%s %s (%dx%d) em %.2f s\n", ok ? "Salvo" : "ERRO ao salvar", arquivo.c_str(),
                tamanho, tamanho, r.tempoTotal());
    return ok ? 0 : 1;
}

int main(int argc, char** argv) {
    for (int i = 1; i < argc; i++)
        if (std::strcmp(argv[i], "--salvar") == 0) return renderizarParaArquivo(argc, argv);

    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(1290, 700, "Mesa de Xadrez - Ray Casting (CG I)");
    SetExitKey(KEY_NULL);           // Esc não fecha o programa (usado para tirar a seleção)
    SetTargetFPS(60);

    cg::Aplicacao app;
    app.iniciar();
    while (!WindowShouldClose()) app.quadro();
    app.finalizar();

    CloseWindow();
    return 0;
}
