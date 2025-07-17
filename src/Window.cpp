// #include <iostream>

// using namespace std;

// #include "Window.hpp"

// Window::Window() {

//   SDL_Window* sdl_window = nullptr;

//   string t = "CHIP8";
//   int w = 1024;
//   int h = 512;
//   int f = 0;

// }

// Window::~Window() {
//   if (sdl_window) {
//     SDL_DestroyWindow(sdl_window);
//   }
//   SDL_Quit();
// }

// void Window::create_window() {
//   if(SDL_Init(SDL_INIT_VIDEO < 0)) {
//     cout << "SDL_Init failed with error: " << SDL_GetError() << endl;
//     return;
//   }
  
//   sdl_window = SDL_CreateWindow(t.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, f);

//   if (!sdl_window) {
//     cout << "Failed to create window: " << SDL_GetError() << endl;
//   }
// }
