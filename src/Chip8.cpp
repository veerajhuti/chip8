#include <iostream>
#include <string>
#include <fstream>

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


void Chip8::load_rom(string filename) {

	fstream file(filename, std::ios::binary | std::ios::ate);
  
  // file.open(filename);

  // if (file.fail()) {
  //   return;
  // }

	if (file.is_open()) {
		streampos size = file.tellg();
		char* buffer = new char[size]; // hold the open file

		file.seekg(0, std::ios::beg);
		file.read(buffer, size); // start to read file in the buffer from the beginning
		file.close();

		for (long i = 0; i < size; ++i) {
			memory[0x200 + i] = buffer[i];
		}
		delete[] buffer;
	}
}
  // file.close();
//   return 0;
// }

void Chip8::emulate_cycle() {
  // opcode is 2B = 16b
  // address can only hold 1B so we OR
  // remember that CHIP-8 IS NOT RISC-V
  // instructions look like
    // opcode | other components
  // NOT LIKE
    // imm | funct7/3 | rs1/2 | rd | opcode
  // the opcodes are actually 0x0, 0x1, 0x2... then the other 3 digits are the rest of the instructions

  opcode = memory[pc] << 8 | memory[pc + 1];

    switch (opcode & 0xF000) {    
   
    // https://en.wikipedia.org/wiki/CHIP-8#Opcode_table
 
    case 0x0000: // 0NNN - calls machine code routine 
      stack[sp] = pc; // we are CALLING the subroutine, not just jumping with no return
      ++sp; // so, we push pc onto stack so we remember where the main program was
      pc = opcode & 0x0FFF; // we AND (isolate) the last 12 bits which would be the NNN (destination of subroutine)
      break;
    case 0x00E0: // clears the screen
      // display_clear()
      pc += 2;
      break;
    case 0x00EE: // return from a subroutine
      --sp; // opposite of 0x0000
      pc = stack[sp];
      break;
    case 0x1000: // jump to address NNN
      pc = opcode & 0x0FFF; // we are not returning to the main program, we are just jumping with no return to the new address
      break;
    case 0x2000: // call subroutine at NNN
      stack[sp] = pc;
      ++sp;
      pc = opcode & 0x0FFF;
      break;
    case 0x3000: // if VX = NN, skip
      X = (opcode & 0x0F00) >> 8; // mask the second 4 bits, then shift (the bit mask looks like 0x0000111100000000, so we need to shift to the right to get rid of the trailing zeroes)
      NN = opcode & 0x00FF;
      if (V[X] == NN) {
        pc += 4; // jump by 2 to skip
      }
      else {
        pc += 2; // don't skip
      }
      break;
    case 0x4000: // if VX != NN, skip
      X = (opcode & 0x0F00) >> 8;
      NN = opcode & 0x00FF;
      if (V[X] != NN) {
        pc += 4;
      }
      else {
        pc += 2;
      }
      break;
    case 0x5000: // if VX == VY, skip
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      if (V[X] == V[Y]) {
        pc += 4;
      }
      else {
        pc += 2;
      }
      break;
    case 0x6000: // sets VX to NN
      X = (opcode & 0x0F00) >> 8;
      NN = opcode & 0x00FF;
      V[X] = NN;
      pc += 2;
      break;
    case 0x7000: // adds NN to VX
      X = (opcode & 0x0F00) >> 8;
      NN = opcode & 0x00FF;
      V[X] += NN;
      pc += 2;
      break;
    case 0x8000: // sets VX to the value of VY
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      V[X] = V[Y];
      pc += 2;
      break;
    case 0x8001: // sets VX to VX or VY
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      V[X] |= V[Y];
      pc += 2;
      break;
    case 0x8002: // sets VX to VX and VY
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      V[X] &= V[Y];
      pc += 2;
      break;
    case 0x8003: // sets VX to VX xor VY
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      V[X] ^= V[Y];
      pc += 2;
      break;
    case 0x8004: // adds VY to VX
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      V[X] += V[Y];
      pc += 2;
      break;
    case 0x8005: // VY is subtracted from VX
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      V[X] -= V[Y];
      pc += 2;
      break;
    case 0x8006: // shifts VX to right by 1
      X = (opcode & 0x0F00) >> 8;
      V[X] >>= 1;
      pc += 2;
      break;
    case 0x8007:
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      V[X] = V[Y] - V[X];
      pc += 2;
      break;
    case 0x800E: // shifts VX to left by 1
      X = (opcode & 0x0F00) >> 8;
      V[X] <<= 1;
      pc += 2;
      break;
    case 0x9000: // if VX != VY, skip (but conditional)
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      if (V[X] != V[Y]) {
        pc += 4;
      }
      else {
        pc += 2;
      }
      break;
    case 0xA000: // ANNN: sets I to the address NNN
      I = opcode & 0x0FFF;
      pc += 2;
      break;
    case 0xB000: // BNNN: jumps to the address NNN plus V0
      NNN = opcode & 0x0FFF;
      pc = NNN + V[0];
      break;
    case 0xC000: // CXNN: sets VX to the result of bitwise and operation on random number (usually between 0 and 255) and NN
      X = (opcode & 0x0F00) >> 8;  
      NN = opcode & 0x00FF;
      V[X] = (rand() % 256) & NN;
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
      X = (opcode & 0x0F00) >> 8;
      // if (key() != V[X])
      pc += 2;
      break;
    case 0xF007: // VX is the delay timer val
      // V[X] = get_delay();
      pc += 2;
      break;
    case 0xF00A: // await key press, then store in VX
      // V[X] = get_key();
      pc += 2;
      break;
    case 0xF015: // set the delay timer to VX
      X = (opcode & 0x0F00) >> 8;
      delay_timer = V[X];
      pc += 2;
      break;
    case 0xF018: // set the sound timer to VX
      X = (opcode & 0x0F00) >> 8;
      sound_timer = V[X];
      pc += 2;
      break;
    case 0xF01E: // VF is not affected
      X = (opcode & 0x0F00) >> 8;
      I += V[X];
      pc += 2;
      break;
    case 0xF029: // sets I to the location of the sprite for the character in VX
      X = (opcode & 0x0F00) >> 8;
      // I = sprite_addr[V[X]]
      pc += 2;
      break;
    case 0xF033: // stores the binary-coded decimal representation of VX
      X = (opcode & 0x0F00) >> 8;
      // set_BCD(V[X])*(I+0) = BCD(3);*(I+1) = BCD(2); *(I+2) = BCD(1);
      pc += 2;
      break;
    case 0xF055: // stores from V0 to VX (including VX) in memory, starting from address I
      X = (opcode & 0x0F00) >> 8;
      // reg_dump(V[X], &I)	
      pc += 2;
      break;
    case 0xF065: // fills from V0 to VX (including VX) with values from memory, starting at address I
      X = (opcode & 0x0F00) >> 8;
      // reg_load(V[X], &I)	
      pc += 2;
      break;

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
