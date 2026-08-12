#include <cstdint>
#include <cstring>
#include <SDL2/SDL.h>
#include "chip8.h"



void chip8::OP_00E0() {//limpiar pantal
    memset(pantalla,0,sizeof(pantalla));

}

void chip8::OP_00EE() {//retorna una subrutan(RET)
    --punterp;
    pc = pila[punterp];
}

void chip8::OP_1nnn() {//Jump solo salta a una ubicacion no interactua con la pila
    uint16_t direccion = opcode & 0x0FFFu;

    pc = direccion;
}

void chip8::OP_2nnn() {// el proceso de call
    uint16_t direccion = opcode & 0x0FFFu;
    pila[punterp] = pc;
    ++punterp;
    pc = direccion;
}

void chip8::OP_3xkk() {//omite la siguiente instruccion dada la conddicion
    uint8_t Vx = (opcode & 0x0f00u) >> 8u;
    uint8_t byte = opcode & 0x00FFu;

    if (registros[Vx] == byte) {
        pc +=2;
    }
}

void chip8::OP_4xkk() {//omite la siguiente instruccion si no se comple la condicion
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t byte = opcode & 0x00FFu;

    if (registros[Vx] != byte) {
        pc +=2;
    }
}

void chip8::OP_5xy0() {// omite la siguiente intruccion dada la condicion
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;
    if (registros[Vx] == registros[Vy]) {
        pc += 2;
    }
}

void chip8::OP_6xkk() {// coloca vx = kk;
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t byte = opcode & 0x00FFu;

    registros[Vx] = byte;
}

void chip8::OP_7xkk() {// coloca Vk = Vx+kk
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t byte = opcode & 0x00FFu;

    registros[Vx] +=byte;
}

void chip8::OP_8xy0() {// colocar Vx = Vy
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registros[Vx] = registros[Vy];
}

void chip8::OP_8xy1() {//colocar Vx = Vx or Vy
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registros[Vx] |= registros[Vy];
}

void chip8::OP_8xy2() {//colocar Vx = Vx and Vy
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registros[Vx] &= registros[Vy];
}

void chip8::OP_8xy3() {//colocar Vx = Vx XOR Vy
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registros[Vx] ^= registros[Vy];
}

void chip8::OP_8xy4() {//coloca Vx = Vx + Vy, colaca VF = carry
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    uint16_t suma = registros[Vx] + registros[Vy];
    if (suma > 255u) {
        registros[0xF] = 1;
    }else {
        registros[0xF] = 0;
    }

    registros[Vx] = suma & 0xFFu;

}

void chip8::OP_8xy5() {//colaca Vx = Vx - Vy, coloca Vf = no pedir prestado
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if (registros[Vx] > registros[Vy]) {
        registros[0xF] = 1;
    }else {
        registros[0xF] = 0;
    }

    registros[Vx] -= registros[Vy];
}

void chip8::OP_8xy6() {//colocar Vx = Vx SHR 1
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    registros[0xF] = (registros[Vx] & 0x1u);

    registros[Vx] >>=1;
}

void chip8::OP_8xy7() {//colaca Vx = Vy - Vx, coloca Vf = no pedir prestado
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if (registros[Vy] > registros[Vx]) {
        registros[0xF] = 1;
    }else {
        registros[0xF] = 0;
    }

    registros[Vx] = registros[Vy] - registros[Vx];
}

void chip8::OP_8xyE() {//coloca Vx = Vx SHL 1
    uint8_t Vx = (opcode & 0x0F00) >> 8u;

    registros[0xF] = (registros[Vx] & 0x80u) >> 7u;
    registros[Vx] <<= 1;
}

void chip8::OP_9xy0() {//salta la siguiente intruccion dada la condicion
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if (registros[Vx] != registros[Vy]) {
        pc += 2;
    }

}

void chip8::OP_Annn() {//colocar I = nnn
    uint16_t direcion = opcode & 0x0FFFu;
    indice = direcion;
}

void chip8::OP_Bnnn() {//saltar a la locacion nnn + V0
    uint16_t direcion = opcode & 0x0FFFu;

    pc = registros[0] + direcion;
}

void chip8::OP_Cxkk() {//colocar  Vx = rand byte and kk;
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t byte = opcode & 0x00FFu;

    registros[Vx] = randByte(randGen) & byte;

}

