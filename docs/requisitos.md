# Requisitos do trabalho: onde estão e como demonstrar

Cada item abaixo diz **como foi feito**, **em que arquivo** e **o que mostrar na apresentação**.

## 1. Cenário

| Requisito | Como foi feito | Arquivo | Como demonstrar |
|---|---|---|---|
| 1.1 Coerência temática | Sala com mesa, tabuleiro, peças numa posição de meio-jogo, relógio de xadrez, peça capturada e uma luminária pendente | `src/cena/cena_xadrez.cpp` | Mostrar a cena padrão |
| 1.2 1º octante | Tudo é montado com x, y, z ≥ 0 (piso a partir de (0,0,0), paredes nos planos x = 0 e z = 0). A caixa envolvente de cada objeto é verificada | `Cena::tudoNoPrimeiroOctante` em `src/cena/cena.cpp` | Aba **Cena**: "Todos os objetos estão no 1º octante". Aba **Objeto**: "Caixa mín" do selecionado |
| 1.3.1 Esfera | Cabeças dos peões e bispos, topo da rainha, lâmpada | `src/geometria/esfera.cpp` | Selecionar um peão: "Partes: ... Esfera" |
| 1.3.1 Cilindro | Bases das peças, corpo da torre, pernas da mesa, fio da luminária, mostradores e botões do relógio | `src/geometria/cilindro.cpp` | Selecionar a torre |
| 1.3.1 Cone | Corpos de peão, bispo, rainha e rei, coroas (cone invertido), cúpula da luminária | `src/geometria/cone.cpp` | Selecionar a luminária |
| 1.3.1 Malha | Mesa, tabuleiro, piso, paredes, relógio, cruz do rei e ameias da torre (malhas de triângulos) | `src/geometria/malha.cpp` | Selecionar o relógio ou o rei |
| 1.3.2 ≥ 4 materiais | 13 materiais: marfim, ébano, ouro, madeira, tabuleiro, piso, metal verde, metal escuro, nogueira, creme, plástico vermelho, parede, lâmpada | `cena_xadrez.cpp` (seção MATERIAIS) | Aba **Objeto**: trocar o material de uma peça na caixa "Material" |
| 1.3.3 Textura | 3 texturas de imagem (tabuleiro, madeira da mesa, piso) com mapeamento (u, v) | `src/cena/textura.cpp`, `Malha::adicionarCaixa` | Mostrar o tabuleiro de perto (zoom in) |

## 1.4 Transformações (aba **Objeto**, botão APLICAR)

Cada objeto guarda uma matriz `transformacao`. Aplicar uma transformação T faz `transformacao = T * transformacao`. O ray caster leva o raio para o espaço local com a inversa (ver `src/geometria/primitiva.h`), então todas as transformações funcionam em todas as primitivas.

| Requisito | Função | Como demonstrar |
|---|---|---|
| 1.4.1 Translação | `translacao()` | Setas do teclado ou "Translação" com dx, dy, dz |
| 1.4.2 Rotação em X, Y ou Z | `rotacaoX/Y/Z()` com pivô no centro do objeto (`comPivo`) | "Rotação", Eixo X/Y/Z |
| 1.4.2 Eixo arbitrário por **mudança de base** | `rotacaoArbitrariaMudancaDeBase()` | "Rotação", Arbitrário, "Mudança de base" |
| 1.4.2 Eixo arbitrário por **quatérnio** | `rotacaoArbitrariaQuaternio()` + `src/matematica/quaternio.cpp` | "Rotação", Arbitrário, "Quatérnio". O peão deitado na mesa foi montado assim |
| 1.4.3 Escala | `escala()` com pivô no centro da base | "Escala" (uniforme ou sx, sy, sz) |
| 1.4.4 Cisalhamento (+0.5) | `cisalhamento(afetado, referencia, angulo)` | "Cisalham.", por exemplo x += tg(a)·y: a peça "entorta" |
| 1.4.5 Espelho em plano arbitrário (+0.5) | `espelho(ponto, normal)`: p' = p − 2((p − p0)·n) n | "Espelho" com o plano x = 10 (meio do tabuleiro): a peça vai para o lado oposto |

Depois de aplicar, a matriz 4x4 usada aparece no painel, o que ajuda a explicar.

## 1.5 Fontes luminosas (aba **Luzes**)

