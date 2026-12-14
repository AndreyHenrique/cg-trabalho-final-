# cg-trabalho-final-

Trabalho final de Computação Gráfica I (UFC): um **xeque-mate** em uma mesa de xadrez, renderizado por um **ray caster feito por nós** em C++. A raylib só abre a janela, mostra a imagem e lê mouse/teclado. A imagem 3D é toda calculada pelo nosso código.

![Cena padrão](docs/imagens/cena_padrao.png)

## Como rodar (Windows)

Precisa do **MinGW** (g++ e mingw32-make) no PATH. Para conferir, abra o terminal e rode `g++ --version`.

1. **Só na primeira vez:** dê dois cliques em `configurar.bat`. Ele baixa a raylib 4.5 e a compila dentro de `bibliotecas/`, em cerca de 1 minuto.
2. **Para compilar e abrir:** dê dois cliques em `executar.bat`.

Pelo terminal, na pasta do projeto:

```powershell
.\configurar.bat
```

```powershell
.\executar.bat
```

## Como usar o programa

![Interface](docs/imagens/interface.png)

| Ação | Como |
|---|---|
| Selecionar um objeto (**pick**) | Clique nele na imagem (ele ganha um contorno amarelo) ou na lista da aba Cenário |
| Digitar um valor | Clique no número, digite e aperte Enter. Tab vai para o próximo campo, Esc cancela |
| Ajustar um valor | Botões **-** e **+**, ou arraste a barra |
| Mover o objeto selecionado | Setas do teclado (uma casa); PageUp / PageDown sobem e descem |
| Zoom in/out | Roda do mouse sobre a imagem |

Cada aba cobre um grupo de requisitos:

- **Cenário**: objetos, suas primitivas e seus materiais.
- **Transformar**: translação, rotação, escala, cisalhamento e espelho. O objeto muda na hora, e **Restaurar objeto** volta todos os valores.
- **Luzes**: pontual, spot, direcional, ambiente e sombra.
- **Câmera**: eye, at, up, distância focal `d` e janela `xmin, xmax, ymin, ymax`.
- **Projeção**: perspectiva (zoom e 1, 2 ou 3 pontos de fuga), ortográfica e oblíqua.

**Salvar PNG** grava a imagem em `renders/` assim que ela ficar pronta, e **Restaurar tudo** volta a cena e a câmera ao início. Se um objeto sair do 1º octante, aparece um aviso vermelho embaixo da imagem.

## Estrutura

As pastas seguem a numeração dos requisitos:

```
src/
  1_cenario/
    cena_xadrez.cpp    o que existe na cena (peças, posições, materiais, luzes)
    cena.cpp           guarda os objetos; 1º octante
    objetos/           esfera, cilindro, cone, malha
    materiais/         material e textura
    transformacoes/    translação, rotação, escala, cisalhamento, espelho
    luzes/             pontual, spot, direcional e ambiente
  2_camera/            eye, at, up, d e janela
  3_projecoes/         perspectiva, ortográfica, oblíqua e pontos de fuga
  4_sombra/            raio de sombra
  5_interatividade/
    pick.cpp           função de pick
    interface/         janela, controles e um arquivo por aba
  6_ray_casting/       cor de cada raio (Phong) e geração da imagem
  matematica/          vetor, matriz 4x4 e raio
  main.cpp             ponto de entrada
assets/texturas/       tabuleiro.png
docs/                  guia dos requisitos e imagens
renders/               imagens salvas pelo programa
bibliotecas/           raygui.h (já incluída) e raylib (baixada pelo configurar.bat)
```

O guia [docs/requisitos.md](docs/requisitos.md) liga **cada requisito** ao código e diz como demonstrar cada um na apresentação.

## Problemas comuns

- **"g++ não é reconhecido"**: o MinGW não está no PATH. Adicione `C:\MinGW\bin` (ou a pasta `bin` do seu MinGW) nas variáveis de ambiente.
- **O tabuleiro aparece rosa e preto**: a textura não foi achada. Rode o programa a partir da pasta do projeto (o `executar.bat` já faz isso).
- **Erro de compilação na raylib**: apague a pasta `bibliotecas/raylib` e rode `configurar.bat` de novo.
