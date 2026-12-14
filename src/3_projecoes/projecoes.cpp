#include "3_projecoes/projecoes.h"

namespace cg {

Raio gerarRaio(const Camera& c, double px, double py, int largura, int altura) {
    Vec3 i, j, k;
    c.base(i, j, k);

    // ponto (x, y) na janela, em coordenadas de câmera (linha 0 é o topo)
    double x = c.xmin + (c.xmax - c.xmin) * (px / largura);
    double y = c.ymax - (c.ymax - c.ymin) * (py / altura);

    // 3.1 PERSPECTIVA: todos os raios saem do eye e passam pela janela
    if (c.projecao == PERSPECTIVA)
        return Raio(c.eye, normalizar(i * x + j * y - k * c.d));

    // Projeções paralelas: todos os raios têm a mesma direção.
    Vec3 direcao = -k;                          // 3.2 ORTOGRÁFICA: perpendicular ao plano
    if (c.projecao == OBLIQUA) {                // 3.3 OBLÍQUA: inclinada em relação ao plano
        // um ponto a uma profundidade p atrás do plano aparece deslocado de
        // (fator·p·cos α, fator·p·sen α) na imagem
        double a = grausParaRadianos(c.obliquaAngulo);
        direcao = normalizar(-k - i * (c.obliquaFator * std::cos(a)) - j * (c.obliquaFator * std::sin(a)));
    }

    // O plano de projeção passa pelo 'at', e a janela é ampliada até ele
    // (escala = |eye - at| / d) para manter o enquadramento da perspectiva.
    double distancia = norma(c.eye - c.at);
    Vec3 pontoNoPlano = c.at + (i * x + j * y) * (distancia / c.d);

    // o raio começa na altura do eye, para ver também o que está antes do plano
    Vec3 origem = pontoNoPlano - direcao * (distancia / produtoEscalar(direcao, -k));
    return Raio(origem, direcao);
}

void zoom(Camera& c, double fator) {
    double cx = (c.xmin + c.xmax) / 2, cy = (c.ymin + c.ymax) / 2;
    c.xmin = cx + (c.xmin - cx) * fator; c.xmax = cx + (c.xmax - cx) * fator;
    c.ymin = cy + (c.ymin - cy) * fator; c.ymax = cy + (c.ymax - cy) * fator;
}

} // namespace cg
