#include "1_cenario/objetos/objeto.h"

#include <map>
#include "1_cenario/objetos/esfera.h"
#include "1_cenario/objetos/cilindro.h"
#include "1_cenario/objetos/cone.h"
#include "1_cenario/objetos/malha.h"

namespace cg {

// ---------------------------------------------------------------------------
//  Montagem: forma unitária -> escala -> translação até a posição no mundo
// ---------------------------------------------------------------------------
void Objeto::adicionarEsfera(const Vec3& c, double raio, Material* m) {
    adicionarParte(new Esfera(), translacao(c) * escala(Vec3(raio, raio, raio)), m);
}

void Objeto::adicionarCilindro(const Vec3& base, double raio, double altura, Material* m) {
    adicionarParte(new Cilindro(), translacao(base) * escala(Vec3(raio, altura, raio)), m);
}

void Objeto::adicionarCone(const Vec3& base, double raio, double altura, Material* m) {
    adicionarParte(new Cone(), translacao(base) * escala(Vec3(raio, altura, raio)), m);
}

// Os vértices da malha já estão em coordenadas do mundo
void Objeto::adicionarCaixa(const Vec3& minimo, const Vec3& maximo, Material* m, double tamanhoTextura) {
    Malha* malha = new Malha();
    malha->adicionarCaixa(minimo, maximo, tamanhoTextura);
    adicionarParte(malha, Mat4(), m);
}

void Objeto::adicionarParte(Primitiva* forma, const Mat4& base, Material* m) {
    Parte p;
    p.forma.reset(forma);
    p.base = base;
    p.material = m;
    partes.push_back(std::move(p));

    atualizar();                    // ainda sem ajustes: caixa do objeto original
    centro = (caixaMin + caixaMax) * 0.5;
    centroBase = Vec3(centro.x, caixaMin.y, centro.z);
}

void Objeto::atualizar() {
    transformacao = ajustes.matriz(centro, centroBase);
    caixaMin = Vec3(1e30, 1e30, 1e30);
    caixaMax = Vec3(-1e30, -1e30, -1e30);
    for (Parte& p : partes) {
        Mat4 mundo = transformacao * p.base;
        p.inversa = mundo.inversa();
        p.matrizNormal = p.inversa.transposta();   // normais usam (M⁻¹)ᵀ

        // leva os 8 cantos da caixa local para o mundo
        Vec3 mn, mx;
        p.forma->caixaLocal(mn, mx);
        for (int i = 0; i < 8; i++) {
            Vec3 canto((i & 1) ? mx.x : mn.x, (i & 2) ? mx.y : mn.y, (i & 4) ? mx.z : mn.z);
            Vec3 w = mundo.aplicarEmPonto(canto);
            caixaMin = minimo(caixaMin, w);
            caixaMax = maximo(caixaMax, w);
        }
    }
}

// ---------------------------------------------------------------------------
//  Ray casting
// ---------------------------------------------------------------------------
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
    }
    return achou;
}

std::string Objeto::resumoPartes() const {
    std::map<std::string, int> contagem;
    for (const Parte& p : partes) contagem[p.forma->tipo()]++;
    std::string s;
    for (auto& c : contagem) {
        if (!s.empty()) s += ", ";
        s += std::to_string(c.second) + " " + c.first + (c.second > 1 ? "s" : "");
    }
    return s;
}

} // namespace cg
