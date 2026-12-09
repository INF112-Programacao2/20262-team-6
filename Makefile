ifeq ($(OS),Windows_NT)
    SFML = C:/SFML/SFML-3.1.0
    SFML_INC = -I$(SFML)/include -DSFML_STATIC
    SFML_LIB = -L$(SFML)/lib -static \
               -lsfml-graphics-s -lsfml-window-s -lsfml-system-s \
               -lharfbuzz -lfreetype -lopengl32 -lwinmm -lgdi32
    EXE = .exe
    # no Windows nao existe rm nem mkdir -p, entao usa os comandos do cmd
    SHELL = cmd.exe
    APAGAR = del /Q /F build\*.o build\*.d build\jogo.exe 2>nul
    CRIAR_PASTA = if not exist build mkdir build
    EXECUTAR = build\jogo.exe
else
    SFML_INC = $(shell pkg-config --cflags sfml-graphics)
    SFML_LIB = $(shell pkg-config --libs sfml-graphics sfml-window sfml-system)
    EXE =
    APAGAR = rm -f build/*.o build/*.d build/jogo
    CRIAR_PASTA = mkdir -p build
    EXECUTAR = ./build/jogo
endif

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude $(SFML_INC) -MMD -MP
LDLIBS = $(SFML_LIB)

BUILD = build

SRCS = $(wildcard src/*.cpp)
OBJS = $(patsubst src/%.cpp, $(BUILD)/%.o, $(SRCS))
JOGO = $(BUILD)/jogo$(EXE)

# sistema de debuging para usar o valgrind
DEBUG = 0
VALGRIND =
ifeq ($(DEBUG),1)
    CXXFLAGS += -g
    ifneq ($(OS),Windows_NT)
        VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes
    endif
endif

# arquivos usados pelos alvos que executam o jogo
LOAD = in/config.txt
SAVE = out/save.txt
STATS = out/stats.txt

all: $(JOGO)

$(JOGO): $(OBJS)
	$(CXX) $^ -o $@ $(LDLIBS)

# compila cada .cpp em um .o separado, para recompilar so o que mudou
$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD):
	$(CRIAR_PASTA)

run: $(JOGO)
	$(VALGRIND) $(EXECUTAR) gui $(LOAD) $(SAVE)

headless: $(JOGO)
	$(VALGRIND) $(EXECUTAR) headless $(LOAD) $(SAVE) $(STATS)

tui: $(JOGO)
	$(VALGRIND) $(EXECUTAR) tui $(LOAD) $(SAVE) $(STATS)

clean:
	$(APAGAR)


-include $(BUILD)/*.d

.PHONY: all run headless tui clean
