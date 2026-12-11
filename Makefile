CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude $(shell pkg-config --cflags sdl2 SDL2_image SDL2_mixer SDL2_ttf)
LDLIBS := $(shell pkg-config --libs sdl2 SDL2_image SDL2_mixer SDL2_ttf)
SOURCES := $(wildcard src/*.cpp)
TARGET := game

.PHONY: all clean debug release

all: $(TARGET)

$(TARGET): $(SOURCES) $(wildcard include/*.h)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@ $(LDLIBS)

# make debug: desenha as caixas de colisao. make release: versao normal.
debug: CXXFLAGS += -DDEBUG -g
debug release:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET)
