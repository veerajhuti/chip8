#include <iostream>
#include <SDL2/SDL.h>
#include "Chip8.hpp"

using namespace std;

int main() {

  Chip8 chip8;

  // setting up SDL

  if (SDL_Init(SDL_INIT_EVERYTHING) > 0) {
    cout << "SDL_Init failed with error: " << SDL_GetError() << endl;
    return EXIT_FAILURE;
  }
  
  SDL_Window* window = SDL_CreateWindow("CHIP-8", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1024, 512, 0);
  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
  SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, 64, 32);

  // this is where I would initialize my instance of the chip8 class
  // this is where I would load the game

  bool window_open = true;
  
  while (window_open) {
    SDL_Event event;
    while(SDL_PollEvent(&event) != 0) {
      if (event.type == SDL_QUIT)
        window_open = false;
      }
      SDL_UpdateWindowSurface(window);

    // emulator cycle here
    //

    // drawing the actual textures
    // if (chip8.draw_flag()) {
      SDL_RenderClear(renderer);
      SDL_RenderCopy(renderer, texture, nullptr, nullptr);
      SDL_RenderPresent(renderer);
      // !chip8.draw_flag(); // reset
    // }
    SDL_Delay(16);
  }

  SDL_DestroyWindow(window);
  SDL_Quit();

  return EXIT_SUCCESS;
}