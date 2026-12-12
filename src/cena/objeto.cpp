#include "cena/objeto.h"

#include <cstdio>
#include <map>
#include "geometria/esfera.h"
#include "geometria/cilindro.h"
#include "geometria/cone.h"

namespace cg {

void Objeto::adicionarParte(std::unique_ptr<Primitiva> forma, const Mat4& base, Material* m) {
    Parte p;
    p.forma = std::move(forma);
    p.base = base;
    p.material = m;
    partes.push_back(std::move(p));
    atualizar();
}

// Esfera unitária  ->  escala(raio)  ->  translada para o centro
void Objeto::adicionarEsfera(const Vec3& centro, double raio, Material* m) {
    adicionarElipsoide(centro, Vec3(raio, raio, raio), m);
}

void Objeto::adicionarElipsoide(const Vec3& centro, const Vec3& raios, Material* m) {
    Mat4 base = translacao(centro) * escala(raios.x, raios.y, raios.z);
    adicionarParte(std::unique_ptr<Primitiva>(new Esfera()), base, m);
}

// Cilindro unitário -> escala(raio, altura, raio) -> gira Y até o eixo -> translada
void Objeto::adicionarCilindro(const Vec3& centroBase, const Vec3& eixo, double raio, double altura, Material* m) {
    Mat4 base = translacao(centroBase) * alinharEixoYCom(eixo) * escala(raio, altura, raio);
    adicionarParte(std::unique_ptr<Primitiva>(new Cilindro()), base, m);
}

void Objeto::adicionarCone(const Vec3& centroBase, const Vec3& eixo, double raio, double altura, Material* m) {
    Mat4 base = translacao(centroBase) * alinharEixoYCom(eixo) * escala(raio, altura, raio);
    adicionarParte(std::unique_ptr<Primitiva>(new Cone()), base, m);
}

// A malha já vem com os vértices nas coordenadas do mundo
void Objeto::adicionarMalha(std::unique_ptr<Malha> malha, Material* m) {
    adicionarParte(std::move(malha), Mat4(), m);
}

void Objeto::aplicar(const Mat4& T) {
    transformacao = T * transformacao;
    atualizar();
}

void Objeto::fixarEstadoInicial() { transformacaoInicial = transformacao; }

void Objeto::restaurar() {
    transformacao = transformacaoInicial;
    atualizar();
}

void Objeto::atualizar() {
    caixaMin = Vec3(1e30, 1e30, 1e30);
    caixaMax = Vec3(-1e30, -1e30, -1e30);
    for (Parte& p : partes) {
        p.mundo = transformacao * p.base;
        p.inversa = p.mundo.inversa();
        p.matrizNormal = p.inversa.transposta();   // normais usam (M⁻¹)ᵀ

        // leva os 8 cantos da caixa local para o mundo
        Vec3 mn, mx;
        p.forma->caixaLocal(mn, mx);
        for (int i = 0; i < 8; i++) {
            Vec3 canto((i & 1) ? mx.x : mn.x, (i & 2) ? mx.y : mn.y, (i & 4) ? mx.z : mn.z);
            Vec3 w = p.mundo.aplicarEmPonto(canto);
            caixaMin = minimo(caixaMin, w);
            caixaMax = maximo(caixaMax, w);
        }
    }
}

bool Objeto::raioTocaCaixa(const Raio& r, double tMax) const {
    double t0 = 0, t1 = tMax;
    for (int i = 0; i < 3; i++) {
        double o = r.origem[i], d = r.direcao[i];
        if (std::fabs(d) < 1e-14) {
            if (o < caixaMin[i] || o > caixaMax[i]) return false;
            continue;
        }
        double ta = (caixaMin[i] - o) / d, tb = (caixaMax[i] - o) / d;
        if (ta > tb) { double tmp = ta; ta = tb; tb = tmp; }
        t0 = std::fmax(t0, ta);
        t1 = std::fmin(t1, tb);
        if (t0 > t1) return false;
    }
    return true;
}

bool Objeto::intersectar(const Raio& raio, double tMin, double tMax, Acerto& acerto) const {
    if (!raioTocaCaixa(raio, tMax)) return false;

    bool achou = false;
    double melhor = tMax;
    for (const Parte& p : partes) {
        // raio no espaço local da parte. A direção NÃO é normalizada,
        // por isso o t encontrado vale tanto no espaço local quanto no mundo.
        Raio local(p.inversa.aplicarEmPonto(raio.origem), p.inversa.aplicarEmVetor(raio.direcao));
        AcertoLocal al;
        if (!p.forma->intersectar(local, tMin, melhor, al)) continue;

        melhor = al.t;
        achou = true;
        acerto.t = al.t;
        acerto.ponto = raio.ponto(al.t);
        acerto.normal = normalizar(p.matrizNormal.aplicarEmVetor(al.normal));
        acerto.u = al.u;
        acerto.v = al.v;
        acerto.material = p.material ? p.material : material;
        acerto.emissivaSemSombra = !projetaSombra;
    }
    return achou;
}

std::unique_ptr<Objeto> Objeto::clonar() const {
    std::unique_ptr<Objeto> c(new Objeto());
    c->nome = nome;
    c->material = material;
    c->transformacao = transformacao;
    c->transformacaoInicial = transformacao;
    c->projetaSombra = projetaSombra;
    for (const Parte& p : partes) {
        Parte np;
        np.forma = p.forma->clonar();
        np.base = p.base;
        np.material = p.material;
        c->partes.push_back(std::move(np));
    }
    c->atualizar();
    return c;
}

std::string Objeto::resumoPartes() const {
    std::map<std::string, int> cont;
    for (const Parte& p : partes) cont[p.forma->tipo()]++;
    std::string s;
    for (auto& kv : cont) {
        if (!s.empty()) s += ", ";
        char num[16];
        std::snprintf(num, sizeof num, "%d ", kv.second);
        s += num + kv.first;
    }
    return s;
}

} // namespace cg
