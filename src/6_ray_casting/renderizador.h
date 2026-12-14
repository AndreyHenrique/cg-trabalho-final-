// ===========================================================================
//  renderizador.h - Gera a imagem inteira, pixel a pixel (requisito 6)
//
//  Para a interface não travar, a imagem é feita aos poucos, em duas etapas:
//    etapa 0: prévia, com 1 raio a cada bloco de 4x4 pixels
//    etapa 1: imagem final, com a média de 4 raios por pixel (bordas suaves)
//  A cada quadro da janela, trabalhar() avança por alguns milissegundos.
// ===========================================================================
#pragma once

#include <vector>
#include "1_cenario/cena.h"
#include "2_camera/camera.h"

namespace cg {

class Renderizador {
public:
    const int largura, altura;
    std::vector<Vec3> cor;          // cor de cada pixel
    std::vector<int> idObjeto;      // objeto visto em cada pixel (-1 = fundo)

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
