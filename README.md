# cg-trabalho-final-

Trabalho final de Computação Gráfica I (UFC): uma **mesa de xadrez** em uma sala, renderizada por um **ray caster feito por nós** em C++. A raylib só abre a janela, mostra a imagem e lê mouse/teclado. A imagem 3D é toda calculada pelo nosso código.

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

> Com um MinGW mais novo (MinGW-w64, por exemplo o WinLibs: `winget install BrechtSanders.WinLibs.POSIX.UCRT`), o render usa todos os núcleos do processador e fica várias vezes mais rápido. Com o MinGW antigo também funciona, só que usando um núcleo.

### Gerar a imagem sem abrir a janela

```powershell
.\xadrez.exe --salvar renders/minha_imagem.png --camera 3 --aa
```

Opções: `--camera padrao|1|2|3` (1, 2 ou 3 pontos de fuga), `--projecao perspectiva|ortografica|obliqua`, `--aa` (antisserrilhamento), `--tamanho 800`.

## Como usar o programa

![Interface](docs/imagens/interface.png)

| Ação | Como |
|---|---|
| Selecionar um objeto (**pick**) | Clique nele na imagem. Ele ganha um contorno amarelo |
| Mover a peça uma casa | Setas do teclado |
| Subir/descer a peça | PageUp / PageDown |
| Zoom in/out | Roda do mouse sobre a imagem, ou os botões na aba Câmera |
| Tirar a seleção | Esc |

Abas do painel:

- **Objeto**: material do objeto selecionado e as transformações (translação, rotação em X/Y/Z ou em eixo arbitrário por mudança de base ou quatérnio, escala, cisalhamento, espelho). Clique em **APLICAR TRANSFORMAÇÃO**; a matriz usada aparece embaixo. Há também botões para restaurar, duplicar e remover.
- **Câmera**: eye, at, up, distância focal `d` e a janela `xmin, xmax, ymin, ymax`.
- **Projeção**: perspectiva, ortográfica ou oblíqua, e câmeras prontas com 1, 2 e 3 pontos de fuga.
- **Luzes**: liga/desliga e ajusta a luz ambiente, a spot, a pontual e a direcional.
- **Cena**: sombras, antisserrilhamento, **salvar PNG** (vai para `renders/`), restaurar a cena e a checagem dos requisitos.

A imagem aparece primeiro em baixa resolução e depois é refinada. Espere aparecer **"Pronto"** (em verde) antes de salvar.

## Onde mexer no código

| Quero... | Arquivo |
|---|---|
| Mudar a cena (peças, posições, materiais, luzes) | `src/cena/cena_xadrez.cpp` |
| Entender como a cor de um pixel é calculada (Phong + sombra) | `src/render/raycaster.cpp` |
| Ver como os raios saem da câmera (perspectiva/orto/oblíqua) | `src/camera/camera.cpp` |
| Ver a interseção raio x esfera/cilindro/cone/malha | `src/geometria/` |
| Ver as matrizes de transformação e o quatérnio | `src/matematica/transformacoes.cpp`, `src/matematica/quaternio.cpp` |
| Mexer na interface | `src/ui/interface.cpp` |

O guia [docs/requisitos.md](docs/requisitos.md) liga **cada requisito do trabalho** ao código e diz como demonstrar cada um na apresentação.

## Estrutura

```
src/
  matematica/   vetores, matrizes 4x4, quatérnios, transformações
  geometria/    esfera, cilindro, cone, malha (triângulos)
  cena/         cena, objetos, materiais, texturas e a cena do xadrez
  luzes/        luz ambiente, pontual, spot e direcional
  camera/       câmera (eye, at, up, d, janela) e projeções
  render/       ray casting, Phong, sombras, render progressivo
  ui/           interface gráfica (raygui) e pick
  main.cpp      ponto de entrada
assets/
  texturas/     tabuleiro.png, madeira.png, piso.png
ferramentas/    gerador das texturas (mingw32-make texturas)
docs/           guia dos requisitos e imagens
renders/        imagens salvas pelo programa
bibliotecas/    raygui.h (já incluída) e raylib (baixada pelo configurar.bat)
```

## Problemas comuns

- **"g++ não é reconhecido"**: o MinGW não está no PATH. Adicione `C:\MinGW\bin` (ou a pasta `bin` do seu MinGW) nas variáveis de ambiente.
- **O tabuleiro aparece rosa e preto**: as texturas não foram achadas. Rode o programa a partir da pasta do projeto (o `executar.bat` já faz isso).
- **Erro de compilação na raylib**: apague a pasta `bibliotecas/raylib` e rode `configurar.bat` de novo.
