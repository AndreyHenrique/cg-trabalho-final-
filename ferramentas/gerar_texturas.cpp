// ===========================================================================
//  gerar_texturas.cpp - Gera as imagens de assets/texturas por código
//  (ruído procedural imitando madeira). Rode com:  mingw32-make texturas
//
//  Não é preciso rodar de novo: as imagens já estão no repositório.
//  Para usar outra imagem, basta substituir o PNG (qualquer tamanho).
// ===========================================================================
#include <cmath>
#include "raylib.h"

struct Cor { double r, g, b; };

static Cor mistura(Cor a, Cor b, double t) {
    return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t};
}
static Cor escurece(Cor a, double f) { return {a.r * f, a.g * f, a.b * f}; }

static Color paraColor(Cor c) {
    auto cl = [](double v) { v = v < 0 ? 0 : (v > 1 ? 1 : v); return (unsigned char)(v * 255 + 0.5); };
    return Color{cl(c.r), cl(c.g), cl(c.b), 255};
}

// ---- ruído de valor (value noise) + fbm ----
static double hash2(int x, int y) {
    unsigned n = (unsigned)x * 374761393u + (unsigned)y * 668265263u;
    n = (n ^ (n >> 13)) * 1274126177u;
    return ((n ^ (n >> 16)) & 0xffffff) / 16777215.0;
}
static double ruido(double x, double y) {
    int xi = (int)std::floor(x), yi = (int)std::floor(y);
    double tx = x - xi, ty = y - yi;
    tx = tx * tx * (3 - 2 * tx);
    ty = ty * ty * (3 - 2 * ty);
    double a = hash2(xi, yi), b = hash2(xi + 1, yi), c = hash2(xi, yi + 1), d = hash2(xi + 1, yi + 1);
    return (a + (b - a) * tx) * (1 - ty) + (c + (d - c) * tx) * ty;
}
static double fbm(double x, double y) {
    double s = 0, amp = 0.5;
    for (int i = 0; i < 5; i++) { s += amp * ruido(x, y); x *= 2; y *= 2; amp *= 0.5; }
    return s;
}

// Veio da madeira correndo na horizontal. (x, y) em pixels.
static Cor madeira(double x, double y, Cor clara, Cor escura, double densidade, double semente) {
    double v = y * densidade + 5.0 * fbm(x * 0.003 + semente, y * 0.02 + semente);
    double anel = 0.5 + 0.5 * std::sin(v * 6.2831);
    anel = std::pow(anel, 2.5);
    double fibra = fbm(x * 0.002 + semente * 3, y * 0.6) * 0.25;
    Cor c = mistura(clara, escura, anel * 0.7 + fibra);
    return c;
}

static void gerarTabuleiro(const char* arquivo) {
    const int casa = 128, borda = 64, N = 8 * casa + 2 * borda;
    Image img = GenImageColor(N, N, BLACK);

    Cor bordo  = {0.85, 0.70, 0.50}, bordoEsc = {0.74, 0.57, 0.38};   // casas claras
    Cor noz    = {0.38, 0.22, 0.12}, nozEsc   = {0.26, 0.14, 0.07};   // casas escuras
    Cor moldura = {0.20, 0.11, 0.06}, molduraEsc = {0.12, 0.06, 0.03};
    Cor dourado = {0.78, 0.60, 0.28};

    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            Cor c;
            int ix = x - borda, iy = y - borda;
            if (ix < 0 || iy < 0 || ix >= 8 * casa || iy >= 8 * casa) {
                c = madeira(x, y, moldura, molduraEsc, 0.05, 7.0);
            } else {
                int col = ix / casa, lin = iy / casa;       // lin 0 = linha 8 do xadrez
                int linhaXadrez = 8 - lin;
                bool escura = ((col + linhaXadrez - 1) % 2) == 0;   // a1 é escura
                double semente = col * 13.7 + lin * 5.3;
                // alterna a direção do veio entre casas vizinhas
                bool vertical = ((col + lin) % 2) == 0;
                double gx = vertical ? y : x, gy = vertical ? x : y;
                c = escura ? madeira(gx, gy, noz, nozEsc, 0.045, semente)
                           : madeira(gx, gy, bordo, bordoEsc, 0.045, semente);
            }
            // filete dourado entre a borda e as casas
            int dx = std::abs(x - borda + 0) , dy = std::abs(y - borda);
            int dx2 = std::abs(x - (N - borda)), dy2 = std::abs(y - (N - borda));
            bool dentroX = x >= borda - 6 && x <= N - borda + 6;
            bool dentroY = y >= borda - 6 && y <= N - borda + 6;
            if (((dx <= 3 || dx2 <= 3) && dentroY) || ((dy <= 3 || dy2 <= 3) && dentroX)) c = dourado;
            ImageDrawPixel(&img, x, y, paraColor(c));
        }
    }

    // letras e números na borda
    Color corTexto = paraColor({0.85, 0.72, 0.45});
    for (int i = 0; i < 8; i++) {
        char letra[2] = {(char)('a' + i), 0};
        int cx = borda + i * casa + casa / 2 - 8;
        ImageDrawText(&img, letra, cx, N - borda + 14, 40, corTexto);   // embaixo (lado das brancas)
        ImageDrawText(&img, letra, cx, 12, 40, corTexto);               // em cima
        char num[2] = {(char)('8' - i), 0};
        int cy = borda + i * casa + casa / 2 - 20;
        ImageDrawText(&img, num, 20, cy, 40, corTexto);                 // esquerda
        ImageDrawText(&img, num, N - borda + 20, cy, 40, corTexto);     // direita
    }

    ExportImage(img, arquivo);
    UnloadImage(img);
}

static void gerarMadeira(const char* arquivo) {
    const int N = 1024;
    Image img = GenImageColor(N, N, BLACK);
    Cor clara = {0.58, 0.34, 0.19}, escura = {0.36, 0.18, 0.09};
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++)
            ImageDrawPixel(&img, x, y, paraColor(madeira(x, y, clara, escura, 0.025, 1.0)));
    ExportImage(img, arquivo);
    UnloadImage(img);
}

static void gerarPiso(const char* arquivo) {
    const int N = 1024, tabuas = 8, alturaTabua = N / tabuas, comprimento = N / 2;
    Image img = GenImageColor(N, N, BLACK);
    Cor clara = {0.30, 0.20, 0.13}, escura = {0.17, 0.10, 0.06};
    for (int y = 0; y < N; y++) {
        int t = y / alturaTabua;
        int deslocamento = (t * 197) % comprimento;         // emendas desencontradas
        for (int x = 0; x < N; x++) {
            int xx = (x + deslocamento) % N;
            int peca = xx / comprimento;
            double tom = 0.85 + 0.3 * hash2(t, peca);         // cada tábua com um tom
            Cor c = madeira(xx, y, clara, escura, 0.03, t * 3.1 + peca * 7.7);
            c = escurece(c, tom);
            if (y % alturaTabua < 3 || xx % comprimento < 3) c = escurece(c, 0.35);   // frestas
            ImageDrawPixel(&img, x, y, paraColor(c));
        }
    }
    ExportImage(img, arquivo);
    UnloadImage(img);
}

int main() {
    // ImageDrawText precisa da fonte padrão, que precisa de uma janela (oculta)
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(16, 16, "gerar texturas");
    gerarTabuleiro("assets/texturas/tabuleiro.png");
    gerarMadeira("assets/texturas/madeira.png");
    gerarPiso("assets/texturas/piso.png");
    CloseWindow();
    return 0;
}
