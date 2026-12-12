// ===========================================================================
//  primitiva.h - Classe base das formas geométricas.
//
//  IDEIA PRINCIPAL (como as transformações funcionam no ray casting):
//  Cada primitiva existe em um espaço LOCAL "canônico" e simples:
//     Esfera   -> raio 1, centro na origem
//     Cilindro -> raio 1, eixo Y, de y=0 até y=1 (com tampas)
//     Cone     -> base de raio 1 em y=0, vértice em (0,1,0) (com base)
//     Malha    -> triângulos já nas coordenadas que você quiser
//
//  A posição/tamanho/orientação no mundo vem de uma matriz M (Objeto/Parte).
//  Para intersectar, levamos o RAIO para o espaço local com M⁻¹,
//  intersectamos com a forma simples e levamos a normal de volta com (M⁻¹)ᵀ.
//  Assim QUALQUER transformação (inclusive cisalhamento e espelho) funciona
//  em qualquer primitiva.
// ===========================================================================
#pragma once

#include <memory>
#include "matematica/raio.h"

namespace cg {

// Resultado de uma interseção no espaço local
struct AcertoLocal {
    double t = 0;      // distância paramétrica no raio
    Vec3 normal;       // normal no espaço local (não precisa estar normalizada)
    double u = 0, v = 0; // coordenadas de textura
};

class Primitiva {
public:
    virtual ~Primitiva() {}

    virtual const char* tipo() const = 0;   // "Esfera", "Cilindro", ...

    // Procura a interseção mais próxima com t em (tMin, tMax).
    virtual bool intersectar(const Raio& raioLocal, double tMin, double tMax,
                             AcertoLocal& acerto) const = 0;

    // Caixa alinhada aos eixos que envolve a forma (espaço local)
    virtual void caixaLocal(Vec3& minimo, Vec3& maximo) const = 0;

    // Cópia independente (usada ao duplicar objetos)
    virtual std::unique_ptr<Primitiva> clonar() const = 0;
};

} // namespace cg
