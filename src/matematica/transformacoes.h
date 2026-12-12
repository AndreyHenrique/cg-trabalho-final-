// ===========================================================================
//  transformacoes.h - Matrizes das transformações geométricas (requisito 1.4)
//
//  Todas devolvem uma Mat4 que pode ser composta com '*'.
//  Ângulos sempre em GRAUS.
// ===========================================================================
#pragma once

#include "matematica/matriz.h"
#include "matematica/quaternio.h"

namespace cg {

enum Eixo { EIXO_X = 0, EIXO_Y = 1, EIXO_Z = 2 };

// 1.4.1 Translação
Mat4 translacao(double dx, double dy, double dz);
Mat4 translacao(const Vec3& d);

// 1.4.3 Escala (em relação à origem)
Mat4 escala(double sx, double sy, double sz);

// 1.4.2 Rotação em torno dos eixos coordenados (passando pela origem)
Mat4 rotacaoX(double graus);
Mat4 rotacaoY(double graus);
Mat4 rotacaoZ(double graus);
Mat4 rotacaoEixo(Eixo eixo, double graus);

// 1.4.2 Rotação em torno de um eixo arbitrário (reta que passa por 'ponto'
// com direção 'direcao'), pelos dois métodos pedidos:
Mat4 rotacaoArbitrariaMudancaDeBase(const Vec3& ponto, const Vec3& direcao, double graus);
Mat4 rotacaoArbitrariaQuaternio(const Vec3& ponto, const Vec3& direcao, double graus);

// 1.4.4 Cisalhamento: coordenada 'afetado' += tg(ângulo) * coordenada 'referencia'
// Ex.: cisalhamento(EIXO_X, EIXO_Y, 30) faz  x' = x + tg(30°)·y
Mat4 cisalhamento(Eixo afetado, Eixo referencia, double anguloGraus);

// 1.4.5 Espelho em relação ao plano que passa por 'pontoDoPlano' com normal 'normal'
//   p' = p - 2((p - p0)·n) n
Mat4 espelho(const Vec3& pontoDoPlano, const Vec3& normal);

// Aplica M usando 'pivo' como centro:  T(pivo) * M * T(-pivo)
// (ex.: girar ou escalar uma peça em torno do próprio centro)
Mat4 comPivo(const Mat4& M, const Vec3& pivo);

// Rotação que leva o eixo +Y até 'direcao' (usada para montar cilindros/cones)
Mat4 alinharEixoYCom(const Vec3& direcao);

} // namespace cg
