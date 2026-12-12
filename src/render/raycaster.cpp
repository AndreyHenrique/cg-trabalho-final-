#include "render/raycaster.h"

namespace cg {

Vec3 corDoFundo(const Cena& cena, const Raio& raio) {
    double t = 0.5 * (normalizar(raio.direcao).y + 1.0);   // 0 olhando para baixo, 1 para cima
    return misturar(cena.corFundoBase, cena.corFundoTopo, t);
}

Vec3 corDoRaio(const Cena& cena, const Raio& raio, int* indiceObjeto) {
    Acerto a;
    if (!cena.intersectar(raio, a)) {
        if (indiceObjeto) *indiceObjeto = -1;
        return corDoFundo(cena, raio);
    }
    if (indiceObjeto) *indiceObjeto = a.indiceObjeto;

    const Material& mat = *a.material;
    Vec3 n = a.normal;
    Vec3 v = normalizar(-raio.direcao);           // do ponto para o observador
    if (produtoEscalar(n, v) < 0) n = -n;         // usa o lado da superfície que vemos

    // cor difusa/ambiente: da textura (se houver) ou do material
    Vec3 kd = mat.kd, ka = mat.ka;
    if (mat.textura) {
        Vec3 corTex = mat.textura->amostrar(a.u, a.v);
        kd = corTex;
        ka = multiplicarCor(corTex, mat.ka);      // ka funciona como "quanto" da textura no ambiente
    }

    // termo ambiente + emissão
    Vec3 cor = mat.emissao;
    if (cena.ambiente.ligada)
        cor += multiplicarCor(ka, cena.ambiente.intensidade);

    // ponto levemente afastado da superfície para os raios de sombra
    Vec3 pontoSombra = a.ponto + n * 1e-4;

    for (const auto& luzPtr : cena.luzes) {
        const Luz& luz = *luzPtr;
        if (!luz.ligada) continue;

        Iluminacao il;
        if (!luz.iluminar(a.ponto, il)) continue;          // ex.: fora do cone do spot

        Vec3 l = il.direcaoParaLuz;
        double nl = produtoEscalar(n, l);
        if (nl <= 0) continue;                             // luz atrás da superfície

        // SOMBRA: há algum objeto entre o ponto e a luz?
        if (cena.sombrasLigadas && cena.bloqueado(Raio(pontoSombra, l), il.distancia))
            continue;

        // difusa (Lambert)
        cor += multiplicarCor(kd, il.intensidade) * nl;

        // especular (Phong): r = 2(n·l)n - l
        Vec3 r = refletir(l, n);
        double rv = produtoEscalar(r, v);
        if (rv > 0)
            cor += multiplicarCor(mat.ks, il.intensidade) * std::pow(rv, mat.brilho);
    }
    return cor;
}

int pick(const Cena& cena, const Camera& camera, double px, double py, int largura, int altura) {
    Raio r = camera.gerarRaio(px, py, largura, altura);
    Acerto a;
    if (cena.intersectar(r, a)) return a.indiceObjeto;
    return -1;
}

} // namespace cg
