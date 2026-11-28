#include <cstdint>
#include <iostream>
#include "CPU.h"

CPU::CPU() : ppu(memory){
    for (int i = 0x06; i <= 0x3E; i += 0x08) {
        opcodes[i] = &CPU::LDrn8b;
    }

    for(int i = 0x01; i <= 0x31; i += 0x10){
        opcodes[i] = &CPU::LDrrnn;
    }
}

void CPU::readOpcode(){
    uint8_t opcode = memory.readByte(registers.reg_pc);
    (this->*opcodes[opcode])();
}

// Load 8 bit register with 8 bit val n
void CPU::LDrn8b(){
    uint8_t reg = (memory.readByte(registers.reg_pc)>>3)&(0x07);
    uint8_t val = memory.readByte(++registers.reg_pc);
    if (reg == 0b0110){
        uint16_t hladdr = (registers.reg_h << 8) | registers.reg_l;
        memory.writeByte(hladdr, val);
    } 
    else if (reg == 0b0111) {
        registers.reg_a = val;
    }
    else {
        *registers.regMap8b[reg] = val;
    }
    registers.reg_pc++;
}

// Load 16 bit combined register rr with 16 bit val nn
void CPU::LDrrnn(){
    uint8_t opcode = memory.readByte(registers.reg_pc);

    uint8_t index = (opcode >> 4) & 0x03;

    uint16_t val = memory.readByte(++registers.reg_pc) | (memory.readByte(++registers.reg_pc) << 8);

    if (index <= 2){
        registers.loadRegister_16b(index * 2, index * 2 + 1, val);
    } 
    else if (index == 3){
        registers.reg_sp = val;
    }

    registers.reg_pc++;
}