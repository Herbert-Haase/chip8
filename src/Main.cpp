#include "Chip8.hpp"
#include "Platform.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>

constexpr int VIDEO_SCALE = 10;

int main(int argc, char **argv) {
  if (argc != 3) {
    std::cerr << "Usage: " << argv[0] << " <Delay> <ROM>\n";
    return EXIT_FAILURE;
  }

  int cycleDelay = 0;

  try {
    cycleDelay = std::stoi(argv[1]);
  } catch (const std::exception &e) {
    std::cerr << "Error: Delay must be a valid integer.\n";
    return EXIT_FAILURE;
  }

  char const *romFilename = argv[2];

  Platform platform("CHIP-8 Emulator", VIDEO_WIDTH * VIDEO_SCALE,
                    VIDEO_HEIGHT * VIDEO_SCALE, VIDEO_WIDTH, VIDEO_HEIGHT);

  Chip8 chip8;
  chip8.LoadROM(romFilename);

  auto lastCycleTime = std::chrono::high_resolution_clock::now();
  bool quit = false;

  while (!quit) {
    quit = platform.ProcessInput(chip8.keypad);

    auto currentTime = std::chrono::high_resolution_clock::now();
    float dt = std::chrono::duration<float, std::chrono::milliseconds::period>(
                   currentTime - lastCycleTime)
                   .count();

    if (dt >= cycleDelay) {
      lastCycleTime = currentTime;

      chip8.Cycle();

      platform.Update(&chip8.display[0][0], VIDEO_WIDTH, VIDEO_HEIGHT);
    }
  }

  return EXIT_SUCCESS;
}
