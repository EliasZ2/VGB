#include <iostream>
#include "CPU/CPU.h"
#include "CPU/Display.h"

using namespace std;
using namespace Definitions;

void load_test_background(MemMap& memory)
{
    // 1. Configure LCD registers

    // LCDC (FF40)
    // Bit 7: LCD enabled
    // Bit 6: Window tile map at 9C00
    // Bit 5: Window disabled
    // Bit 4: Unsigned tile data at 8000
    // Bit 3: Background tile map at 9800
    // Bit 2: 8x8 sprites
    // Bit 1: Sprites disabled
    // Bit 0: Background enabled
    memory.writeByte(0xFF40, 0x91);

    // BGP (FF47): Map color indices to grayscale shades
    memory.writeByte(0xFF47, 0xE4);

    // Scroll registers
    memory.writeByte(0xFF42, 0x00); // SCY
    memory.writeByte(0xFF43, 0x00); // SCX

    // Window registers
    memory.writeByte(0xFF4A, 0x00); // WY
    memory.writeByte(0xFF4B, 0x00); // WX

    // 2. Create four tiles

    uint8_t tiles[4][16];

    for (int row = 0; row < 8; row++)
    {
        // Color index 0
        tiles[0][row * 2]     = 0x00;
        tiles[0][row * 2 + 1] = 0x00;

        // Color index 1
        tiles[1][row * 2]     = 0xFF;
        tiles[1][row * 2 + 1] = 0x00;

        // Color index 2
        tiles[2][row * 2]     = 0x00;
        tiles[2][row * 2 + 1] = 0xFF;

        // Color index 3
        tiles[3][row * 2]     = 0xFF;
        tiles[3][row * 2 + 1] = 0xFF;
    }

    // Copy tiles into VRAM
    for (int tile = 0; tile < 4; tile++)
    {
        for (int i = 0; i < 16; i++)
        {
            memory.writeByte(
                0x8000 + tile * 16 + i,
                tiles[tile][i]
            );
        }
    }

    // 3. Populate background tile map

    for (int y = 0; y < 32; y++)
    {
        for (int x = 0; x < 32; x++)
        {
            uint8_t tile_number = (x + y) % 4;

            memory.writeByte(
                0x9800 + y * 32 + x,
                tile_number
            );
        }
    }
}

int main() {
    // reset everything
    // run boot rom 
    // read first instruction
    CPU cpu{};
    // read value
    cpu.registers.reg_pc = 0x0100;
    cpu.memory.cartridge[0x0100] = 0x0E;
    cpu.memory.cartridge[0x0101] = 0x42;
    cpu.readOpcode();

    load_test_background(cpu.memory);

    start();

    while (update())
    {
        cpu.ppu.tick();
    }

    shutdown();

    return 0;
}