#include "4_sombra/sombra.h"

namespace cg {

bool estaNaSombra(const Cena& cena, const Vec3& ponto, const Vec3& n, const Iluminacao& luz) {
    // a origem sai um pouco da superfície, para ela não fazer sombra em si mesma
    Raio raio(ponto + n * 1e-4, luz.direcaoParaLuz);
    Acerto a;
    for (const auto& o : cena.objetos)
        if (o->projetaSombra && o->intersectar(raio, 1e-4, luz.distancia, a)) return true;
    return false;
}

} // namespace cg
