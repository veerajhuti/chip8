#include <iostream>
#include <string>
#include <fstream>

using namespace std;

#include "Chip8.hpp"

Chip8::Chip8() {
  sdl_window = nullptr;
  pc = 0x200;
  sp = 0;
  I = 0;
  t = "CHIP8";
  w = 1024;
  h = 512;
  f = 0;

  uint8_t chip8_fontset[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xF0, 0x10, 0x10, 0x10, 0xF0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
  };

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

  // load fontset to memory
  for (int i = 0; i < 80; ++i) {
    memory[0x0500 + i] = chip8_fontset[i];
  }

  // set screen to black 
  for (int i = 0; i < 64 * 32; ++i) {
    display[i] = 0x00000000;  // black pixel
  }
  
  // initialize timers
  delay_timer = rand();
  sound_timer = rand();
}

Chip8::~Chip8() {
  if (sdl_window) {
    SDL_DestroyWindow(sdl_window);
  }
  SDL_Quit();
}

void Chip8::initialize() { 
  // resetting
  pc = 0x200;
  I = 0;
  sp = 0;
  
  // separate for loops for these
    // clear display	
    // clear stack
    // clear registers V0-VF
    // clear memory

    for (int i = 0; i < 64 * 32; ++i) {
      display[i] = 0x00000000;
    }
    for (int i = 0; i < 16; ++i) {
      V[i] = 0;
      key[i] = 0;
    }
    for (int i = 0; i < 16; ++i) {
      stack[i] = 0;
    }
}


// bool Chip8::draw_flag() {
//   bool toggled = false;
//   for (int i = 0; i < 64 * 32; ++i) {
//     if (display[i] != 0x00000000) { // if display is not supposed to be black, toggle
//       toggled = true;
//       break;
//     }
//   }
//   return toggled;
// }


