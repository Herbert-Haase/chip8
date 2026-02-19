#include <chrono>
#include <cstdint>
#include <random>
#include <stdexcept>

#pragma once

inline constexpr unsigned int KEY_COUNT = 16;
inline constexpr unsigned int MEMORY_SIZE = 4096;
inline constexpr unsigned int REGISTER_COUNT = 16;
inline constexpr unsigned int STACK_LEVELS = 16;
inline constexpr unsigned int VIDEO_HEIGHT = 32;
inline constexpr unsigned int VIDEO_WIDTH = 64;

inline constexpr unsigned int FONTSET_SIZE = 80;
inline constexpr unsigned int FONTSET_START_ADDRESS = 0x50;
inline constexpr unsigned int START_ADDRESS = 0x200;

class Chip8 {
public:
  Chip8();
  void LoadROM(char const *filename);
  void Cycle();

  uint8_t keypad[KEY_COUNT]{};
  // on is 1 and off is 0
  uint8_t display[VIDEO_HEIGHT][VIDEO_WIDTH]{};

private:
  // Do nothing
  void OP_NULL();

  // CLS
  void OP_00E0();

  // RET
  void OP_00EE();

  // JP address
  void OP_1nnn();

  // CALL address
  void OP_2nnn();

  // SE Vx, byte
  void OP_3xkk();

  // SNE Vx, byte
  void OP_4xkk();

  // SE Vx, Vy
  void OP_5xy0();

  // LD Vx, byte
  void OP_6xkk();

  // ADD Vx, byte
  void OP_7xkk();

  // LD Vx, Vy
  void OP_8xy0();

  // OR Vx, Vy
  void OP_8xy1();

  // AND Vx, Vy
  void OP_8xy2();

  // XOR Vx, Vy
  void OP_8xy3();

  // ADD Vx, Vy
  void OP_8xy4();

  // SUB Vx, Vy
  void OP_8xy5();

  // SHR Vx
  void OP_8xy6();

  // SUBN Vx, Vy
  void OP_8xy7();

  // SHL Vx
  void OP_8xyE();

  // SNE Vx, Vy
  void OP_9xy0();

  // LD I, address
  void OP_Annn();

  // JP V0, address
  void OP_Bnnn();

  // RND Vx, byte
  void OP_Cxkk();

  // DRW Vx, Vy, height
  void OP_Dxyn();

  // SKP Vx
  void OP_Ex9E();

  // SKNP Vx
  void OP_ExA1();

  // LD Vx, DT
  void OP_Fx07();

  // LD Vx, K
  void OP_Fx0A();

  // LD DT, Vx
  void OP_Fx15();

  // LD ST, Vx
  void OP_Fx18();

  // ADD I, Vx
  void OP_Fx1E();

  // LD F, Vx
  void OP_Fx29();

  // LD B, Vx
  void OP_Fx33();

  // LD [I], Vx
  void OP_Fx55();

  // LD Vx, [I]
  void OP_Fx65();

  // +---------------+= 0xFFF (4095) End of Chip-8 RAM
  // | 0x200 to 0xFFF|
  // |     Chip-8    |
  // | Program / Data|
  // |     Space     |
  // +- - - - - - - -+= 0x600 (1536) Start of ETI 660 Chip-8 programs
  // |               |
  // |               |
  // +---------------+= 0x200 (512) Start of most Chip-8 programs
  // | 0x000 to 0x1FF|
  // | Reserved for  += 0x050-0x0A0: (16 built in characters 0 to F)
  // |  interpreter  |
  // +---------------+= 0x000 (0) Start of Chip-8 RAM
  uint8_t memory[MEMORY_SIZE]{};
  // sixteen 8-bit register, labeled V0 to VF
  uint8_t registers[REGISTER_COUNT]{};
  // 16-bit index-register
  uint16_t index = 0;
  // 16-bit program counter, 0x200-0xFFF
  uint16_t pc = 0;
  uint8_t delayTimer = 0;
  uint8_t soundTimer = 0;
  // 16-level stack
  uint16_t stack[STACK_LEVELS]{};
  // 8-bit stack pointer
  int8_t sp = 0;
  uint16_t opcode = 0;

  std::default_random_engine randGen;
  std::uniform_int_distribution<uint8_t> randByte;
};