| Requisito | Na cena | Arquivo |
|---|---|---|
| Pontual (obrigatória) | "Luz pontual (teto)" | `src/luzes/luz.cpp` |
| Spot (+1.0) | "Spot da luminária": aponta para baixo, abertura de 50°, borda suave | `LuzSpot::iluminar` |
| Direcional (+0.5) | "Luar (direcional)" | `LuzDirecional::iluminar` |
| Ambiente (obrigatória) | Luz ambiente | `LuzAmbiente` |

Demonstração: desligar todas e ligar uma por vez. Diminuir a abertura do spot mostra o círculo de luz ficando menor.

## 2. Câmera (aba **Câmera**)

| Requisito | Onde |
|---|---|
| Eye, At, Up (up é um **ponto**: vup = up − eye) | `Camera::base()` em `src/camera/camera.cpp` |
| Distância focal d | slider `d` |
| Janela xmin, xmax, ymin, ymax | sliders (a janela fica em z = −d nas coordenadas de câmera) |

## 3. Projeções (aba **Projeção**)

| Requisito | Como demonstrar |
|---|---|
| 3.1.1 Zoom out / zoom in | Botões "Zoom out" e "Zoom in" (aumentam/diminuem a janela) ou a roda do mouse. O campo de visão em graus aparece embaixo |
| 3.1.2.1 1 ponto de fuga (+0.5) | Botão "1 ponto de fuga": visada paralela ao eixo z |
| 3.1.2.2 2 pontos de fuga (+0.5) | Botão "2 pontos de fuga": visada horizontal na diagonal |
| 3.1.2.3 3 pontos de fuga (+0.5) | Botão "3 pontos de fuga": visada diagonal, de cima |
| 3.2 Ortográfica (+0.5) | "Ortográfica": raios paralelos a −k |
| 3.3 Oblíqua (+0.5) | "Oblíqua": raios paralelos inclinados; botões Cavaleira e Gabinete |

O código das três projeções está em `Camera::gerarRaio()`.

## 4. Sombra

Para cada luz, um **raio de sombra** sai do ponto atingido em direção à luz. Se algum objeto estiver no caminho, aquela luz não ilumina o ponto (`Cena::bloqueado` e `corDoRaio` em `src/render/raycaster.cpp`). Dá para ligar e desligar na aba **Cena**.

## 5. Interatividade

| Requisito | Onde |
|---|---|
| 5.1 Pick | Função `pick()` em `src/render/raycaster.cpp`: lança o raio do pixel clicado e devolve o primeiro objeto atingido. O objeto é a peça inteira, não só uma parte |
| 5.2 Interface gráfica (bônus) | `src/ui/interface.cpp` (raygui) |

## 6. Imagem por ray casting ≥ 500x500

A imagem tem 600x600 pixels (`TAM_IMAGEM` em `interface.cpp`). Botão **Salvar imagem (PNG)** na aba Cena, ou pela linha de comando: `xadrez.exe --salvar renders/x.png`.

## 7. Criatividade e beleza

Texturas geradas por código (`ferramentas/gerar_texturas.cpp`), luminária pendente com spot dramático, paredes e rodapé, relógio de xadrez, peça capturada deitada e antisserrilhamento opcional.

---

## Roteiro sugerido para a apresentação (cerca de 5 min)

1. Abrir o programa e mostrar a cena: coerência, 1º octante (aba Cena).
2. Clicar em peças (**pick**) e mostrar os tipos de primitiva e o material de cada uma. Trocar um material.
3. Aba Objeto: aplicar translação, rotação em Y, rotação arbitrária (os dois métodos), escala, cisalhamento e espelho. Mostrar a matriz. Usar "Restaurar objeto" entre um e outro.
4. Aba Luzes: desligar e ligar cada luz e mexer na abertura do spot. Na aba Cena, desligar e ligar as sombras.
5. Aba Câmera: mudar eye/at/up e fazer zoom in e zoom out.
6. Aba Projeção: 1, 2 e 3 pontos de fuga, ortográfica e oblíqua.
7. Salvar o PNG (≥ 500x500).

Se o professor pedir para mudar algo na hora: selecione o objeto e use a aba Objeto; para adicionar peças, use **Duplicar**; para mudanças maiores, edite `src/cena/cena_xadrez.cpp` (cada peça é uma linha `criarPeca(...)`) e rode `executar.bat`.
