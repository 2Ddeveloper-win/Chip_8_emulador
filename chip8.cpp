#include "chip8.h"
#include <chrono>
#include <cstring>
#include <fstream>

const unsigned int START_ADDRESS = 0x200;
const unsigned int FONTSET_SIZE = 80;
const unsigned int FONTSET_START_ADRRES = 0x50;


uint8_t fontset[FONTSET_SIZE] =
{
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
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

chip8::chip8()
    {
    randGen.seed(std::chrono::system_clock::now().time_since_epoch().count());
    randByte = std::uniform_int_distribution<uint8_t>(0, 255);
    pc = START_ADDRESS;
    for (unsigned int i = 0; i<FONTSET_SIZE; ++i) {
        memory[FONTSET_START_ADRRES + i] = fontset[i];
    }

    tabla[0x0] = &chip8::Tabla0;
    tabla[0x1] = &chip8::OP_1nnn;
    tabla[0x2] = &chip8::OP_2nnn;
    tabla[0x3] = &chip8::OP_3xkk;
    tabla[0x4] = &chip8::OP_4xkk;
    tabla[0x5] = &chip8::OP_5xy0;
    tabla[0x6] = &chip8::OP_6xkk;
    tabla[0x7] = &chip8::OP_7xkk;
    tabla[0x8] = &chip8::Tabla8;
    tabla[0x9] = &chip8::OP_9xy0;
    tabla[0xA] = &chip8::OP_Annn;
    tabla[0xB] = &chip8::OP_Bnnn;
    tabla[0xC] = &chip8::OP_Cxkk;
    tabla[0xD] = &chip8::OP_Dxyn;
    tabla[0xE] = &chip8::TablaE;
    tabla[0xF] = &chip8::TablaF;

    for (size_t i = 0; i <= 0xE; i++)
    {
        tabla0[i] = &chip8::OP_NULL;
        tabla8[i] = &chip8::OP_NULL;
        tablaE[i] = &chip8::OP_NULL;
    }

    tabla0[0x0] = &chip8::OP_00E0;
    tabla0[0xE] = &chip8::OP_00EE;

    tabla8[0x0] = &chip8::OP_8xy0;
    tabla8[0x1] = &chip8::OP_8xy1;
    tabla8[0x2] = &chip8::OP_8xy2;
    tabla8[0x3] = &chip8::OP_8xy3;
    tabla8[0x4] = &chip8::OP_8xy4;
    tabla8[0x5] = &chip8::OP_8xy5;
    tabla8[0x6] = &chip8::OP_8xy6;
    tabla8[0x7] = &chip8::OP_8xy7;
    tabla8[0xE] = &chip8::OP_8xyE;

    tablaE[0x1] = &chip8::OP_ExA1;
    tablaE[0xE] = &chip8::OP_Ex9E;

    for (size_t i = 0; i < 0x65; i++)
    {
        tablaF[i] = &chip8::OP_NULL;
    }

    tablaF[0x07] = &chip8::OP_Fx07;
    tablaF[0x0A] = &chip8::OP_Fx0A;
    tablaF[0x15] = &chip8::OP_Fx15;
    tablaF[0x18] = &chip8::OP_Fx18;
    tablaF[0x1E] = &chip8::OP_Fx1E;
    tablaF[0x29] = &chip8::OP_Fx29;
    tablaF[0x33] = &chip8::OP_Fx33;
    tablaF[0x55] = &chip8::OP_Fx55;
    tablaF[0x65] = &chip8::OP_Fx65;
}

void chip8::Tabla0(){
    ((*this).*(tabla0[opcode & 0x000Fu]))();
}

void chip8::Tabla8(){
    ((*this).*(tabla8[opcode & 0x000Fu]))();
}

void chip8::TablaE(){
    ((*this).*(tablaE[opcode & 0x000Fu]))();
}

void chip8::TablaF(){
    ((*this).*(tablaF[opcode & 0x00FFu]))();
}

void chip8::OP_NULL(){}





void chip8::LoadROM(char const* filename)
{
    // Open the file as a stream of binary and move the file pointer to the end
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if (file.is_open())
    {
        // Get size of file and allocate a buffer to hold the contents
        std::streampos size = file.tellg();
        char* buffer = new char[size];

        // Go back to the beginning of the file and fill the buffer
        file.seekg(0, std::ios::beg);
        file.read(buffer, size);
        file.close();

        // Load the ROM contents into the Chip8's memory, starting at 0x200
        for (long i = 0; i < size; ++i)
        {
            memory[START_ADDRESS + i] = buffer[i];
        }

        // Free the buffer
        delete[] buffer;
    }
}

void chip8::cycle() {
    opcode = (memory[pc] << 8u) | memory[pc+1];

    pc += 2;

    ((*this).*(tabla[(opcode & 0xF000u) >> 12u]))();



}

void chip8::UpTimer() {
    if (delaytimer > 0) {
        --delaytimer;
    }

    if (soundTimer > 0) {
        --soundTimer;
    }
}