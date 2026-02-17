#include <cstdint>
#include <stdexcept>

// uint16_t pop();
// void push(uint16_t value);

class Chip8 {
public:
  // sixteen 8-bit register, labeled V0 to VF
  uint8_t registers[16]{};
  // +---------------+= 0xFFF (4095) End of Chip-8 RAM
  // |               |
  // | 0x200 to 0xFFF|
  // |     Chip-8    |
  // | Program / Data|
  // |     Space     |
  // |               |
  // +- - - - - - - -+= 0x600 (1536) Start of ETI 660 Chip-8 programs
  // |               |
  // |               |
  // +---------------+= 0x200 (512) Start of most Chip-8 programs
  // | 0x000 to 0x1FF|
  // | Reserved for  += 0x050-0x0A0: (16 built in characters 0 to F)
  // |  interpreter  |
  // +---------------+= 0x000 (0) Start of Chip-8 RAM
  uint8_t memory[4096]{};
  // 16-bit index-register
  uint16_t index = 0;
  // 16-bit program counter, 0x200-0xFFF
  uint16_t pc = 0;

// 16-level stack
#define STACK_SIZE 16
  uint16_t stack[STACK_SIZE] = {0};
  // 8-bit stack pointer
  int8_t sp = 0;

  uint16_t pop() {
    if (sp < 0)
      throw std::runtime_error("Stackunderflow");
    return stack[sp--];
  }
  void push(uint16_t value) {
    if (sp == STACK_SIZE - 1)
      throw std::runtime_error("Stackoverflow");
    stack[sp++] = value;
  }

  uint8_t delayTimer = 0;
  //sdl
  uint8_t soundTimer = 0;
  uint8_t keypad[16] = {0};
  // on is 0xFFFFFFFF and off is 0x00000000
  uint32_t video[64*32] = {0};
  uint16_t opcode = 0;
};
