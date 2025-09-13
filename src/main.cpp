#include <iostream>
#include <SDL2/SDL.h>
#include "Chip8.hpp"

using namespace std;

int main() {

  Chip8 chip8;

  // setting up SDL

  if (SDL_Init(SDL_INIT_EVERYTHING) > 0) {
    return EXIT_FAILURE;
  }
  
  SDL_Window* window = SDL_CreateWindow("CHIP-8", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1024, 512, 0);
  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, 64, 32);


  // initialize the chip8 instance and load the ROM here
  chip8.initialize();
  chip8.load_rom("games/pong.ch8");


  // setting up actual game window

  bool window_open = true;
  int last_time = SDL_GetTicks();

  while (window_open) {
    SDL_Event event;
    while(SDL_PollEvent(&event) != 0) {
      if (event.type == SDL_QUIT) {
        window_open = false;
      }
    // key mapping
      else if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
        uint8_t key_state = (event.type == SDL_KEYDOWN) ? 1 : 0;
          switch (event.key.keysym.sym) {
            case SDLK_1: chip8.key[0x1] = key_state; break;
            case SDLK_2: chip8.key[0x2] = key_state; break;
            case SDLK_3: chip8.key[0x3] = key_state; break;
            case SDLK_4: chip8.key[0xC] = key_state; break;
            case SDLK_q: chip8.key[0x4] = key_state; break;
            case SDLK_w: chip8.key[0x5] = key_state; break;
            case SDLK_e: chip8.key[0x6] = key_state; break;
            case SDLK_r: chip8.key[0xD] = key_state; break;
            case SDLK_a: chip8.key[0x7] = key_state; break;
            case SDLK_s: chip8.key[0x8] = key_state; break;
            case SDLK_d: chip8.key[0x9] = key_state; break;
            case SDLK_f: chip8.key[0xE] = key_state; break;
            case SDLK_z: chip8.key[0xA] = key_state; break;
            case SDLK_x: chip8.key[0x0] = key_state; break;
            case SDLK_c: chip8.key[0xB] = key_state; break;
            case SDLK_v: chip8.key[0xF] = key_state; break;
          }
      }
    }
      int current_time = SDL_GetTicks();
      int diff = current_time - last_time;

      if (diff > 1000 / 60) { // 60Hz display
        for (int i = 0; i < 8; i++) { // 8*60=480Hz
          chip8.emulate_cycle();
        }
        if (chip8.delay_timer > 0)
          chip8.delay_timer--;
        if (chip8.sound_timer > 0) {
          chip8.sound_timer--; // edit
        }
        last_time = current_time;
      }

    // drawing the actual textures
    if (chip8.draw_flag) {
      // convert the CHIP-8 display into RGBA format for SDL texture rendering
      int pixels[64 * 32];
      for (int i = 0; i < 64 * 32; ++i) {
          pixels[i] = (chip8.display[i] == 1) ? 0xFFFFFFFF : 0x00000000;
      }
      SDL_RenderClear(renderer);
      SDL_UpdateTexture(texture, nullptr, chip8.display, 64 * sizeof(uint32_t));
      SDL_RenderCopy(renderer, texture, nullptr, nullptr);
      SDL_RenderPresent(renderer);
    }
    SDL_Delay(16);
  }

  SDL_DestroyWindow(window);
  SDL_Quit();

  return EXIT_SUCCESS;
}