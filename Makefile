# ===========================================================================
#  Makefile do projeto Mesa de Xadrez (ray casting)
#
#  mingw32-make            compila o programa (xadrez.exe)
#  mingw32-make texturas   gera de novo as imagens de assets/texturas
#  mingw32-make limpar     apaga os executaveis
#
#  No Linux/macOS use "make" no lugar de "mingw32-make".
# ===========================================================================

CXX        = g++
RAYLIB     = bibliotecas/raylib/src
FONTES     = $(wildcard src/*.cpp) $(wildcard src/*/*.cpp)
CABECALHOS = $(wildcard src/*/*.h)
# -isystem: avisos das bibliotecas de terceiros não aparecem, só os do nosso código
CXXFLAGS   = -std=c++14 -O2 -Wall -Wextra -Isrc -isystem $(RAYLIB) -isystem bibliotecas/raygui

ifeq ($(OS),Windows_NT)
    ALVO = xadrez.exe
    GERADOR = gerar_texturas.exe
    LIBS = -L$(RAYLIB) -lraylib -lopengl32 -lgdi32 -lwinmm -static
    # MinGW-w64 (GCC novo) tem std::thread: o render usa todos os nucleos.
    ifneq (,$(findstring w64,$(shell $(CXX) -dumpmachine)))
        CXXFLAGS += -pthread
        LIBS += -pthread
    endif
else
    ALVO = xadrez
    GERADOR = gerar_texturas
    CXXFLAGS += -pthread
    LIBS = -L$(RAYLIB) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

$(ALVO): $(FONTES) $(CABECALHOS)
	$(CXX) $(CXXFLAGS) $(FONTES) -o $(ALVO) $(LIBS)

texturas: ferramentas/gerar_texturas.cpp
	$(CXX) $(CXXFLAGS) ferramentas/gerar_texturas.cpp -o $(GERADOR) $(LIBS)
	./$(GERADOR)

limpar:
	-rm -f $(ALVO) $(GERADOR)

.PHONY: texturas limpar
