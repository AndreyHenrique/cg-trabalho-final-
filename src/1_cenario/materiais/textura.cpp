#include "raylib.h"          // só para ler o arquivo de imagem
#include "1_cenario/materiais/textura.h"

namespace cg {

bool Textura::carregar(const std::string& arquivo) {
    ::Image img = ::LoadImage(arquivo.c_str());
    if (img.data == nullptr) {
        // imagem não encontrada: xadrez magenta/preto 8x8 para avisar
        largura = altura = 8;
        pixels.assign(64, Vec3());
        for (int y = 0; y < 8; y++)
            for (int x = 0; x < 8; x++)
                pixels[y * 8 + x] = ((x + y) % 2) ? Vec3(1, 0, 1) : Vec3(0, 0, 0);
        return false;
    }
    largura = img.width;
    altura = img.height;
    ::Color* cores = ::LoadImageColors(img);
    pixels.resize((size_t)largura * altura);
    for (int i = 0; i < largura * altura; i++)
        pixels[i] = Vec3(cores[i].r / 255.0, cores[i].g / 255.0, cores[i].b / 255.0);
    ::UnloadImageColors(cores);
    ::UnloadImage(img);
    return true;
}

Vec3 Textura::pixel(int x, int y) const {
    x %= largura; if (x < 0) x += largura;
    y %= altura;  if (y < 0) y += altura;
    return pixels[(size_t)y * largura + x];
}

Vec3 Textura::amostrar(double u, double v) const {
    if (pixels.empty()) return Vec3(1, 1, 1);
    double fx = u * largura - 0.5;
    double fy = v * altura - 0.5;
    int x0 = (int)std::floor(fx), y0 = (int)std::floor(fy);
    double tx = fx - x0, ty = fy - y0;
    Vec3 c00 = pixel(x0, y0), c10 = pixel(x0 + 1, y0);
    Vec3 c01 = pixel(x0, y0 + 1), c11 = pixel(x0 + 1, y0 + 1);
    return misturar(misturar(c00, c10, tx), misturar(c01, c11, tx), ty);
}

} // namespace cg
