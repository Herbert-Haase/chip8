# Compiler and flags
CXX = g++
CXXFLAGS = -g -Wall -Wextra -Werror -std=c++23 -pedantic \
           -Iinclude $(shell sdl2-config --cflags)

LDFLAGS = $(shell sdl2-config --libs)

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)

EXEC = chip8

all: $(EXEC)

# Link
$(EXEC): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

# Compile
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
clean:
	rm -f $(EXEC) $(OBJ)

lsp:
	bear -- make clean all

.PHONY: all clean lsp
