// ===========================================================================
//  renderizador.h - Gera a imagem inteira, pixel a pixel, aos poucos.
//
//  Para a interface não travar, a imagem é feita em duas etapas:
//    etapa 0: prévia rápida, 1 raio a cada bloco de 4x4 pixels
//    etapa 1: imagem final, 1 raio por pixel (ou 4, com antisserrilhamento)
//  A cada quadro da janela, trabalhar() avança por alguns milissegundos.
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
    void trabalhar(const Cena& cena, const Camera& camera, double segundos);
    bool concluido() const { return etapa == 2; }

private:
    int etapa = 0, linha = 0;       // onde o render parou
    void linhaPrevia(const Cena& cena, const Camera& camera, int y);
    void linhaFinal(const Cena& cena, const Camera& camera, int y);
};

} // namespace cg
