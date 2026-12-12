#include "cena/cena_xadrez.h"

namespace cg {

// ---------------------------------------------------------------------------
//  Dimensões da cena (em unidades; 1 casa = 1 unidade)
// ---------------------------------------------------------------------------
static const double ALTURA_TAMPO   = 5.0;   // topo da mesa
static const double ALTURA_TABULEIRO = 5.3; // topo do tabuleiro (onde ficam as peças)

Vec3 casa(char coluna, int linha) {
    // coluna 'a'..'h' -> x = 6.5 .. 13.5 ;  linha 1..8 -> z = 13.5 .. 6.5
    // (as brancas ficam do lado de z maior, de frente para a câmera padrão)
    double x = 6.5 + (coluna - 'a');
    double z = 6.5 + (8 - linha);
    return Vec3(x, ALTURA_TABULEIRO, z);
}

// Materiais usados pelas peças (preenchidos em montarCenaXadrez)
struct MateriaisPecas {
    Material* branco;
    Material* preto;
    Material* ouro;
};

enum TipoPeca { PEAO, TORRE, BISPO, RAINHA, REI };

// Base comum a todas as peças: dois discos (cilindros) empilhados
static void adicionarBase(Objeto* o, const Vec3& p, double raio) {
    Vec3 cima(0, 1, 0);
    o->adicionarCilindro(p, cima, raio, 0.08);
    o->adicionarCilindro(p + Vec3(0, 0.08, 0), cima, raio * 0.84, 0.06);
}

// Cria uma peça com o centro da base em 'p'. Cada peça é UM objeto (para o pick).
static Objeto* criarPeca(Cena& cena, TipoPeca tipo, const std::string& nome,
                         const Vec3& p, Material* corpo, Material* ouro) {
    Objeto* o = cena.novoObjeto(nome, corpo);
    Vec3 cima(0, 1, 0), baixo(0, -1, 0);

    switch (tipo) {
    case PEAO:
        adicionarBase(o, p, 0.34);
        o->adicionarCone(p + Vec3(0, 0.14, 0), cima, 0.24, 0.62);          // corpo
        o->adicionarCilindro(p + Vec3(0, 0.50, 0), cima, 0.17, 0.035);      // gola
        o->adicionarEsfera(p + Vec3(0, 0.68, 0), 0.15);                     // cabeça
        break;

    case TORRE: {
        adicionarBase(o, p, 0.38);
        o->adicionarCilindro(p + Vec3(0, 0.14, 0), cima, 0.25, 0.58);       // corpo
        o->adicionarCilindro(p + Vec3(0, 0.72, 0), cima, 0.31, 0.20);       // topo
        // ameias: 4 caixinhas em uma malha
        std::unique_ptr<Malha> ameias(new Malha());
        double y0 = p.y + 0.92, y1 = p.y + 1.02, a = 0.07;
        Vec3 offs[4] = {Vec3(0.2, 0, 0), Vec3(-0.2, 0, 0), Vec3(0, 0, 0.2), Vec3(0, 0, -0.2)};
        for (const Vec3& d : offs)
            ameias->adicionarCaixa(Vec3(p.x + d.x - a, y0, p.z + d.z - a),
                                   Vec3(p.x + d.x + a, y1, p.z + d.z + a));
        o->adicionarMalha(std::move(ameias));
        break;
    }

    case BISPO:
        adicionarBase(o, p, 0.38);
        o->adicionarCone(p + Vec3(0, 0.14, 0), cima, 0.27, 0.80);
        o->adicionarCilindro(p + Vec3(0, 0.66, 0), cima, 0.20, 0.04);
        o->adicionarElipsoide(p + Vec3(0, 0.88, 0), Vec3(0.15, 0.22, 0.15)); // mitra
        o->adicionarEsfera(p + Vec3(0, 1.13, 0), 0.055);
        break;

    case RAINHA:
        adicionarBase(o, p, 0.40);
        o->adicionarCone(p + Vec3(0, 0.14, 0), cima, 0.30, 1.05);
        o->adicionarCilindro(p + Vec3(0, 0.82, 0), cima, 0.23, 0.04);
        o->adicionarCone(p + Vec3(0, 1.18, 0), baixo, 0.24, 0.30);          // coroa (cone invertido)
        o->adicionarEsfera(p + Vec3(0, 1.25, 0), 0.09, ouro);
        break;

    case REI: {
        adicionarBase(o, p, 0.40);
        o->adicionarCone(p + Vec3(0, 0.14, 0), cima, 0.31, 1.15);
        o->adicionarCilindro(p + Vec3(0, 0.90, 0), cima, 0.24, 0.04);
        o->adicionarCone(p + Vec3(0, 1.27, 0), baixo, 0.24, 0.30);
        // cruz: duas caixas em uma malha de ouro
        std::unique_ptr<Malha> cruz(new Malha());
        cruz->adicionarCaixa(p + Vec3(-0.035, 1.27, -0.035), p + Vec3(0.035, 1.56, 0.035));
        cruz->adicionarCaixa(p + Vec3(-0.12, 1.42, -0.035), p + Vec3(0.12, 1.48, 0.035));
        o->adicionarMalha(std::move(cruz), ouro);
        break;
    }
    }
    return o;
}

void montarCenaXadrez(Cena& cena) {
    // =======================================================================
    //  TEXTURAS (imagens em assets/texturas; podem ser trocadas)
    // =======================================================================
    Textura* texTabuleiro = cena.carregarTextura("Tabuleiro", "assets/texturas/tabuleiro.png");
    Textura* texMadeira   = cena.carregarTextura("Madeira", "assets/texturas/madeira.png");
    Textura* texPiso      = cena.carregarTextura("Piso", "assets/texturas/piso.png");

    // =======================================================================
    //  MATERIAIS  (ka, kd, ks, brilho)
    // =======================================================================
    Material* marfim = cena.novoMaterial("Marfim");
    marfim->ka = marfim->kd = Vec3(0.92, 0.88, 0.78);
    marfim->ks = Vec3(0.6, 0.6, 0.6);  marfim->brilho = 60;

    Material* ebano = cena.novoMaterial("Ébano");
    ebano->ka = ebano->kd = Vec3(0.07, 0.06, 0.06);
    ebano->ks = Vec3(0.8, 0.8, 0.8);   ebano->brilho = 90;

    Material* ouro = cena.novoMaterial("Ouro");
    ouro->ka = ouro->kd = Vec3(0.85, 0.62, 0.20);
    ouro->ks = Vec3(1.0, 0.85, 0.5);   ouro->brilho = 100;

    Material* madeira = cena.novoMaterial("Madeira (textura)");
    madeira->ka = Vec3(1, 1, 1);       madeira->textura = texMadeira;
    madeira->ks = Vec3(0.25, 0.22, 0.2); madeira->brilho = 30;

    Material* tabuleiro = cena.novoMaterial("Tabuleiro (textura)");
    tabuleiro->ka = Vec3(1, 1, 1);     tabuleiro->textura = texTabuleiro;
    tabuleiro->ks = Vec3(0.35, 0.35, 0.35); tabuleiro->brilho = 60;

    Material* piso = cena.novoMaterial("Piso (textura)");
    piso->ka = Vec3(1, 1, 1);          piso->textura = texPiso;
    piso->ks = Vec3(0.15, 0.15, 0.15); piso->brilho = 15;

    Material* metalVerde = cena.novoMaterial("Metal verde");
    metalVerde->ka = metalVerde->kd = Vec3(0.06, 0.30, 0.18);
    metalVerde->ks = Vec3(0.7, 0.8, 0.7); metalVerde->brilho = 45;

    Material* metalEscuro = cena.novoMaterial("Metal escuro");
    metalEscuro->ka = metalEscuro->kd = Vec3(0.1, 0.1, 0.1);
    metalEscuro->ks = Vec3(0.5, 0.5, 0.5); metalEscuro->brilho = 30;

    Material* nogueira = cena.novoMaterial("Nogueira");
    nogueira->ka = nogueira->kd = Vec3(0.26, 0.14, 0.08);
    nogueira->ks = Vec3(0.3, 0.3, 0.3); nogueira->brilho = 40;

    Material* creme = cena.novoMaterial("Creme");
    creme->ka = creme->kd = Vec3(0.93, 0.91, 0.85);
    creme->ks = Vec3(0.4, 0.4, 0.4);   creme->brilho = 60;

    Material* vermelho = cena.novoMaterial("Plástico vermelho");
    vermelho->ka = vermelho->kd = Vec3(0.72, 0.08, 0.06);
    vermelho->ks = Vec3(0.6, 0.6, 0.6); vermelho->brilho = 50;

    Material* parede = cena.novoMaterial("Parede");
    parede->ka = parede->kd = Vec3(0.42, 0.36, 0.30);
    parede->ks = Vec3(0.05, 0.05, 0.05); parede->brilho = 5;

    Material* lampada = cena.novoMaterial("Lâmpada (emissiva)");
    lampada->ka = lampada->kd = Vec3(1.0, 0.95, 0.8);
    lampada->ks = Vec3(0, 0, 0);
    lampada->emissao = Vec3(1.0, 0.92, 0.7);

    // =======================================================================
    //  AMBIENTE: piso, mesa, tabuleiro
    // =======================================================================
    Objeto* chao = cena.novoObjeto("Piso", piso);
    {
        std::unique_ptr<Malha> m(new Malha());
        m->adicionarCaixa(Vec3(0, 0, 0), Vec3(30, 0.2, 30), 6.0);
        chao->adicionarMalha(std::move(m));
    }

    // duas paredes formando o canto da sala (no plano z = 0 e x = 0)
    Objeto* paredes = cena.novoObjeto("Paredes", parede);
    {
        std::unique_ptr<Malha> fundo(new Malha());
        fundo->adicionarCaixa(Vec3(0, 0, 0), Vec3(30, 18, 0.2));
        paredes->adicionarMalha(std::move(fundo));
        std::unique_ptr<Malha> lateral(new Malha());
        lateral->adicionarCaixa(Vec3(0, 0, 0.2), Vec3(0.2, 18, 30));
        paredes->adicionarMalha(std::move(lateral));
        // rodapé de nogueira
        std::unique_ptr<Malha> rodape(new Malha());
        rodape->adicionarCaixa(Vec3(0.2, 0.2, 0.2), Vec3(30, 0.8, 0.35));
        rodape->adicionarCaixa(Vec3(0.2, 0.2, 0.35), Vec3(0.35, 0.8, 30));
        paredes->adicionarMalha(std::move(rodape), nogueira);
    }

    Objeto* mesa = cena.novoObjeto("Mesa", madeira);
    {
        std::unique_ptr<Malha> tampo(new Malha());
        tampo->adicionarCaixa(Vec3(3, ALTURA_TAMPO - 0.4, 3), Vec3(17, ALTURA_TAMPO, 17), 14.0);
        mesa->adicionarMalha(std::move(tampo));
        double xs[2] = {3.8, 16.2}, zs[2] = {3.8, 16.2};
        for (double x : xs)
            for (double z : zs)
                mesa->adicionarCilindro(Vec3(x, 0.2, z), Vec3(0, 1, 0), 0.35, ALTURA_TAMPO - 0.6);
    }

    Objeto* tab = cena.novoObjeto("Tabuleiro", tabuleiro);
    {
        // 8 casas de 1 unidade + borda de 0.5 = 9 x 9.
        // Corpo de nogueira + uma "lâmina" fina por cima com a textura cobrindo o topo todo.
        std::unique_ptr<Malha> corpo(new Malha());
        corpo->adicionarCaixa(Vec3(5.5, ALTURA_TAMPO, 5.5), Vec3(14.5, ALTURA_TABULEIRO - 0.01, 14.5));
        tab->adicionarMalha(std::move(corpo), nogueira);
        std::unique_ptr<Malha> topo(new Malha());
        topo->adicionarCaixa(Vec3(5.5, ALTURA_TABULEIRO - 0.01, 5.5), Vec3(14.5, ALTURA_TABULEIRO, 14.5), 9.0);
        tab->adicionarMalha(std::move(topo));
    }

    // =======================================================================
    //  PEÇAS  (uma posição de meio-jogo)
    // =======================================================================
    criarPeca(cena, REI,    "Rei branco (g1)",     casa('g', 1), marfim, ouro);
    criarPeca(cena, RAINHA, "Rainha branca (d3)",  casa('d', 3), marfim, ouro);
    criarPeca(cena, TORRE,  "Torre branca (e1)",   casa('e', 1), marfim, ouro);
    criarPeca(cena, BISPO,  "Bispo branco (c4)",   casa('c', 4), marfim, ouro);
    criarPeca(cena, PEAO,   "Peão branco (e4)",    casa('e', 4), marfim, ouro);
    criarPeca(cena, PEAO,   "Peão branco (f2)",    casa('f', 2), marfim, ouro);
    criarPeca(cena, PEAO,   "Peão branco (g2)",    casa('g', 2), marfim, ouro);
    criarPeca(cena, PEAO,   "Peão branco (h2)",    casa('h', 2), marfim, ouro);

    criarPeca(cena, REI,    "Rei preto (g8)",      casa('g', 8), ebano, ouro);
    criarPeca(cena, RAINHA, "Rainha preta (e7)",   casa('e', 7), ebano, ouro);
    criarPeca(cena, TORRE,  "Torre preta (d8)",    casa('d', 8), ebano, ouro);
    criarPeca(cena, BISPO,  "Bispo preto (b7)",    casa('b', 7), ebano, ouro);
    criarPeca(cena, PEAO,   "Peão preto (e5)",     casa('e', 5), ebano, ouro);
    criarPeca(cena, PEAO,   "Peão preto (f7)",     casa('f', 7), ebano, ouro);
    criarPeca(cena, PEAO,   "Peão preto (g6)",     casa('g', 6), ebano, ouro);
    criarPeca(cena, PEAO,   "Peão preto (h7)",     casa('h', 7), ebano, ouro);

    // Peão capturado, deitado na mesa: montado em pé e depois girado 90° em
    // torno de um eixo ARBITRÁRIO horizontal (1, 0, -1) que passa pela base.
    {
        Vec3 p(15.6, ALTURA_TAMPO, 14.6);
        Objeto* capturado = criarPeca(cena, PEAO, "Peão preto capturado", p, ebano, ouro);
        capturado->aplicar(rotacaoArbitrariaQuaternio(p + Vec3(0, 0.34, 0), Vec3(1, 0, -1), 90));
    }

    // =======================================================================
    //  RELÓGIO DE XADREZ (malha + cilindros)
    // =======================================================================
    Objeto* relogio = cena.novoObjeto("Relógio de xadrez", nogueira);
    {
        std::unique_ptr<Malha> corpo(new Malha());
        corpo->adicionarCaixa(Vec3(15.1, ALTURA_TAMPO, 8.9), Vec3(16.3, ALTURA_TAMPO + 0.75, 11.1));
        relogio->adicionarMalha(std::move(corpo));
        // mostradores: cilindros deitados, virados para o tabuleiro (-x)
        relogio->adicionarCilindro(Vec3(15.1, ALTURA_TAMPO + 0.38, 9.5), Vec3(-1, 0, 0), 0.30, 0.03, creme);
        relogio->adicionarCilindro(Vec3(15.1, ALTURA_TAMPO + 0.38, 10.5), Vec3(-1, 0, 0), 0.30, 0.03, creme);
        // botões
        relogio->adicionarCilindro(Vec3(15.7, ALTURA_TAMPO + 0.75, 9.5), Vec3(0, 1, 0), 0.11, 0.08, vermelho);
        relogio->adicionarCilindro(Vec3(15.7, ALTURA_TAMPO + 0.75, 10.5), Vec3(0, 1, 0), 0.11, 0.08, metalEscuro);
    }

    // =======================================================================
    //  LUMINÁRIA PENDENTE sobre o tabuleiro (cone + cilindro + esfera)
    // =======================================================================
    Objeto* luminaria = cena.novoObjeto("Luminária", metalVerde);
    luminaria->adicionarCone(Vec3(10, 9.6, 10), Vec3(0, 1, 0), 1.3, 1.1);                    // cúpula
    luminaria->adicionarCilindro(Vec3(10, 10.6, 10), Vec3(0, 1, 0), 0.03, 5.4, metalEscuro); // fio

    Objeto* bulbo = cena.novoObjeto("Lâmpada", lampada);
    bulbo->adicionarEsfera(Vec3(10, 9.62, 10), 0.22);
    bulbo->projetaSombra = false;   // a luz spot está dentro/abaixo dela

    // =======================================================================
    //  LUZES
    // =======================================================================
    cena.ambiente.intensidade = Vec3(0.16, 0.16, 0.17);

    LuzSpot* spot = cena.novaLuz<LuzSpot>("Spot da luminária");
    spot->posicao = Vec3(10, 9.38, 10);
    spot->direcao = Vec3(0, -1, 0);
    spot->aberturaGraus = 50;
    spot->intensidade = Vec3(1.25, 1.12, 0.92);

    LuzPontual* pontual = cena.novaLuz<LuzPontual>("Luz pontual (teto)");
    pontual->posicao = Vec3(2, 13, 21);
    pontual->intensidade = Vec3(0.32, 0.30, 0.28);

    LuzDirecional* dir = cena.novaLuz<LuzDirecional>("Luar (direcional)");
    dir->direcao = Vec3(0.5, -0.8, -0.4);
    dir->intensidade = Vec3(0.10, 0.12, 0.20);

    // o estado montado vira o "original" (usado por Restaurar)
    for (auto& o : cena.objetos) o->fixarEstadoInicial();
}

// ---------------------------------------------------------------------------
//  Câmeras
// ---------------------------------------------------------------------------
Camera cameraPadrao() {
    Camera c;
    c.eye = Vec3(10, 15, 27);
    c.at  = Vec3(10, 5.3, 10);
    c.up  = c.eye + Vec3(0, 1, 0);
    c.d = 2.0;
    c.xmin = -0.7; c.xmax = 0.7; c.ymin = -0.7; c.ymax = 0.7;
    return c;
}

// 1 ponto de fuga: olhar paralelo ao eixo z. As arestas em z convergem;
// as arestas em x e y continuam paralelas na imagem.
Camera cameraUmPontoDeFuga() {
    Camera c;
    c.eye = Vec3(10, 10, 26);
    c.at  = Vec3(10, 10, 10);
    c.up  = c.eye + Vec3(0, 1, 0);
    c.d = 2.0;
    c.xmin = -0.9; c.xmax = 0.9; c.ymin = -1.35; c.ymax = 0.45;   // janela deslocada para baixo
    return c;
}

// 2 pontos de fuga: olhar horizontal na diagonal. Arestas em x e em z
// convergem (2 pontos); as verticais continuam paralelas.
Camera cameraDoisPontosDeFuga() {
    Camera c;
    c.eye = Vec3(23, 9.5, 23);
    c.at  = Vec3(10, 9.5, 10);
    c.up  = c.eye + Vec3(0, 1, 0);
    c.d = 2.0;
    c.xmin = -0.9; c.xmax = 0.9; c.ymin = -1.35; c.ymax = 0.45;
    return c;
}

// 3 pontos de fuga: olhar na diagonal e de cima para baixo.
// Arestas em x, y e z convergem.
Camera cameraTresPontosDeFuga() {
    Camera c;
    c.eye = Vec3(24, 21, 24);
    c.at  = Vec3(10, 5.3, 10);
    c.up  = c.eye + Vec3(0, 1, 0);
    c.d = 2.0;
    c.xmin = -0.6; c.xmax = 0.6; c.ymin = -0.6; c.ymax = 0.6;
    return c;
}

} // namespace cg
