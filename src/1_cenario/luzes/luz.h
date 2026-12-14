// ===========================================================================
//  luz.h - Fontes luminosas (requisito 1.5)
//
//    1.5.1 LuzPontual    - posição; brilha em todas as direções     (pontual.cpp)
//    1.5.2 LuzSpot       - posição + direção + ângulo de abertura   (spot.cpp)
//    1.5.3 LuzDirecional - só direção, fonte "no infinito"          (direcional.cpp)
//    1.5.4 LuzAmbiente   - ilumina tudo igualmente (Ia)
//
//  Cada luz responde: "para este ponto, de que direção vem a luz,
//  a que distância está a fonte e com que intensidade (RGB)?"
// ===========================================================================
#pragma once

#include "matematica/vetor.h"

namespace cg {

struct LuzAmbiente {
    Vec3 intensidade = Vec3(0.15, 0.15, 0.15);
    bool ligada = true;
};

struct Iluminacao {
    Vec3 direcaoParaLuz;   // vetor unitário l, do ponto até a luz
    double distancia;      // até a fonte (infinita na direcional)
    Vec3 intensidade;      // intensidade que chega no ponto (0 se não chega)
};

class Luz {
public:
    Vec3 intensidade = Vec3(1, 1, 1);
    bool ligada = true;

    virtual ~Luz() {}
    // devolve false se a luz não alcança o ponto (ex.: fora do cone do spot)
    virtual bool iluminar(const Vec3& ponto, Iluminacao& saida) const = 0;
};

class LuzPontual : public Luz {
public:
    Vec3 posicao;
    bool iluminar(const Vec3& ponto, Iluminacao& saida) const override;
};

class LuzSpot : public Luz {
public:
    Vec3 posicao;
    Vec3 direcao = Vec3(0, -1, 0);   // para onde o spot aponta
    double aberturaGraus = 40;       // ângulo entre o eixo e a borda do cone de luz
    double suavidade = 0.25;         // fração da abertura usada para esmaecer a borda
    bool iluminar(const Vec3& ponto, Iluminacao& saida) const override;
};

class LuzDirecional : public Luz {
public:
    Vec3 direcao = Vec3(0, -1, 0);   // sentido em que a luz VIAJA
    bool iluminar(const Vec3& ponto, Iluminacao& saida) const override;
};

} // namespace cg
