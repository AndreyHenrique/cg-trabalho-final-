// ===========================================================================
//  renderizador.h - Gera a imagem inteira, pixel a pixel, aos poucos.
//
//  Para a interface não travar, a imagem é feita em etapas:
//    1ª passada: 1 raio a cada bloco de 4x4 pixels (prévia rápida)
//    2ª passada: 1 raio por pixel (imagem final)
//    3ª passada: (opcional) 4 raios por pixel = antisserrilhamento
//  A cada quadro da janela, trabalhar() avança por alguns milissegundos.
//  Se o compilador tiver std::thread, as linhas são divididas entre os núcleos.
// ===========================================================================
#pragma once

#include <vector>
#include "cena/cena.h"
#include "camera/camera.h"

namespace cg {

class Renderizador {
public:
    int largura, altura;
    std::vector<Vec3> cor;          // cor de cada pixel
    std::vector<int> idObjeto;      // objeto visto em cada pixel (-1 = fundo)
    bool antisserrilhamento = false;

    Renderizador(int largura, int altura);

    void reiniciar();               // chame sempre que a cena ou a câmera mudar
    // Trabalha até 'segundos'; devolve true se a imagem ficou pronta agora.
    bool trabalhar(const Cena& cena, const Camera& camera, double segundos);

    bool concluido() const { return etapa >= totalEtapas(); }
    float progresso() const;        // 0..1
    double tempoTotal() const { return segundosGastos; }
    static int numeroDeThreads();

    // Renderiza a imagem inteira de uma vez (sem prévia)
    void renderizarTudo(const Cena& cena, const Camera& camera);

private:
    int etapa = 0;                  // 0 = prévia, 1 = final, 2 = antisserrilhamento
    int linha = 0;
    double segundosGastos = 0;

    int totalEtapas() const { return antisserrilhamento ? 3 : 2; }
    void renderizarLinha(const Cena& cena, const Camera& camera, int y);
};

} // namespace cg
