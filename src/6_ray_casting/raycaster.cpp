#include "6_ray_casting/raycaster.h"
#include "4_sombra/sombra.h"

namespace cg {

static const Vec3 COR_DO_FUNDO(0.06, 0.055, 0.075);

Vec3 corDoRaio(const Cena& cena, const Raio& raio, int& indiceObjeto) {
    Acerto a;
    indiceObjeto = -1;
    if (!cena.intersectar(raio, 1e30, a)) return COR_DO_FUNDO;
    indiceObjeto = a.indiceObjeto;

    const Material& mat = *a.material;
    Vec3 n = a.normal;
    Vec3 v = normalizar(-raio.direcao);           // do ponto para o observador
    if (produtoEscalar(n, v) < 0) n = -n;         // usa o lado da superfície que vemos

    // com textura, a cor da imagem multiplica ka e kd
    Vec3 ka = mat.ka, kd = mat.kd;
    if (mat.textura) {
        Vec3 corTextura = mat.textura->amostrar(a.u, a.v);
        ka = multiplicarCor(ka, corTextura);
        kd = multiplicarCor(kd, corTextura);
    }

    // emissão + ambiente
    Vec3 cor = mat.emissao;
    if (cena.ambiente.ligada) cor += multiplicarCor(ka, cena.ambiente.intensidade);

    const Luz* luzes[] = {&cena.pontual, &cena.spot, &cena.direcional};
    for (const Luz* luz : luzes) {
        Iluminacao il;
        if (!luz->ligada || !luz->iluminar(a.ponto, il)) continue;     // ex.: fora do cone do spot

        Vec3 l = il.direcaoParaLuz;
        double nl = produtoEscalar(n, l);
        if (nl <= 0) continue;                                         // luz atrás da superfície
        if (cena.sombras && estaNaSombra(cena, a.ponto, n, il)) continue;

        // difusa (Lambert)
        cor += multiplicarCor(kd, il.intensidade) * nl;

        // especular (Phong): r = 2(n·l)n - l
        double rv = produtoEscalar(refletir(l, n), v);
        if (rv > 0) cor += multiplicarCor(mat.ks, il.intensidade) * std::pow(rv, mat.brilho);
    }
    return cor;
}

} // namespace cg
