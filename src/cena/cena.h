// ===========================================================================
//  cena.h - Guarda tudo o que existe no mundo: objetos, materiais,
//  texturas e luzes. Também responde às perguntas do ray caster:
//    - "qual o primeiro objeto que este raio atinge?"  (intersectar)
//    - "existe algo entre este ponto e a luz?"         (bloqueado -> sombra)
// ===========================================================================
#pragma once

#include <memory>
#include <string>
#include <vector>
#include "cena/objeto.h"
#include "cena/material.h"
#include "cena/textura.h"
#include "luzes/luz.h"

namespace cg {

class Cena {
public:
    std::vector<std::unique_ptr<Material>> materiais;
    std::vector<std::unique_ptr<Textura>> texturas;
    std::vector<std::unique_ptr<Objeto>> objetos;

    LuzAmbiente ambiente;
    std::vector<std::unique_ptr<Luz>> luzes;

    Vec3 corFundoTopo = Vec3(0.10, 0.09, 0.12);   // gradiente do fundo
    Vec3 corFundoBase = Vec3(0.02, 0.02, 0.03);
    bool sombrasLigadas = true;

    // ---- criação ----
    // 'cor' vale para ka e kd (com textura, use branco: a cor vem da imagem)
    Material* novoMaterial(const std::string& nome, const Vec3& cor, const Vec3& ks, double brilho,
                           const Textura* textura = nullptr);
    Textura* carregarTextura(const std::string& arquivo);
    Objeto* novoObjeto(const std::string& nome, Material* material);
    template <class TipoLuz> TipoLuz* novaLuz(const std::string& nome) {
        TipoLuz* l = new TipoLuz();
        l->nome = nome;
        luzes.push_back(std::unique_ptr<Luz>(l));
        return l;
    }

    // ---- consultas do ray casting ----
    bool intersectar(const Raio& raio, Acerto& acerto) const;
    bool bloqueado(const Raio& raio, double distanciaMax) const;

    // Requisito 1.2: todos os objetos no 1º octante (x, y, z >= 0)?
    // Se não, 'nomeFora' recebe o nome do primeiro objeto fora.
    bool tudoNoPrimeiroOctante(std::string* nomeFora = nullptr) const;

    int indiceDoMaterial(const Material* m) const;
};

} // namespace cg
