#include "render/renderizador.h"
#include "render/raycaster.h"

#include <chrono>

// std::thread só existe em compiladores com suporte a threads
// (MinGW-w64, Linux, macOS). No MinGW antigo o render usa 1 núcleo.
#if defined(_GLIBCXX_HAS_GTHREADS) || defined(_MSC_VER)
#include <thread>
#define CG_TEM_THREADS 1
#endif

namespace cg {

Renderizador::Renderizador(int l, int a) : largura(l), altura(a) {
    cor.assign((size_t)l * a, Vec3());
    idObjeto.assign((size_t)l * a, -1);
}

void Renderizador::reiniciar() {
    etapa = 0;
    linha = 0;
    segundosGastos = 0;
}

int Renderizador::numeroDeThreads() {
#ifdef CG_TEM_THREADS
    unsigned n = std::thread::hardware_concurrency();
    return n == 0 ? 4 : (int)n;
#else
    return 1;
#endif
}

float Renderizador::progresso() const {
    if (concluido()) return 1.0f;
    int passo = (etapa == 0) ? 4 : 1;
    int linhasEtapa = (altura + passo - 1) / passo;
    float feitas = (float)(linha / passo) / linhasEtapa;
    return (etapa + feitas) / totalEtapas();
}

void Renderizador::renderizarLinha(const Cena& cena, const Camera& camera, int y) {
    if (etapa == 0) {
        // prévia: um raio no centro de cada bloco 4x4, copiado para o bloco todo
        for (int x = 0; x < largura; x += 4) {
            int id;
            Vec3 c = corDoRaio(cena, camera.gerarRaio(x + 2.0, y + 2.0, largura, altura), &id);
            for (int by = y; by < y + 4 && by < altura; by++)
                for (int bx = x; bx < x + 4 && bx < largura; bx++) {
                    cor[(size_t)by * largura + bx] = c;
                    idObjeto[(size_t)by * largura + bx] = id;
                }
        }
    } else if (etapa == 1) {
        // final: um raio pelo centro de cada pixel
        for (int x = 0; x < largura; x++) {
            int id;
            cor[(size_t)y * largura + x] = corDoRaio(cena, camera.gerarRaio(x + 0.5, y + 0.5, largura, altura), &id);
            idObjeto[(size_t)y * largura + x] = id;
        }
    } else {
        // antisserrilhamento: média de 4 raios espalhados dentro do pixel
        static const double desloc[4][2] = {{0.25, 0.25}, {0.75, 0.25}, {0.25, 0.75}, {0.75, 0.75}};
        for (int x = 0; x < largura; x++) {
            Vec3 soma;
            for (int s = 0; s < 4; s++)
                soma += corDoRaio(cena, camera.gerarRaio(x + desloc[s][0], y + desloc[s][1], largura, altura));
            cor[(size_t)y * largura + x] = soma * 0.25;
        }
    }
}

bool Renderizador::trabalhar(const Cena& cena, const Camera& camera, double segundos) {
    if (concluido()) return false;
    auto inicio = std::chrono::steady_clock::now();
    int nThreads = numeroDeThreads();

    while (!concluido()) {
        int passo = (etapa == 0) ? 4 : 1;

        // pega um lote de linhas e divide entre as threads
        std::vector<int> lote;
        for (int k = 0; k < nThreads * 2 && linha < altura; k++, linha += passo)
            lote.push_back(linha);

#ifdef CG_TEM_THREADS
        std::vector<std::thread> threads;
        for (int t = 0; t < nThreads; t++) {
            threads.emplace_back([&, t]() {
                for (size_t k = t; k < lote.size(); k += nThreads)
                    renderizarLinha(cena, camera, lote[k]);
            });
        }
        for (auto& th : threads) th.join();
#else
        for (int y : lote) renderizarLinha(cena, camera, y);
#endif

        if (linha >= altura) { etapa++; linha = 0; }

        double gasto = std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();
        if (gasto >= segundos) break;
    }
    segundosGastos += std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();
    return concluido();
}

void Renderizador::renderizarTudo(const Cena& cena, const Camera& camera) {
    reiniciar();
    while (!concluido()) trabalhar(cena, camera, 1e9);
}

} // namespace cg
