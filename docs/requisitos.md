# Requisitos do trabalho: onde estão e como demonstrar

As pastas de `src/` usam a **mesma numeração do enunciado**. Para achar o código de um requisito, siga o número.

## 1. Cenário (`src/1_cenario/`)

| Requisito | Como foi feito | Arquivo | Como demonstrar |
|---|---|---|---|
| 1.1 Coerência temática | Xeque-mate sobre uma mesa, com uma luminária pendente. A rainha (a7) ataca o rei preto (a4), e o rei branco (c4) cobre as casas de fuga | `cena_xadrez.cpp` | Cena inicial |
| 1.2 1º octante | Tudo é montado com x, y, z ≥ 0. A caixa envolvente de cada objeto é verificada a cada mudança | `Cena::foraDoPrimeiroOctante` em `cena.cpp` | Mover uma peça com dx = −20: aparece um aviso vermelho embaixo da imagem. Sem aviso, está tudo no 1º octante |
| 1.3.1 Esfera | Topo da rainha e lâmpada | `objetos/esfera.cpp` | Aba **Cenário**: a lista mostra as primitivas de cada objeto |
| 1.3.1 Cilindro | Bases e golas das peças, pernas da mesa, fio da luminária | `objetos/cilindro.cpp` | Idem |
| 1.3.1 Cone | Corpos e coroas das peças, cúpula da luminária | `objetos/cone.cpp` | Idem |
| 1.3.1 Malha | Mesa, tabuleiro, piso, paredes e cruz dos reis (triângulos) | `objetos/malha.cpp` | Idem |
| 1.3.2 ≥ 4 materiais | 8: marfim, ébano, ouro, madeira, metal verde, parede, lâmpada e tabuleiro | `materiais/material.h`, valores em `cena_xadrez.cpp` | Selecionar uma peça e trocar o material na aba **Cenário** |
| 1.3.3 Textura | Uma imagem (`tabuleiro.png`) aplicada com coordenadas (u, v) | `materiais/textura.cpp` | Zoom no tabuleiro |

### 1.4 Transformações (`src/1_cenario/transformacoes/`, aba **Transformar**)

Cada objeto guarda os valores que aparecem nos campos (`ajustes.h`). A matriz é sempre recalculada a partir deles, nesta ordem:

**M = Espelho · Translação · Cisalhamento · Rotação · Escala**

Por isso o objeto muda na hora, e **Restaurar objeto** volta todos os campos (graus, escala, translação...) para o valor neutro.

| Requisito | Arquivo | Como demonstrar |
|---|---|---|
| 1.4.1 Translação | `translacao.cpp` | Campos dx, dy, dz, ou as setas do teclado |
| 1.4.2 Rotação em x, y ou z | `rotacao.cpp` (`rotacaoX/Y/Z`) | "Ângulo em x" = 90 deita a peça |
| 1.4.2 Eixo arbitrário, por **mudança de sistemas de coordenadas** | `rotacao.cpp` (`rotacaoArbitraria`) | Eixo (1, 1, 0) com ângulo 90 |
| 1.4.3 Escala | `escala.cpp` | Uniforme (um fator só) ou sx, sy, sz separados |
| 1.4.4 Cisalhamento (+0.5) | `cisalhamento.cpp` | `x += tg(θ)·y` com θ = 30: a peça inclina |
| 1.4.5 Espelho em plano arbitrário (+0.5) | `espelho.cpp` | Marcar "Espelhar em relação ao plano": com o plano x = 10, a peça vai para o outro lado do tabuleiro |

**Ponto fixo:** a rotação usa o centro do objeto; a escala e o cisalhamento usam o centro da base, para a peça continuar apoiada no tabuleiro. É a composição T(p) · M · T(−p), em `comPivo()`.

**Como as transformações funcionam no ray casting:** em vez de transformar a primitiva, o raio é levado ao espaço dela com M⁻¹, e a normal volta com (M⁻¹)ᵀ (`objetos/objeto.cpp`).

### 1.5 Fontes luminosas (`src/1_cenario/luzes/`, aba **Luzes**)

