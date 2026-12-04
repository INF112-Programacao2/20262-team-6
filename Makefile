ifeq ($(OS),Windows_NT)
    SFML = C:/SFML/SFML-3.1.0
    SFML_INC = -I$(SFML)/include -DSFML_STATIC
    SFML_LIB = -L$(SFML)/lib -static \
               -lsfml-graphics-s -lsfml-window-s -lsfml-system-s \
               -lharfbuzz -lfreetype -lopengl32 -lwinmm -lgdi32
    EXE = .exe
else
    SFML_INC = $(shell pkg-config --cflags sfml-graphics)
    SFML_LIB = $(shell pkg-config --libs sfml-graphics sfml-window sfml-system)
    EXE =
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
	mkdir -p $(BUILD)

run: $(JOGO)
	$(VALGRIND) ./$(JOGO) gui $(LOAD) $(SAVE)

headless: $(JOGO)
	$(VALGRIND) ./$(JOGO) headless $(LOAD) $(SAVE) $(STATS)

tui:  $(JOGO)
	$(VALGRIND) ./$(JOGO) tui $(LOAD) $(SAVE) $(STATS)

clean:
	rm -f $(BUILD)/*.o $(BUILD)/*.d $(BUILD)/jogo $(BUILD)/jogo.exe


-include $(BUILD)/*.d

.PHONY: all run headless tui clean
