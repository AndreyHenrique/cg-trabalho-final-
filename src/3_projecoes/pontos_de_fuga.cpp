// Requisito 3.1.2 - Como posicionar a câmera para ter 1, 2 ou 3 pontos de fuga.
//
// As arestas da mesa e do tabuleiro são paralelas aos eixos x, y e z. Arestas
// paralelas ao plano da janela continuam paralelas na imagem; as outras
// convergem para um ponto de fuga. Então basta contar quantos eixos "furam"
// o plano da janela, ou seja, quantos componentes de (eye - at) não são zero.
#include "3_projecoes/projecoes.h"

namespace cg {

static Camera olhar(const Vec3& eye, const Vec3& at) {
    Camera c;
    c.eye = eye;
    c.at = at;
    c.up = eye + Vec3(0, 1, 0);
    return c;
}

// Na visada horizontal a mesa fica abaixo do centro: a janela é deslocada
// para baixo (em vez de inclinar a câmera, o que criaria outro ponto de fuga).
static void deslocarJanela(Camera& c) {
    c.xmin = -0.9;  c.xmax = 0.9;
    c.ymin = -1.35; c.ymax = 0.45;
}

// eye - at = (0, 0, 16): só as arestas em z convergem
Camera cameraUmPontoDeFuga() {
    Camera c = olhar(Vec3(10, 10, 26), Vec3(10, 10, 10));
    deslocarJanela(c);
    return c;
}

// eye - at = (13, 0, 13): as arestas em x e em z convergem; as verticais não
Camera cameraDoisPontosDeFuga() {
    Camera c = olhar(Vec3(23, 9.5, 23), Vec3(10, 9.5, 10));
    deslocarJanela(c);
    return c;
}

// eye - at = (14, 15.7, 14): as arestas em x, y e z convergem
Camera cameraTresPontosDeFuga() {
    return olhar(Vec3(24, 21, 24), Vec3(10, 5.3, 10));
}

} // namespace cg
