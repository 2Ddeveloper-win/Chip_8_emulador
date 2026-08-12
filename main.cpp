#include <chrono>
#include <iostream>
#include "chip8.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " <scale> <delay> <ROM>\n";
        return 1;
    }

    int VideoScale = std::stoi(argv[1]);
    int cycleDelay = std::stoi(argv[2]);
    char const* romFilename = argv[3];

    Platform platform("CHIP-8D emulator", 64 * VideoScale, 32 * VideoScale, 64, 32);

    chip8 Chip8;
    Chip8.LoadROM(romFilename);
    int videoPitch = sizeof(Chip8.pantalla[0]) * 64;

    auto lastCycleTime = std::chrono::high_resolution_clock::now();
    auto lastTimerTime = std::chrono::high_resolution_clock::now(); // Reloj independiente para 60Hz
    bool quit = false;

    while (!quit) {
        quit = platform.ProcessInput(Chip8.teclas);

        auto CurrentTime = std::chrono::high_resolution_clock::now();

        // 1. Manejo del ciclo del CPU (según cycleDelay)
        float dtCycle = std::chrono::duration<float, std::chrono::milliseconds::period>(CurrentTime - lastCycleTime).count();
        if (dtCycle >= cycleDelay) {
            lastCycleTime = CurrentTime;
            Chip8.cycle();
            platform.Update(Chip8.pantalla, videoPitch);
        }

        // 2. Manejo de Timers a 60 Hz (aprox 16.67 ms)
        float dtTimer = std::chrono::duration<float, std::chrono::milliseconds::period>(CurrentTime - lastTimerTime).count();
        if (dtTimer >= 16.67f) {
            lastTimerTime = CurrentTime;
            Chip8.UpTimer(); // Decrementa delaytimer y soundTimer
        }
    }

    return 0;
}