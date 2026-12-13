#include "cena/cena.h"

namespace cg {

// Distância mínima para evitar que o raio acerte a própria superfície de onde saiu
static const double EPSILON = 1e-4;

Material* Cena::novoMaterial(const std::string& nome, const Vec3& cor, const Vec3& ks, double brilho,
                             const Textura* textura) {
    Material* m = new Material();
    m->nome = nome;
    m->ka = m->kd = cor;
    m->ks = ks;
    m->brilho = brilho;
    m->textura = textura;
    materiais.push_back(std::unique_ptr<Material>(m));
    return m;
}

Textura* Cena::carregarTextura(const std::string& arquivo) {
    Textura* t = new Textura();
    t->carregar(arquivo);
    texturas.push_back(std::unique_ptr<Textura>(t));
    return t;
}

Objeto* Cena::novoObjeto(const std::string& nome, Material* material) {
    Objeto* o = new Objeto();
    o->nome = nome;
    o->material = material;
    objetos.push_back(std::unique_ptr<Objeto>(o));
    return o;
}

bool Cena::intersectar(const Raio& raio, Acerto& acerto) const {
    bool achou = false;
    double melhor = 1e30;
    for (size_t i = 0; i < objetos.size(); i++) {
        Acerto a;
        if (objetos[i]->intersectar(raio, EPSILON, melhor, a)) {
            melhor = a.t;
            acerto = a;
            acerto.indiceObjeto = (int)i;
            achou = true;
        }
    }
    return achou;
}

bool Cena::bloqueado(const Raio& raio, double distanciaMax) const {
    for (const auto& o : objetos) {
        if (!o->projetaSombra) continue;
        Acerto a;
        if (o->intersectar(raio, EPSILON, distanciaMax, a)) return true;
    }
    return false;
}

bool Cena::tudoNoPrimeiroOctante(std::string* nomeFora) const {
    for (const auto& o : objetos) {
        if (o->caixaMin.x < -1e-9 || o->caixaMin.y < -1e-9 || o->caixaMin.z < -1e-9) {
            if (nomeFora) *nomeFora = o->nome;
            return false;
        }
    }
    return true;
}

int Cena::indiceDoMaterial(const Material* m) const {
    for (size_t i = 0; i < materiais.size(); i++)
        if (materiais[i].get() == m) return (int)i;
    return -1;
}

} // namespace cg
