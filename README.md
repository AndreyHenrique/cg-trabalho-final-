# cg-trabalho-final-

Trabalho final de Computação Gráfica I (UFC): cena 3D renderizada por um ray caster próprio, em C++ com raylib (usada só para janela, framebuffer, entrada e interface).

## Estrutura

```
src/
  matematica/   vetores, matrizes, quatérnios
  geometria/    esfera, cilindro, cone, plano, malha (triângulos)
  cena/         cena, objetos, materiais, texturas, transformações
  luzes/        luz ambiente, pontual, spot e direcional
  camera/       câmera (eye, at, up, d, janela) e projeções
  render/       ray casting, Phong, sombras
  ui/           interface gráfica e pick
assets/
  texturas/     imagens de textura
  modelos/      malhas (.obj), se houver
docs/           requisitos, relatório, imagens para a apresentação
renders/        imagens geradas pelo ray caster
bibliotecas/    dependências de terceiros (ex.: raylib)
```
