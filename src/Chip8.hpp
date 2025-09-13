#ifndef CHIP8_HPP
#define CHIP8_HPP

#include <string>
#include <SDL2/SDL.h>

using namespace std;

class Chip8 {

private:
  SDL_Window* sdl_window = nullptr;

  // window vars
  string t;
  int w;
  int h;
  int f;

public:
  Chip8();
  ~Chip8();

  int delay_timer;
  int sound_timer;
  bool draw_flag;

  int stack[16];
  int memory[4096];

  int sp = 0; // stack pointer
  int pc = 0x200; // program counter always starts from 0x200

  int V[16]; // one of the 16 available registers
  int I  = 0; // 12-bit register for memory address (similar to void pointer)

  unsigned short opcode;
  
  uint8_t key[16];  // holds the state of all the input keys
  uint32_t display[64 * 32];

  // opcode components
  int NNN = 0; // address
  int NN = 0; // 8-bit constant
  int N = 0; // 4-bit constant
  int X = 0; // 4-bit register identifier
  int Y = 0; // 4-bit register identifier

  void initialize();
  void load_rom(string filename);
  void emulate_cycle();
};

#endif