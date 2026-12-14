# ===========================================================================
#  Makefile do projeto Xeque-mate (ray casting)
#
#  mingw32-make            compila o programa (xadrez.exe)
#  mingw32-make limpar     apaga os executaveis
#
#  No Linux/macOS use "make" no lugar de "mingw32-make".
# ===========================================================================

CXX        = g++
RAYLIB     = bibliotecas/raylib/src
FONTES     = $(wildcard src/*.cpp src/*/*.cpp src/*/*/*.cpp)
CABECALHOS = $(wildcard src/*/*.h src/*/*/*.h)
# -isystem: avisos das bibliotecas de terceiros não aparecem, só os do nosso código
CXXFLAGS   = -std=c++14 -O2 -Wall -Wextra -Isrc -isystem $(RAYLIB) -isystem bibliotecas/raygui

ifeq ($(OS),Windows_NT)
    ALVO = xadrez.exe
    LIBS = -L$(RAYLIB) -lraylib -lopengl32 -lgdi32 -lwinmm -static
else
    ALVO = xadrez
    LIBS = -L$(RAYLIB) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

$(ALVO): $(FONTES) $(CABECALHOS)
	$(CXX) $(CXXFLAGS) $(FONTES) -o $(ALVO) $(LIBS)

limpar:
	-rm -f $(ALVO)

.PHONY: limpar
