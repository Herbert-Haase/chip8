#include "chip8.hpp"
#include <stdint.h>

// CLS
// Clear the display.
void Chip8::OP_00E0() { memset(video, 0, sizeof(video)); }

// RET
// Return from the subroutine.
void Chip8::OP_00EE() {
  --sp;
  pc = stack[sp];
}

// JP addr
// Jump to location nnn.
// The interpreter sets the program counter to nnn.
void Chip8::OP_1nnn() {
  uint16_t address = opcode & 0x0FFFu;

  pc = address;
}

// CALL addr
// Call subroutine at nnn.
void Chip8::OP_2nnn() {
  uint16_t address = opcode & 0x0FFFu;

  stack[sp] = pc;
  ++sp;
  pc = address;
}

// SE Vx, byte
// Skip next instruction if Vx = kk.
void Chip8::OP_3xkk() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t byte = opcode & 0x00FFu;

  if (registers[Vx] == byte) {
    pc += 2;
  }
}

// SNE Vx, byte
// Skip next instruction if Vx != kk.
void Chip8::OP_4xkk() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t byte = opcode & 0x00FFu;

  if (registers[Vx] != byte) {
    pc += 2;
  }
}

// SE Vx, Vy
// Skip next instruction if Vx = Vy.
void Chip8::OP_5xy0() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  if (registers[Vx] == registers[Vy]) {
    pc += 2;
  }
}

// LD Vx, byte
// Set Vx = kk.
void Chip8::OP_6xkk() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t byte = opcode & 0x00FFu;

  registers[Vx] = byte;
}

// ADD Vx, byte
// Set Vx = Vx + kk.
void Chip8::OP_7xkk() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t byte = opcode & 0x00FFu;

  registers[Vx] += byte;
}

// LD Vx, Vy
// Set Vx = Vy.
void Chip8::OP_8xy0() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  registers[Vx] = registers[Vy];
}

// OR Vx, Vy
// Set Vx = Vx OR Vy.
void Chip8::OP_8xy1() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  registers[Vx] |= registers[Vy];
}

// AND Vx, Vy
// Set Vx = Vx AND Vy.
void Chip8::OP_8xy2() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  registers[Vx] &= registers[Vy];
}

// XOR Vx, Vy
// Set Vx = Vx XOR Vy.
void Chip8::OP_8xy3() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  registers[Vx] ^= registers[Vy];
}

// ADD Vx, Vy
// Set Vx = Vx + Vy, set VF = carry.
// The values of Vx and Vy are added together. If the result is greater than 8
// bits (i.e., > 255,) VF is set to 1, otherwise 0. Only the lowest 8 bits of
// the result are kept, and stored in Vx.
void Chip8::OP_8xy4() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  uint16_t sum = registers[Vx] + registers[Vy];

  if (sum > 255U) {
    registers[0xF] = 1;
  } else {
    registers[0xF] = 0;
  }

  registers[Vx] = sum & 0xFFu;
}

// SUB Vx, Vy
// Set Vx = Vx - Vy, set VF = NOT borrow.
// If Vx > Vy, then VF is set to 1, otherwise 0. Then Vy is subtracted from Vx,
// and the results stored in Vx.
void Chip8::OP_8xy5() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  if (registers[Vx] > registers[Vy]) {
    registers[0xF] = 1;
  } else {
    registers[0xF] = 0;
  }

  registers[Vx] -= registers[Vy];
}

// SHR Vx
// Set Vx = Vx >> 1.
// If the least-significant bit of Vx is 1, then VF is set to 1, otherwise 0.
// Then Vx is divided by 2.
void Chip8::OP_8xy6() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  // Save LSB in VF
  registers[0xF] = (registers[Vx] & 0x1u);

  registers[Vx] >>= 1;
}

// SUBN Vx, Vy
// Set Vx = Vy - Vx, set VF = NOT borrow.
// If Vy > Vx, then VF is set to 1, otherwise 0. Then Vx is subtracted from Vy,
// and the results stored in Vx.
void Chip8::OP_8xy7() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  if (registers[Vy] > registers[Vx]) {
    registers[0xF] = 1;
  } else {
    registers[0xF] = 0;
  }

  registers[Vx] = registers[Vy] - registers[Vx];
}

// SHL Vx {, Vy}
// Set Vx = Vx << 1.
// If the most-significant bit of Vx is 1, then VF is set to 1, otherwise to 0.
// Then Vx is multiplied by 2.
void Chip8::OP_8xyE() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  // Save MSB in VF
  registers[0xF] = (registers[Vx] & 0x80u) >> 7u;
  registers[Vx] <<= 1;
}

// SNE Vx, Vy
// Skip next instruction if Vx != Vy.
void Chip8::OP_9xy0() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;

  if (registers[Vx] != registers[Vy]) {
    pc += 2;
  }
}

