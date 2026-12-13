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
// ===========================================================================
#include "raylib.h"
#include "ui/interface.h"

int main() {
    InitWindow(1290, 700, "Mesa de Xadrez - Ray Casting (CG I)");
    SetExitKey(KEY_NULL);           // Esc não fecha o programa sem querer
    SetTargetFPS(60);

    cg::Aplicacao app;
    app.iniciar();
    while (!WindowShouldClose()) app.quadro();
    app.finalizar();

    CloseWindow();
    return 0;
}
