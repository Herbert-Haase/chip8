#include "Platform.hpp"
#include <SDL2/SDL.h>
#include <iostream>
#include <vector>

Platform::Platform(const char *title, int windowWidth, int windowHeight,
                   int textureWidth, int textureHeight) {
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError()
              << std::endl;
  }

  window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight,
                            SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

  if (!window) {
    std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError()
              << std::endl;
  }

  // Create Renderer (Hardware accelerated)
  renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError()
              << std::endl;
  }

  // Create Texture (Streaming access for frequent updates)
  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                              SDL_TEXTUREACCESS_STREAMING, textureWidth,
                              textureHeight);
  if (!texture) {
    std::cerr << "Texture could not be created! SDL_Error: " << SDL_GetError()
              << std::endl;
  }
}

Platform::~Platform() {
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void Platform::Update(uint8_t const *buffer, int textureWidth,
                      int textureHeight) {
  std::vector<uint32_t> pixels(textureWidth * textureHeight);

  for (int i = 0; i < (textureWidth * textureHeight); ++i) {
    uint8_t pixelValue = buffer[i];

    if (pixelValue == 1) {
      pixels[i] = 0xFFFFFFFF; // White
    } else {
      pixels[i] = 0x000000FF; // Black
    }
  }

  SDL_UpdateTexture(texture, nullptr, pixels.data(), textureWidth * sizeof(uint32_t));

  SDL_RenderClear(renderer);
  SDL_RenderCopy(renderer, texture, nullptr, nullptr);
  SDL_RenderPresent(renderer);
}

bool Platform::ProcessInput(uint8_t *keys) {
  bool quit = false;
  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    switch (event.type) {
    case SDL_QUIT: {
      quit = true;
    } break;

    case SDL_KEYDOWN: {
      switch (event.key.keysym.sym) {
      case SDLK_ESCAPE:
        quit = true;
        break;
      case SDLK_x:
        keys[0] = 1;
        break;
      case SDLK_1:
        keys[1] = 1;
        break;
      case SDLK_2:
        keys[2] = 1;
        break;
      case SDLK_3:
        keys[3] = 1;
        break;
      case SDLK_q:
        keys[4] = 1;
        break;
      case SDLK_w:
        keys[5] = 1;
        break;
      case SDLK_e:
        keys[6] = 1;
        break;
      case SDLK_a:
        keys[7] = 1;
        break;
      case SDLK_s:
        keys[8] = 1;
        break;
      case SDLK_d:
        keys[9] = 1;
        break;
      case SDLK_z:
        keys[0xA] = 1;
        break;
      case SDLK_c:
        keys[0xB] = 1;
        break;
      case SDLK_4:
        keys[0xC] = 1;
        break;
      case SDLK_r:
        keys[0xD] = 1;
        break;
      case SDLK_f:
        keys[0xE] = 1;
        break;
      case SDLK_v:
        keys[0xF] = 1;
        break;
      }
    } break;

    case SDL_KEYUP: {
      switch (event.key.keysym.sym) {
      case SDLK_x:
        keys[0] = 0;
        break;
      case SDLK_1:
        keys[1] = 0;
        break;
      case SDLK_2:
        keys[2] = 0;
        break;
      case SDLK_3:
        keys[3] = 0;
        break;
      case SDLK_q:
        keys[4] = 0;
        break;
      case SDLK_w:
        keys[5] = 0;
        break;
      case SDLK_e:
        keys[6] = 0;
        break;
      case SDLK_a:
        keys[7] = 0;
        break;
      case SDLK_s:
        keys[8] = 0;
        break;
      case SDLK_d:
        keys[9] = 0;
        break;
      case SDLK_z:
        keys[0xA] = 0;
        break;
      case SDLK_c:
        keys[0xB] = 0;
        break;
      case SDLK_4:
        keys[0xC] = 0;
        break;
      case SDLK_r:
        keys[0xD] = 0;
        break;
      case SDLK_f:
        keys[0xE] = 0;
        break;
      case SDLK_v:
        keys[0xF] = 0;
        break;
      }
    } break;
    }
  }
  return quit;
}
