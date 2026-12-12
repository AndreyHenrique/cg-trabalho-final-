#include "camera/camera.h"

namespace cg {

void Camera::base(Vec3& i, Vec3& j, Vec3& k) const {
    k = normalizar(eye - at);
    Vec3 vup = up - eye;
    i = produtoVetorial(vup, k);
    if (norma(i) < 1e-9)                       // vup paralelo à visada: escolhe outro
        i = produtoVetorial(Vec3(0, 0, 1), k);
    i = normalizar(i);
    j = produtoVetorial(k, i);
}

Raio Camera::gerarRaio(double px, double py, int largura, int altura) const {
    Vec3 i, j, k;
    base(i, j, k);

    // ponto (x, y) na janela, em coordenadas de câmera
    double x = xmin + (xmax - xmin) * (px / largura);
    double y = ymax - (ymax - ymin) * (py / altura);    // linha 0 é o topo

    if (projecao == PERSPECTIVA) {
        // todos os raios saem do eye e passam pelo ponto (x, y, -d) da janela
        Vec3 direcao = i * x + j * y - k * d;
        return Raio(eye, normalizar(direcao));
    }

    // Projeções paralelas: os raios não saem de um único ponto.
    // O plano de projeção passa pelo 'at', e a janela é ampliada até esse
    // plano para manter um enquadramento parecido com o da perspectiva:
    //   escala = |eye - at| / d
    double distancia = norma(eye - at);
    double escalaJanela = distancia / d;
    Vec3 pontoNoPlano = at + i * (x * escalaJanela) + j * (y * escalaJanela);

    Vec3 direcao;
    if (projecao == ORTOGRAFICA) {
        // raios paralelos e perpendiculares ao plano de projeção
        direcao = -k;
    } else {
        // OBLÍQUA: raios paralelos, mas inclinados em relação ao plano.
        // Um ponto a uma profundidade p atrás do plano aparece deslocado de
        // (fator·p·cos α, fator·p·sen α) na imagem.
        double a = grausParaRadianos(obliquaAngulo);
        direcao = normalizar(-k - i * (obliquaFator * std::cos(a)) - j * (obliquaFator * std::sin(a)));
    }
    // o raio começa "atrás" do plano, a uma distância parecida com a do eye,
    // para que objetos entre o eye e o plano também apareçam
    Vec3 origem = pontoNoPlano - direcao * (distancia / produtoEscalar(direcao, -k));
    return Raio(origem, direcao);
}

// Muda o tamanho da janela mantendo o centro dela no lugar
void Camera::zoom(double fator) {
    double cx = (xmin + xmax) / 2, cy = (ymin + ymax) / 2;
    xmin = cx + (xmin - cx) * fator; xmax = cx + (xmax - cx) * fator;
    ymin = cy + (ymin - cy) * fator; ymax = cy + (ymax - cy) * fator;
}

} // namespace cg
