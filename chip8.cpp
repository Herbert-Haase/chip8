#include "chip8.hpp"
#include <fstream>
#include <stdint.h>

// see memory
const uint16_t START_ADDRESS = 0x200;
const uint8_t FONTSET_START_ADDRESS = 0x50;
// 5 bytes * 16 characters
const uint8_t FONTSET_SIZE = 80;

const uint8_t fontset[FONTSET_SIZE] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

Chip8::Chip8() {
  pc = START_ADDRESS;

  // Load fonts into memory
  for (std::size_t i = 0; i < FONTSET_SIZE; ++i) {
    memory[FONTSET_START_ADDRESS + 1] = fontset[i];
  }
}

void Chip8::LoadROM(char const *filename) {
  // short version for fopen and fseek
  std::ifstream file(filename, std::ios::binary | std::ios::ate);

  if (file.is_open()) {
    // ftell and malloc
    std::streampos size = file.tellg();
    char *buffer = new char[size];

    // fseek, fread, and fclose
    file.seekg(0, std::ios::beg);
    file.read(buffer, size);
    file.close();

    for (std::size_t i = 0; i < size; ++i) {
      memory[START_ADDRESS + i] = buffer[i];
    }

    delete[] buffer;
  }
}

// CLS
// Clear the display
void Chip8::OP_00E0() { memset(video, 0, sizeof(video)); }

// RET
// Return from the subroutine
void Chip8::OP_00EE() {
  --sp;
  pc = stack[sp];
}