void Chip8::load_rom(string filename) {
  initialize(); // reset the system before loading a new ROM

  ifstream file(filename, ios::binary | ios::in | ios::ate);

  if (!file.is_open()) {
    return;
  }

  streamsize size = file.tellg();
  file.seekg(0, ios::beg);
  
  if (size > (4096 - 512)) {
    file.close();
    return;
  }

  char* buffer = new char[size];
  if (!file.read(buffer, size)) {
    delete[] buffer;
    file.close();
    return;
  }

  for (int i = 0; i < size; ++i) {
    memory[0x200 + i] = static_cast<uint8_t>(buffer[i]);
  }

  delete[] buffer;
  file.close();
}
 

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
 
      case 0x0000: { // 0NNN - calls machine code routine 
        switch (opcode) {
          case 0x00E0: { // clears the screen
            for (int i = 0; i < 64 * 32; ++i) {
              draw_flag = true;
            }
            pc += 2;
            break;
          }
          case 0x00EE: { // return from a subroutine
            --sp; // opposite of 0x0000
            pc = stack[sp];
            pc += 2;
            break;
          }
        default:
          // stack[sp] = pc; // we are CALLING the subroutine, not just jumping with no return
          // ++sp; // so, we push pc onto stack so we remember where the main program was
          // pc = opcode & 0x0FFF; // we AND (isolate) the last 12 bits which would be the NNN (destination of subroutine)
          pc += 2;
          break;
        }
      break;
    }
    case 0x1000: { // jump to address NNN
      pc = opcode & 0x0FFF; // we are not returning to the main program, we are just jumping with no return to the new address
      break;
    }
    case 0x2000: { // call subroutine at NNN
      stack[sp] = pc;
      ++sp;
      pc = opcode & 0x0FFF;
      break;
    }
    case 0x3000: { // if VX = NN, skip
      X = (opcode & 0x0F00) >> 8; // mask the second 4 bits, then shift (the bit mask looks like 0x0000111100000000, so we need to shift to the right to get rid of the trailing zeroes)
      NN = opcode & 0x00FF;
      if (V[X] == NN) {
        pc += 4; // jump by 2 to skip
      }
      else {
        pc += 2; // don't skip
      }
      break;
    }
    case 0x4000: { // if VX != NN, skip
      X = (opcode & 0x0F00) >> 8;
      NN = opcode & 0x00FF;
      if (V[X] != NN) {
        pc += 4;
      }
      else {
        pc += 2;
      }
      break;
    }
    case 0x5000: { // if VX == VY, skip
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      if (V[X] == V[Y]) {
        pc += 4;
      }
      else {
        pc += 2;
      }
      break;
    }
    case 0x6000: { // sets VX to NN
      X = (opcode & 0x0F00) >> 8;
      NN = opcode & 0x00FF;
      V[X] = NN;
      pc += 2;
      break;
    }
    case 0x7000: { // adds NN to VX
      X = (opcode & 0x0F00) >> 8;
      NN = opcode & 0x00FF;
      V[X] += NN;
      pc += 2;
      break;
    }
    case 0x8000: {
      switch (opcode & 0x000F) {
        case 0x0000: // sets VX to the value of VY
          X = (opcode & 0x0F00) >> 8;
          Y = (opcode & 0x00F0) >> 4;
          V[X] = V[Y];
          pc += 2;
          break;
        case 0x8001: { // sets VX to VX or VY
          X = (opcode & 0x0F00) >> 8;
          Y = (opcode & 0x00F0) >> 4;
          V[X] |= V[Y];
          pc += 2;
          break;
        }
        case 0x8002: { // sets VX to VX and VY
          X = (opcode & 0x0F00) >> 8;
          Y = (opcode & 0x00F0) >> 4;
          V[X] &= V[Y];
          pc += 2;
          break;
        }
        case 0x8003: { // sets VX to VX xor VY
          X = (opcode & 0x0F00) >> 8;
          Y = (opcode & 0x00F0) >> 4;
          V[X] ^= V[Y];
          pc += 2;
          break;
        }
        case 0x8004: { // adds VY to VX
          X = (opcode & 0x0F00) >> 8;
          Y = (opcode & 0x00F0) >> 4;
          V[X] += V[Y];
          pc += 2;
          break;
        }
        case 0x8005: { // VY is subtracted from VX
          X = (opcode & 0x0F00) >> 8;
          Y = (opcode & 0x00F0) >> 4;
          V[X] -= V[Y];
          pc += 2;
          break;
        }
        case 0x8006: { // shifts VX to right by 1
          X = (opcode & 0x0F00) >> 8;
          V[X] >>= 1;
          pc += 2;
          break;
        }
        case 0x8007: {
          X = (opcode & 0x0F00) >> 8;
          Y = (opcode & 0x00F0) >> 4;
          V[X] = V[Y] - V[X];
          pc += 2;
          break;
        }
        case 0x800E: { // shifts VX to left by 1
          X = (opcode & 0x0F00) >> 8;
          V[X] <<= 1;
          pc += 2;
          break;
        }
      default:
        pc += 2;
        break;
      }
    break;
  }
    case 0x9000: { // if VX != VY, skip (but conditional)
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      if (V[X] != V[Y]) {
        pc += 4;
      }
      else {
        pc += 2;
      }
      break;
    }
    case 0xA000: { // ANNN: sets I to the address NNN
      I = opcode & 0x0FFF;
      pc += 2;
      break;
    }
    case 0xB000: { // BNNN: jumps to the address NNN plus V0
      NNN = opcode & 0x0FFF;
      pc = NNN + V[0];
      break;
    }
    case 0xC000: { // CXNN: sets VX to the result of bitwise and operation on random number (usually between 0 and 255) and NN
      X = (opcode & 0x0F00) >> 8;
      NN = opcode & 0x00FF;
      V[X] = (rand() % 256) & NN;
      pc += 2;
      break;
    }
    case 0xD000: { // DXYN: draws a sprite at coordinate VX, VY with a width of 8 pixels and a height of N pixels
      X = (opcode & 0x0F00) >> 8;
      Y = (opcode & 0x00F0) >> 4;
      N = opcode & 0x000F;
      
      // sprites are 8xN (WxH)
      // we must make sure that the pixel we are drawing isn't already white, because then we would toggle it to just be off, which isn't what the opcode wants

      bool collision = false;
      for (int row = 0; row < N; ++row) { // N cols high
        
        uint8_t sprite_row = memory[I + row]; // get each row in the display from memory starting at address I
       
        for (int col = 0; col < 8; ++col) { // 8 cols wide
          if ((sprite_row & (0x80 >> col)) != 0) { // 0x80 = 10000000. so what we are basically doing is taking the first pixel in the row, and shifting it right through the columns
          
            // until now, we have been working with bytes in memory, but we need the actual coordinates of the pixels on the display screen
            int pixel = (V[X] + col + ((V[Y] + row) * 64)) % (64 * 32); // we scale relative to the screen size and use the modulo operator to make sure we don't fall off the screen, but instead we WRAP around the screen

            if (display[pixel] == 0xFFFFFFFF) { // already toggled
              collision = true;
            }
            display[pixel] ^= 0xFFFFFFFF; // xor/toggle
          }
        }
      }
      // if a pixel is turned off as a result of drawing, the VF register is set
      if (collision) {
        V[0xF] = 1;
      }
      else {
        V[0xF] = 0;
      }

      pc += 2;
      break;
    }
    case 0xE09E: { // skips the next instruction if key stored in VX is pressed
      X = (opcode & 0x0F00) >> 8;
      if (key[V[X]] == 1) {
        pc += 4;
      }
      else {
        pc += 2;
     }
      break;
    }
    case 0xE0A1: { // skips the next instruction if key stored in VX is not pressed
      X = (opcode & 0x0F00) >> 8;
      if (key[V[X]] == 0) {
        pc += 4;
      }
      else {
        pc += 2;
     }
      break;
    }
    case 0xF007: { // VX is the delay timer val
      X = (opcode & 0x0F00) >> 8;
      V[X] = delay_timer;
      pc += 2;
      break;
    }
    case 0xF00A: { // await key press, then store in VX
      X = (opcode & 0x0F00) >> 8;
      bool pressed = false;
      for (int i = 0; i < 16; ++i) {
        if (key[i] != 0) {
          V[X] = i;
          pressed = true;
          break;
        }
      }
      if (!pressed) {
        pc -= 2;
      }
      break;
    }
    case 0xF015: { // set the delay timer to VX
      X = (opcode & 0x0F00) >> 8;
      delay_timer = V[X];
      pc += 2;
      break;
    }
    case 0xF018: { // set the sound timer to VX
      X = (opcode & 0x0F00) >> 8;
      sound_timer = V[X];
      pc += 2;
      break;
    }
    case 0xF01E: { // VF is not affected
      X = (opcode & 0x0F00) >> 8;
      I += V[X];
      pc += 2;
      break;
    }
    case 0xF029: { // sets I to the location of the sprite for the character in VX
      X = (opcode & 0x0F00) >> 8;
      I = 0x050 + (V[X] * 5); // start of memory + location address * 5 because each sprite is 5 bytes
      pc += 2;
      break;
    }
    case 0xF033: { // stores the binary-coded decimal representation of VX
      X = (opcode & 0x0F00) >> 8;
      uint8_t value = V[X]; // get the value stored in V[X]

      // extract BCD digits
      memory[I] = value / 100;      // hundreds place (I)
      memory[I + 1] = (value / 10) % 10; // tens place (I+1)
      memory[I + 2] = value % 10;   // ones place (I+2)

      pc += 2;
      break;
    }
    case 0xF055: { // stores from V0 to VX (including VX) in memory, starting from address I
      X = (opcode & 0x0F00) >> 8;
      for (int i = 0; i <= X; ++i) {
        memory[I + i] = V[i]; // we start reading from I
      }
      pc += 2;
      break;
    }
    case 0xF065: { // fills from V0 to VX (including VX) with values from memory, starting at address I
      X = (opcode & 0x0F00) >> 8;
      for (int i = 0; i <= X; ++i) {
        V[i] = memory[I + i];
      }
      pc += 2;
      break;
    }
    default: {
      break;
    }
  }
}