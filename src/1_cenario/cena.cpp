#include "1_cenario/cena.h"

namespace cg {

// Distância mínima para o raio não acertar a própria superfície de onde saiu
static const double EPSILON = 1e-4;

Material* Cena::novoMaterial(const std::string& nome, const Vec3& cor, const Vec3& ks, double brilho) {
    Material* m = new Material();
    m->nome = nome;
    m->ka = m->kd = cor;
    m->ks = ks;
    m->brilho = brilho;
    materiais.push_back(std::unique_ptr<Material>(m));
    return m;
}

Objeto* Cena::novoObjeto(const std::string& nome, Material* material) {
    Objeto* o = new Objeto();
    o->nome = nome;
    o->material = material;
    objetos.push_back(std::unique_ptr<Objeto>(o));
    return o;
}

bool Cena::intersectar(const Raio& raio, double tMax, Acerto& acerto) const {
    bool achou = false;
    for (size_t i = 0; i < objetos.size(); i++)
        if (objetos[i]->intersectar(raio, EPSILON, achou ? acerto.t : tMax, acerto)) {
            acerto.indiceObjeto = (int)i;
            achou = true;
        }
    return achou;
}

const Objeto* Cena::foraDoPrimeiroOctante() const {
    const double folga = -1e-9;     // erro de arredondamento
    for (const auto& o : objetos)
        if (o->caixaMin.x < folga || o->caixaMin.y < folga || o->caixaMin.z < folga) return o.get();
    return nullptr;
}

} // namespace cg
