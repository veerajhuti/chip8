#include <iostream>
#include <SDL2/SDL.h>
#include "Window.hpp"

using namespace std;

int main() {
  if (SDL_Init(SDL_INIT_EVERYTHING) > 0) {
    cout << "SDL_Init failed with error: " << SDL_GetError() << endl;
    return EXIT_FAILURE;
  }

  string greetings = "Hello SDL2";
  cout << greetings << endl;
  
  // Window window = SDL_CreateWindow("CHIP8", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1024, 512, 0);

  SDL_Quit();

  return EXIT_SUCCESS;
}