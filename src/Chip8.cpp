#include "Chip8.hpp"
#include <chrono>
#include <cstdint>
#include <fstream>
#include <random>
#include <iostream>


uint8_t fontset[FONTSET_SIZE] = {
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

Chip8::Chip8()
    : randGen(std::chrono::system_clock::now().time_since_epoch().count()) {
  // Initialize PC
  pc = START_ADDRESS;

  // Load fonts into memory
  for (unsigned int i = 0; i < FONTSET_SIZE; ++i) {
    memory[FONTSET_START_ADDRESS + i] = fontset[i];
  }

  // Initialize RNG
  randByte = std::uniform_int_distribution<uint8_t>(0, 255U);
}

void Chip8::LoadROM(char const *filename) {
  std::ifstream file(filename, std::ios::binary | std::ios::ate);

  if (file.is_open()) {
    std::streamsize size = file.tellg();
    constexpr unsigned int max_rom_size = MEMORY_SIZE - START_ADDRESS;

    if (size > 0 && static_cast<unsigned int>(size) <= max_rom_size) {
      file.seekg(0, std::ios::beg);

      file.read(reinterpret_cast<char *>(&memory[START_ADDRESS]), size);
    } else {
      std::cerr << "Error: ROM size " << size << " exceeds available memory "
                << max_rom_size << ".\n";
    }

    file.close();
  } else {
    std::cerr << "Error: Could not open ROM file: " << filename << "\n";
  }
}

void Chip8::Cycle() {
    // Fetch
    opcode = (memory[pc] << 8u) | memory[pc + 1];

    pc += 2;

    // Decode and Execute
    switch (opcode & 0xF000u) {
        case 0x0000:
            switch (opcode & 0x000Fu) {
                case 0x0000: OP_00E0(); break; // CLS
                case 0x000E: OP_00EE(); break; // RET
                default:     OP_NULL(); break;
            }
            break;

        case 0x1000: OP_1nnn(); break; // JP addr
        case 0x2000: OP_2nnn(); break; // CALL addr
        case 0x3000: OP_3xkk(); break; // SE Vx, byte
        case 0x4000: OP_4xkk(); break; // SNE Vx, byte
        case 0x5000: OP_5xy0(); break; // SE Vx, Vy
        case 0x6000: OP_6xkk(); break; // LD Vx, byte
        case 0x7000: OP_7xkk(); break; // ADD Vx, byte

        case 0x8000:
            switch (opcode & 0x000Fu) {
                case 0x0: OP_8xy0(); break; // LD Vx, Vy
                case 0x1: OP_8xy1(); break; // OR Vx, Vy
                case 0x2: OP_8xy2(); break; // AND Vx, Vy
                case 0x3: OP_8xy3(); break; // XOR Vx, Vy
                case 0x4: OP_8xy4(); break; // ADD Vx, Vy
                case 0x5: OP_8xy5(); break; // SUB Vx, Vy
                case 0x6: OP_8xy6(); break; // SHR Vx
                case 0x7: OP_8xy7(); break; // SUBN Vx, Vy
                case 0xE: OP_8xyE(); break; // SHL Vx
                default:  OP_NULL(); break;
            }
            break;

        case 0x9000: OP_9xy0(); break; // SNE Vx, Vy
        case 0xA000: OP_Annn(); break; // LD I, addr
        case 0xB000: OP_Bnnn(); break; // JP V0, addr
        case 0xC000: OP_Cxkk(); break; // RND Vx, byte
        case 0xD000: OP_Dxyn(); break; // DRW Vx, Vy, nibble

        case 0xE000:
            switch (opcode & 0x00FFu) {
                case 0x9E: OP_Ex9E(); break; // SKP Vx
                case 0xA1: OP_ExA1(); break; // SKNP Vx
                default:   OP_NULL(); break;
            }
            break;

        case 0xF000:
            switch (opcode & 0x00FFu) {
                case 0x07: OP_Fx07(); break; // LD Vx, DT
                case 0x0A: OP_Fx0A(); break; // LD Vx, K
                case 0x15: OP_Fx15(); break; // LD DT, Vx
                case 0x18: OP_Fx18(); break; // LD ST, Vx
                case 0x1E: OP_Fx1E(); break; // ADD I, Vx
                case 0x29: OP_Fx29(); break; // LD F, Vx
                case 0x33: OP_Fx33(); break; // LD B, Vx
                case 0x55: OP_Fx55(); break; // LD [I], Vx
                case 0x65: OP_Fx65(); break; // LD Vx, [I]
                default:   OP_NULL(); break;
            }
            break;

        default:
            OP_NULL();
            break;
    }

    // Update Timers
    if (delayTimer > 0) --delayTimer;
    if (soundTimer > 0) --soundTimer;
}