// LD I, addr
// Set I = nnn.
void Chip8::OP_Annn() {
  uint16_t address = opcode & 0x0FFFu;
  index = address;
}

// JP V0, addr
// Jump to location nnn + V0.
void Chip8::OP_Bnnn() {
  uint16_t address = opcode & 0x0FFFu;
  pc = registers[0] + address;
}

// RND Vx, byte
// Set Vx = random byte AND kk.
void Chip8::OP_Cxkk() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t byte = opcode & 0x00FFu;

  registers[Vx] = randByte(randGen) & byte;
}

// DRW Vx, Vy, nibble
// Display n-byte sprite starting at memory location I at (Vx, Vy), set VF =
// collision. The interpreter reads n bytes from memory, starting at the address
// stored in I. These bytes are then displayed as sprites on screen at
// coordinates (Vx, Vy). Sprites are XORed onto the existing screen. If this
// causes any pixels to be erased, VF is set to 1, otherwise it is set to 0. If
// the sprite is positioned so part of it is outside the coordinates of the
// display, it wraps around to the opposite side of the screen.
void Chip8::OP_Dxyn() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t Vy = (opcode & 0x00F0u) >> 4u;
  uint8_t height = opcode & 0x000Fu;

  // Wrap if going beyond screen boundaries
  uint8_t xPos = registers[Vx] % VIDEO_WIDTH;
  uint8_t yPos = registers[Vy] % VIDEO_HEIGHT;

  registers[0xF] = 0;

  for (unsigned int row = 0; row < height; ++row) {
    uint8_t spriteByte = memory[index + row];

    for (unsigned int col = 0; col < 8; ++col) {
      uint8_t spritePixel = spriteByte & (0x80u >> col);
      uint32_t *screenPixel = &video[(yPos + row) * VIDEO_WIDTH + (xPos + col)];

      // Sprite pixel is on
      if (spritePixel) {
        // Screen pixel also on - collision
        if (*screenPixel == 0xFFFFFFFF) {
          registers[0xF] = 1;
        }

        // Effectively XOR with the sprite pixel
        *screenPixel ^= 0xFFFFFFFF;
      }
    }
  }
}

// SKP Vx
// Skip next instruction if key with the value of Vx is pressed.
void Chip8::OP_Ex9E() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  uint8_t key = registers[Vx];

  if (keypad[key]) {
    pc += 2;
  }
}

// SKNP Vx
// Skip next instruction if key with the value of Vx is not pressed.
void Chip8::OP_ExA1() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  uint8_t key = registers[Vx];

  if (!keypad[key]) {
    pc += 2;
  }
}

// LD Vx, DT
// Set Vx = delay timer value.
void Chip8::OP_Fx07() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  registers[Vx] = delayTimer;
}

// LD Vx, K
// Wait for a key press, store the value of the key in Vx.
void Chip8::OP_Fx0A() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  for (uint8_t key = 0; key < 16; ++key) {
    if (keypad[key]) {
      registers[Vx] = key;
      return;
    }
  }

  // No key pressed: repeat this instruction
  pc -= 2;
}

// LD DT, Vx
// Set delay timer = Vx.
void Chip8::OP_Fx15() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  delayTimer = registers[Vx];
}

// LD ST, Vx
// Set sound timer = Vx.
void Chip8::OP_Fx18() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  soundTimer = registers[Vx];
}

// ADD I, Vx
// Set I = I + Vx.
void Chip8::OP_Fx1E() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  index += registers[Vx];
}

// LD F, Vx
// Set I = location of sprite for digit Vx.
void Chip8::OP_Fx29() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t digit = registers[Vx];
  index = FONTSET_START_ADDRESS + (5 * digit);
}

// LD B, Vx
// Store BCD representation of Vx in memory locations I, I+1, and I+2.
// The interpreter takes the decimal value of Vx, and places the hundreds digit
// in memory at location in I, the tens digit at location I+1, and the ones
// digit at location I+2.
void Chip8::OP_Fx33() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;
  uint8_t value = registers[Vx];

  // Ones-place
  memory[index + 2] = value % 10;
  value /= 10;

  // Tens-place
  memory[index + 1] = value % 10;
  value /= 10;

  // Hundreds-place
  memory[index] = value % 10;
}

// LD [I], Vx
// Store registers V0 through Vx in memory starting at location I.
void Chip8::OP_Fx55() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  for (uint8_t i = 0; i <= Vx; ++i) {
    memory[index + i] = registers[i];
  }
}

// LD Vx, [I]
// Read registers V0 through Vx from memory starting at location I.
void Chip8::OP_Fx65() {
  uint8_t Vx = (opcode & 0x0F00u) >> 8u;

  for (uint8_t i = 0; i <= Vx; ++i) {
    registers[i] = memory[index + i];
  }
}
