#include <cstdint>
#include "Definitions.h"
#include "Memory.h"
#include "PPU.h"

class CPU {
    public:
        // Pointer of functions responsible for decoding
        typedef void(CPU::*ptof)();
        ptof opcodes[0x0100];
        // Registers
        Definitions::Registers registers;
        // Memory Map
        MemMap memory;
        //PPU
        PPU ppu;
        // Read Opcode
        void readOpcode();
        // Instruction handlers
        void LDrn8b();
        void LDrrnn();

        CPU();

};