#include "matematica/matriz.h"

namespace cg {

Mat4::Mat4() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            m[i][j] = (i == j) ? 1.0 : 0.0;
}

Mat4 Mat4::operator*(const Mat4& o) const {
    Mat4 r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            double s = 0;
            for (int k = 0; k < 4; k++) s += m[i][k] * o.m[k][j];
            r.m[i][j] = s;
        }
    return r;
}

Vec3 Mat4::aplicarEmPonto(const Vec3& p) const {
    double x = m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3];
    double y = m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3];
    double z = m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3];
    return Vec3(x, y, z);
}

Vec3 Mat4::aplicarEmVetor(const Vec3& v) const {
    return Vec3(m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
                m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
                m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z);
}

Mat4 Mat4::transposta() const {
    Mat4 r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) r.m[i][j] = m[j][i];
    return r;
}

// Todas as nossas transformações são afins:  p' = A p + t   (última linha 0 0 0 1).
// Logo a inversa é  p = A⁻¹ p' - A⁻¹ t.  Se a, b, c são as COLUNAS de A, as
// LINHAS de A⁻¹ são (b × c)/det, (c × a)/det e (a × b)/det, com det = a · (b × c).
Mat4 Mat4::inversa() const {
    Vec3 a(m[0][0], m[1][0], m[2][0]);
    Vec3 b(m[0][1], m[1][1], m[2][1]);
    Vec3 c(m[0][2], m[1][2], m[2][2]);
    Vec3 t(m[0][3], m[1][3], m[2][3]);
    double det = produtoEscalar(a, produtoVetorial(b, c));

    Mat4 r;
    if (std::fabs(det) < 1e-14) return r;   // não inversível: devolve identidade
    Vec3 linhas[3] = {produtoVetorial(b, c) / det, produtoVetorial(c, a) / det, produtoVetorial(a, b) / det};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) r.m[i][j] = linhas[i][j];
        r.m[i][3] = -produtoEscalar(linhas[i], t);
    }
    return r;
}

} // namespace cg