void chip8::OP_Dxyn() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    // CAMBIO: Obtener la altura real leyendo los últimos 4 bits (nibble) del opcode
    uint8_t altura = opcode & 0x000Fu;

    // CAMBIO: Aplicar módulo (%) a las coordenadas iniciales para asegurar que queden dentro de los límites
    uint8_t xPos = registros[Vx] % 64;
    uint8_t yPos = registros[Vy] % 32;

    // Reiniciar la bandera de colisión VF a 0
    registros[0xF] = 0;

    // CAMBIO: Iterar 'row < altura' en lugar del número fijo 32
    for (unsigned int row = 0; row < altura; ++row) {
        // CAMBIO: Salir del bucle vertical si el sprite se dibuja fuera de la parte inferior de la pantalla
        if (yPos + row >= 32) {
            break;
        }

        uint8_t spriteByte = memory[indice + row];

        for (unsigned int col = 0; col < 8; ++col) {
            // CAMBIO: Salir del bucle horizontal si el píxel se dibuja fuera del borde derecho
            if (xPos + col >= 64) {
                break;
            }

            // Comprobar si el bit del sprite en esta posición es 1
            if ((spriteByte & (0x80u >> col)) != 0) {
                // CAMBIO: Calcular el índice exacto en el buffer unidimensional de la pantalla (64 columnas x 32 filas)
                uint32_t* screenPixel = &pantalla[(yPos + row) * 64 + (xPos + col)];

                // CAMBIO: Si el píxel en pantalla ya estaba activo (0xFFFFFFFF), hay colisión
                if (*screenPixel == 0xFFFFFFFF) {
                    registros[0xF] = 1; // Registrar colisión en VF
                }

                // CAMBIO: Aplicar operación XOR para cambiar el estado del píxel (encender u apagar)
                *screenPixel ^= 0xFFFFFFFF;
            }
        }
    }
}

void chip8::OP_Ex9E() {//salta la intruccion segun la condicion(si la telca precionada es igual a la posicion Vx)
    uint8_t Vx = (opcode & 0x0F00) >> 8u;

    uint8_t key = registros[Vx];

    if (teclas[key]) {
        pc+=2;
    }
}

void chip8::OP_ExA1() {//salta la intruccion dada la condicion(si la tecla en la posicion Vx no es precionada)
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    uint8_t key = registros[Vx];

    if (!teclas[key]) {
        pc +=2;
    }
}

void chip8::OP_Fx07() {// colo vx = delaytier
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    registros[Vx] = delaytimer;
}

void chip8::OP_Fx0A() {//espera a que se almacena una tecla y la guarda en Vx
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    if (teclas[0]) {
        registros[Vx] = 0;
    }else if (teclas[1]) {
        registros[Vx] = 1;
    }else if (teclas[2]) {
        registros[Vx] = 2;
    }else if (teclas[3]) {
        registros[Vx] = 3;
    }else if (teclas[4]) {
        registros[Vx] = 4;
    }else if (teclas[5]) {
        registros[Vx] = 5;
    }else if (teclas[6]) {
        registros[Vx] = 6;
    }else if (teclas[7]) {
        registros[Vx] = 7;
    }else  if (teclas[8]){
        registros[Vx] = 8;
    }else if (teclas[9]) {
        registros[Vx] = 9;
    }else if (teclas[10]){
        registros[Vx] = 10;
    }else if (teclas[11]){
        registros[Vx] = 11;
    }else if (teclas[12]){
        registros[Vx] = 12;
    }else if (teclas[13]){
        registros[Vx] = 13;
    }else if (teclas[14]){
        registros[Vx] = 14;
    }else if (teclas[15]){
        registros[Vx] = 15;
    }else {
        pc  -= 2;
    }
}

void chip8::OP_Fx15() {//coloca el delaytimer = Vx
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    delaytimer =  registros[Vx];
}

void chip8::OP_Fx18() { //colca el soundtimer = Vx
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    soundTimer =  registros[Vx];

}

void chip8::OP_Fx1E() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    indice += registros[Vx];
}

void chip8::OP_Fx29() {
    //coloca i = ubicacion del sprite por digito Vx
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t digit = registros[Vx];

    indice = 0x50 + ( 5 * digit);
}

void chip8::OP_Fx33() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t value = registros[Vx];

    memory[indice + 2] = value % 10;
    value /= 10;

    memory[indice + 1 ] = value % 10;
    value /=10;

    memory[indice] = value % 10;
}


void chip8::OP_Fx55() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    for (uint8_t i = 0; i<= Vx; ++i) {
        memory[indice+i] = registros[i];
    }
}

void chip8::OP_Fx65() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    for (uint8_t i = 0; i<= Vx; ++i) {
        registros[i] = memory[indice+i];
    }
}







