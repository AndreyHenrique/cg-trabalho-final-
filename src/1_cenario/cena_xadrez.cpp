#include "1_cenario/cena_xadrez.h"

namespace cg {

// Alturas (o mundo começa em y = 0, no piso)
static const double TOPO_PISO      = 0.2;
static const double TOPO_MESA      = 5.0;
static const double TOPO_TABULEIRO = 5.3;

// Centro da casa, no topo do tabuleiro. Ex.: casa('e', 4)
//   coluna 'a'..'h' -> x = 6.5 .. 13.5 ;  linha 1..8 -> z = 13.5 .. 6.5
static Vec3 casa(char coluna, int linha) {
    return Vec3(6.5 + (coluna - 'a'), TOPO_TABULEIRO, 6.5 + (8 - linha));
}

// ---------------------------------------------------------------------------
//  Peças: cada uma é UM objeto, para o pick pegar a peça inteira.
//  'p' é o centro da base.
// ---------------------------------------------------------------------------

// Base, corpo, gola e coroa: iguais no rei e na rainha
static Objeto* criarPeca(Cena& cena, const std::string& nome, const Vec3& p, Material* corpo) {
    Objeto* o = cena.novoObjeto(nome, corpo);
    o->adicionarCilindro(p, 0.40, 0.08);                        // base: dois discos
    o->adicionarCilindro(p + Vec3(0, 0.08, 0), 0.34, 0.06);
    o->adicionarCone(p + Vec3(0, 0.14, 0), 0.31, 1.15);         // corpo
    o->adicionarCilindro(p + Vec3(0, 0.90, 0), 0.24, 0.04);     // gola
    o->adicionarCone(p + Vec3(0, 1.27, 0), 0.24, -0.30);        // coroa (cone invertido)
    return o;
}

static void criarRainha(Cena& cena, const std::string& nome, const Vec3& p, Material* corpo, Material* ouro) {
    Objeto* o = criarPeca(cena, nome, p, corpo);
    o->adicionarEsfera(p + Vec3(0, 1.36, 0), 0.12, ouro);
}

static void criarRei(Cena& cena, const std::string& nome, const Vec3& p, Material* corpo, Material* ouro) {
    Objeto* o = criarPeca(cena, nome, p, corpo);
    o->adicionarCaixa(p + Vec3(-0.035, 1.27, -0.035), p + Vec3(0.035, 1.56, 0.035), ouro);   // cruz
    o->adicionarCaixa(p + Vec3(-0.12, 1.42, -0.035), p + Vec3(0.12, 1.48, 0.035), ouro);
}

Cena montarCenaXadrez() {
    Cena cena;

    // ---- 1.3.2 MATERIAIS (nome, cor = ka = kd, ks, brilho) ----
    Material* marfim  = cena.novoMaterial("Marfim",  Vec3(0.92, 0.88, 0.78), Vec3(0.6, 0.6, 0.6), 60);
    Material* ebano   = cena.novoMaterial("Ébano",   Vec3(0.07, 0.06, 0.06), Vec3(0.8, 0.8, 0.8), 90);
    Material* ouro    = cena.novoMaterial("Ouro",    Vec3(0.85, 0.62, 0.20), Vec3(1.0, 0.85, 0.5), 100);
    Material* madeira = cena.novoMaterial("Madeira", Vec3(0.50, 0.29, 0.16), Vec3(0.25, 0.22, 0.20), 30);
    Material* metal   = cena.novoMaterial("Metal verde", Vec3(0.06, 0.30, 0.18), Vec3(0.7, 0.8, 0.7), 45);
    Material* parede  = cena.novoMaterial("Parede",  Vec3(0.42, 0.36, 0.30), Vec3(0.05, 0.05, 0.05), 5);
    Material* lampada = cena.novoMaterial("Lâmpada", Vec3(1.0, 0.95, 0.8), Vec3(0, 0, 0), 20);
    lampada->emissao = Vec3(1.0, 0.92, 0.7);

    // ---- 1.3.3 TEXTURA (a única imagem da cena) ----
    cena.textura.reset(new Textura());
    cena.textura->carregar("assets/texturas/tabuleiro.png");
    Material* tabuleiro = cena.novoMaterial("Tabuleiro (textura)", Vec3(1, 1, 1), Vec3(0.35, 0.35, 0.35), 60);
    tabuleiro->textura = cena.textura.get();

    // ---- AMBIENTE ----
    cena.novoObjeto("Piso", madeira)->adicionarCaixa(Vec3(0, 0, 0), Vec3(30, TOPO_PISO, 30));

    Objeto* paredes = cena.novoObjeto("Paredes", parede);       // canto da sala
    paredes->adicionarCaixa(Vec3(0, 0, 0), Vec3(30, 18, 0.2));
    paredes->adicionarCaixa(Vec3(0, 0, 0.2), Vec3(0.2, 18, 30));

    Objeto* mesa = cena.novoObjeto("Mesa", madeira);
    mesa->adicionarCaixa(Vec3(3, TOPO_MESA - 0.4, 3), Vec3(17, TOPO_MESA, 17));
    for (double x : {3.8, 16.2})
        for (double z : {3.8, 16.2})
            mesa->adicionarCilindro(Vec3(x, TOPO_PISO, z), 0.35, TOPO_MESA - 0.6);

    // 8 casas de 1 unidade + borda de 0.5 = 9 x 9. A imagem cobre uma lâmina
    // fina no topo; o corpo é de madeira, para as letras não irem para os lados.
    Objeto* tab = cena.novoObjeto("Tabuleiro", tabuleiro);
    tab->adicionarCaixa(Vec3(5.5, TOPO_MESA, 5.5), Vec3(14.5, TOPO_TABULEIRO - 0.01, 14.5), madeira);
    tab->adicionarCaixa(Vec3(5.5, TOPO_TABULEIRO - 0.01, 5.5), Vec3(14.5, TOPO_TABULEIRO, 14.5), nullptr, 9);

    // ---- PEÇAS: xeque-mate. A rainha ataca o rei preto pela coluna a,
    //      e o rei branco cobre as casas de fuga b3, b4 e b5. ----
    criarRei(cena, "Rei preto (a4)", casa('a', 4), ebano, ouro);
    criarRei(cena, "Rei branco (c4)", casa('c', 4), marfim, ouro);
    criarRainha(cena, "Rainha branca (a7)", casa('a', 7), marfim, ouro);

    // ---- LUMINÁRIA pendente sobre o tabuleiro ----
    Objeto* luminaria = cena.novoObjeto("Luminária", metal);
    luminaria->adicionarCone(Vec3(10, 9.6, 10), 1.3, 1.1);              // cúpula
    luminaria->adicionarCilindro(Vec3(10, 10.6, 10), 0.03, 5.4, ebano); // fio

    Objeto* bulbo = cena.novoObjeto("Lâmpada", lampada);
    bulbo->adicionarEsfera(Vec3(10, 9.62, 10), 0.22);
    bulbo->projetaSombra = false;           // a luz spot está dentro dela

    // ---- 1.5 LUZES ----
    cena.pontual.posicao = Vec3(2, 13, 21);
    cena.pontual.intensidade = Vec3(0.42, 0.40, 0.37);

    cena.spot.posicao = Vec3(10, 9.38, 10);
    cena.spot.direcao = Vec3(0, -1, 0);
    cena.spot.aberturaGraus = 50;
    cena.spot.intensidade = Vec3(1.25, 1.12, 0.92);

    cena.direcional.direcao = Vec3(0.5, -0.8, -0.4);
    cena.direcional.intensidade = Vec3(0.10, 0.12, 0.20);

    cena.ambiente.intensidade = Vec3(0.20, 0.20, 0.21);
    return cena;
}

Camera cameraPadrao() {
    Camera c;
    c.eye = Vec3(10, 15, 27);
    c.at  = Vec3(10, TOPO_TABULEIRO, 10);
    c.up  = c.eye + Vec3(0, 1, 0);
    return c;
}

} // namespace cg
