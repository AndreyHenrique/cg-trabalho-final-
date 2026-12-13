#include "render/renderizador.h"
#include "render/raycaster.h"

#include <chrono>

namespace cg {

Renderizador::Renderizador(int l, int a)
    : largura(l), altura(a), cor((size_t)l * a), idObjeto((size_t)l * a, -1) {}

void Renderizador::reiniciar() { etapa = 0; linha = 0; }

// Um raio no centro de cada bloco 4x4, copiado para o bloco todo
void Renderizador::linhaPrevia(const Cena& cena, const Camera& camera, int y) {
    for (int x = 0; x < largura; x += 4) {
        int id;
        Vec3 c = corDoRaio(cena, camera.gerarRaio(x + 2.0, y + 2.0, largura, altura), &id);
        for (int by = y; by < y + 4 && by < altura; by++)
            for (int bx = x; bx < x + 4 && bx < largura; bx++) {
                cor[by * largura + bx] = c;
                idObjeto[by * largura + bx] = id;
            }
    }
}

// Um raio pelo centro do pixel, ou a média de 4 raios espalhados dentro dele
void Renderizador::linhaFinal(const Cena& cena, const Camera& camera, int y) {
    static const double desloc[4][2] = {{0.25, 0.25}, {0.75, 0.25}, {0.25, 0.75}, {0.75, 0.75}};
    for (int x = 0; x < largura; x++) {
        int i = y * largura + x;
        if (!antisserrilhamento) {
            cor[i] = corDoRaio(cena, camera.gerarRaio(x + 0.5, y + 0.5, largura, altura), &idObjeto[i]);
        } else {
            Vec3 soma;
            for (auto& d : desloc)
                soma += corDoRaio(cena, camera.gerarRaio(x + d[0], y + d[1], largura, altura), &idObjeto[i]);
            cor[i] = soma / 4;
        }
    }
}

void Renderizador::trabalhar(const Cena& cena, const Camera& camera, double segundos) {
    auto inicio = std::chrono::steady_clock::now();
    while (!concluido()) {
        if (etapa == 0) { linhaPrevia(cena, camera, linha); linha += 4; }
        else            { linhaFinal(cena, camera, linha);  linha += 1; }
        if (linha >= altura) { etapa++; linha = 0; }

        std::chrono::duration<double> gasto = std::chrono::steady_clock::now() - inicio;
        if (gasto.count() >= segundos) break;
    }
}

} // namespace cg
