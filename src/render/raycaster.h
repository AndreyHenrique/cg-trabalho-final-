// ===========================================================================
//  raycaster.h - O coração do trabalho (requisitos 4 e 6).
//
//  Para cada pixel:
//    1) a câmera gera um raio
//    2) a cena devolve o primeiro objeto atingido
//    3) calculamos a cor com o modelo de Phong, somando cada luz:
//         I = ka·Ia + Σ [ kd·Il·max(0, n·l) + ks·Il·max(0, r·v)^m ]
//       Uma luz só contribui se o "raio de sombra" (ponto -> luz) não for
//       bloqueado por outro objeto: é assim que a sombra aparece.
// ===========================================================================
#pragma once

#include "cena/cena.h"
#include "camera/camera.h"

namespace cg {

// Cor vista por um raio. 'indiceObjeto' recebe o objeto atingido (-1 = fundo).
Vec3 corDoRaio(const Cena& cena, const Raio& raio, int* indiceObjeto = nullptr);

// Cor do fundo (gradiente) na direção do raio
Vec3 corDoFundo(const Cena& cena, const Raio& raio);

// Função de PICK (requisito 5.1): qual objeto está no pixel (px, py)? (-1 = nenhum)
int pick(const Cena& cena, const Camera& camera, double px, double py, int largura, int altura);

} // namespace cg
