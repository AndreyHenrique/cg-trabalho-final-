// ===========================================================================
//  Trabalho final de Computação Gráfica I - "Xeque-mate"
//  Imagem gerada por ray casting próprio; raylib/raygui só para a janela.
//
//  As pastas de src/ seguem os requisitos do trabalho:
//    1_cenario/         objetos, materiais, textura, transformações e luzes
//    2_camera/          eye, at, up, distância focal e janela
//    3_projecoes/       perspectiva, ortográfica, oblíqua e pontos de fuga
//    4_sombra/          raio de sombra
//    5_interatividade/  pick e interface gráfica
//    6_ray_casting/     cor de cada pixel (Phong) e geração da imagem
//    matematica/        vetor, matriz 4x4 e raio, usados por todas as outras
// ===========================================================================
#include "raylib.h"
#include "5_interatividade/interface/interface.h"

int main() {
    InitWindow(1290, 720, "Xeque-mate - Ray Casting (CG I)");
    SetExitKey(KEY_NULL);           // Esc cancela a digitação, não fecha o programa
    SetTargetFPS(60);
    {
        cg::Interface programa;
        while (!WindowShouldClose()) programa.quadro();
    }                               // libera a interface antes de fechar a janela
    CloseWindow();
    return 0;
}