| Requisito | Na cena | Arquivo |
|---|---|---|
| 1.5.1 Pontual | Luz no teto | `pontual.cpp` |
| 1.5.2 Spot (+1.0) | Dentro da luminária, com 50° de abertura | `spot.cpp` |
| 1.5.3 Direcional (+0.5) | Luar | `direcional.cpp` |
| 1.5.4 Ambiente | Intensidade constante | `luz.h`, somada em `6_ray_casting/raycaster.cpp` |

Demonstração: desligar todas e ligar uma por vez. Diminuir a abertura do spot encolhe o círculo de luz.

## 2. Câmera (`src/2_camera/`, aba **Câmera**)

| Requisito | Onde |
|---|---|
| 2.1.1 Eye, 2.1.2 At | Campos x, y, z de cada ponto |
| 2.1.3 Up (é um **ponto**: vup = up − eye) | Com "Câmera em pé" marcado, Up acompanha o Eye. Desmarque para escolher outro ponto e girar a câmera em torno do eixo de visada |
| 2.2.1 Distância focal | Campo `d` |
| 2.2.2 Campo de visão | Campos `xmin, xmax, ymin, ymax` (janela em z = −d) |

A base (i, j, k) da câmera é calculada em `Camera::base()`.

## 3. Projeções (`src/3_projecoes/`, aba **Projeção**)

| Requisito | Como demonstrar |
|---|---|
| 3.1.1 Zoom out / zoom in | Botões da aba ou roda do mouse na imagem: mudam o tamanho da janela (`zoom()`) |
| 3.1.2.1 Um ponto de fuga (+0.5) | Botão "1 ponto": Eye − At só tem componente z |
| 3.1.2.2 Dois pontos de fuga (+0.5) | Botão "2 pontos": Eye − At tem componentes x e z |
| 3.1.2.3 Três pontos de fuga (+0.5) | Botão "3 pontos": Eye − At tem componentes x, y e z |
| 3.2 Ortográfica (+0.5) | Raios paralelos, perpendiculares ao plano |
| 3.3 Oblíqua (+0.5) | Raios paralelos inclinados: cavaleira (fator 1) ou cabinet (fator 0.5) |

As três projeções estão em `gerarRaio()` (`projecoes.cpp`), e a explicação dos pontos de fuga em `pontos_de_fuga.cpp`.

## 4. Sombra (`src/4_sombra/`, aba **Luzes**)

De cada ponto visível sai um **raio de sombra** até cada luz (`estaNaSombra()`). Se houver um objeto no caminho, aquela luz não ilumina o ponto. Dá para ligar e desligar na aba.

## 5. Interatividade (`src/5_interatividade/`)

| Requisito | Onde |
|---|---|
| 5.1 Pick | `pick.cpp`: lança o raio do pixel clicado e devolve o primeiro objeto atingido |
| 5.2 Interface gráfica (bônus) | `interface/`: um arquivo `aba_*.cpp` para cada aba |

## 6. Imagem por ray casting ≥ 500x500 (`src/6_ray_casting/`)

A imagem tem 600x600 pixels (`TAM_IMAGEM` em `interface.cpp`). `raycaster.cpp` calcula a cor de um raio (Phong), e `renderizador.cpp` percorre os pixels. Botão **Salvar PNG**.

---

## Roteiro sugerido para a apresentação (cerca de 5 min)

1. Aba **Cenário**: tema e primitivas de cada objeto. Trocar o material de uma peça.
2. Clicar em uma peça na imagem (**pick**) e, na aba **Transformar**, mostrar cada transformação. Usar **Restaurar objeto** entre uma e outra.
3. Aba **Luzes**: desligar e ligar cada luz, mexer na abertura do spot, desligar a sombra.
4. Aba **Câmera**: mudar Eye, At, Up, d e a janela.
5. Aba **Projeção**: zoom, 1, 2 e 3 pontos de fuga, ortográfica e oblíqua.
6. **Salvar PNG** (requisito 6).

Se o professor pedir para mudar a cena, edite `src/1_cenario/cena_xadrez.cpp` (cada peça é uma linha `criarRei(...)` ou `criarRainha(...)`) e rode `executar.bat`.
