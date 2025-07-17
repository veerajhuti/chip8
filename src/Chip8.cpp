#include <iostream>
#include <string>

using namespace std;

#include "Chip8.hpp"

Chip8::Chip8() {

  sdl_window = nullptr;

  t = "CHIP8";
  w = 1024;
  h = 512;
  f = 0;

  // initialize registers (V0-VF)
  for (int i = 0; i < 16; ++i) {
    V[i] = 0;
  }

  // initialize memory
  for (int i = 0; i < 4096; ++i) {
    memory[i] = 0;
  }

  // initialize stack
  for (int i = 0; i < 16; ++i) {
    stack[i] = 0;
  }

  // initialize timers
  delay_timer = 0;
  sound_timer = 0;
  
  // initialize fontset
  for (int i = 0; i < 80; ++i) {
    memory[i] = chip8_fontset[i];
  }
}

Chip8::~Chip8() {
  if (sdl_window) {
    SDL_DestroyWindow(sdl_window);
  }
  SDL_Quit();
}

void Chip8::initialize() {
 // can make fixed size ints?
 // resetting

  // separate for loops for these
    // clear display	
    // clear stack
    // clear registers V0-VF
    // clear memory

  // load fontset
  for (int i = 0; i < 80; ++i)
    memory[i] = chip8_fontset[i];		

  delay_timer = 0; // should be global vars?
  sound_timer = 0;
  
}


void Chip8::load_rom() {

  // memory starts at 0x200

  // for (int i = 0; i < bufferSize; ++i)
  //   memory[i + 512] = buffer[i];
}

void Chip8::emulate_cycle() {
  // opcode is 2B = 16b
  // address can only hold 1B so we OR

  opcode = memory[pc] << 8 | memory[pc + 1];

    switch (opcode & 0xF000) {    
   
    // https://en.wikipedia.org/wiki/CHIP-8#Opcode_table
 
    case 0x0000: // 0NNN - calls machine code routine 
      //
      pc += 2;
    break;
    case 0x00E0: // clears the screen
      // display_clear()
      pc += 2;
    break;
    case 0x00EE: // return from a subroutine
      pc += 2;
      return;
    break;
    case 0x1000: // jump to address NNN
      // goto NNN
      pc += 2;
    break;
    case 0x2000: // call subroutine at NNN
      //
      pc += 2;
    break;
    case 0x3000: // if VX = NN, skip
      // V[X] = NN ? :
      // next instruction is usually jump
      pc += 2;
    break;
    case 0x4000: // if VX != NN, skip
      // V[X] != NN ? :
      // next instruction is usually jump
      pc += 2;
    break;
    case 0x5000: // if VX == VY, skip
      // V[X] == NN ? :
      // next instruction is usually jump
      pc += 2;
    break;
    case 0x6000: // sets VX to NN
      V[X] = NN;
      pc += 2;
    break;
    case 0x7000: // adds NN to VX
      V[X] += NN;
      pc += 2;
    break;
    case 0x8000: // sets VX to the value of VY
      V[X] = V[Y];
      pc += 2;
    break;
    case 0x8001: // sets VX to VX or VY
      V[X] |= V[Y];
      pc += 2;
    break;
    case 0x8002: // sets VX to VX and VY
      V[X] &= V[Y];
      pc += 2;
    break;
    case 0x8003: // sets VX to VX xor VY
      V[X] ^= V[Y];
      pc += 2;
    break;
    case 0x8004: // adds VY to VX
      V[X] += V[Y];
      pc += 2;
    break;
    case 0x8005: // VY is subtracted from VX
      V[X] -= V[Y];
      pc += 2;
    break;
    case 0x8006: // shifts VX to right by 1
      V[X] >>= 1;
      pc += 2;
    break;
    case 0x8007: //
      V[X] = V[Y] - V[X];
      pc += 2;
    break;
    case 0x800E: // shifts VX to left by 1
      V[X] <<= 1;
      pc += 2;
    break;
    case 0x9000: // if VX != VY, skip (but conditional)
      // if (V[X] != V[Y])
      pc += 2;
    break;
    case 0xA000: // ANNN: sets I to the address NNN
      I = opcode & 0x0FFF;
      pc += 2;
    break;
    case 0xB000: // BNNN: jumps to the address NNN plus V0
      //
      pc += 2;
    break;
    case 0xC000: // CXNN: sets VX to the result of bitwise and operation on random number (usually between 0 and 255) and NN
      V[X] = rand() & NN;
      pc += 2;
    break;
    case 0xD000: // DXYN: draws a sprite at coordinate VX, VY with a width of 8 pixels and a height of N pixels
      // draw(V[X], V[Y], N);
      pc += 2;
    break;
    case 0xE09E: // skips the next instruction if key stored in VX is pressed
      // if (key() == V[X])
      pc += 2;
    break;
    case 0xE0A1: // skips the next instruction if key stored in VX is not pressed
      // if (key() != V[X])
      pc += 2;
    break;
    case 0xF007: // VX is the delay timer val
      // V[X] = get_delay();
      pc += 2;
    break;
    case 0xF00A: // await key press, then sotre in VX
      // V[X] = get_key();
      pc += 2;
    break;
    case 0xF015: // set the delay timer to VX
      delay_timer = V[X];
      pc += 2;
    break;
    case 0xF018: // set the sound timer to VX
      sound_timer = V[X];
      pc += 2;
    break;
    case 0xF01E: // VF is not affected
      I += V[X];
      pc += 2;
    break;
    case 0xF029: // sets I to the location of the sprite for the character in VX
      // I = sprite_addr[V[X]]
      pc += 2;
    break;
    case 0xF033: // stores the binary-coded decimal representation of VX
      // set_BCD(V[X])*(I+0) = BCD(3);*(I+1) = BCD(2); *(I+2) = BCD(1);
      pc += 2;
    break;
    case 0xF055: // stores from V0 to VX (including VX) in memory, starting from address I
    // reg_dump(V[X], &I)	
    pc += 2;
    break;
    case 0xF065: // fills from V0 to VX (including VX) with values from memory, starting at address I
    // reg_load(V[X], &I)	
    pc += 2;
    break;
 
    // rest of the opcodes from wiki 

    default:
      printf ("Unknown opcode: 0x%X\n", opcode);
  }  
 
  if (delay_timer > 0)
    --delay_timer;
 
  if (sound_timer > 0) {
    if(sound_timer == 1)
      printf("BEEP!\n");
    --sound_timer;
  }  
}
