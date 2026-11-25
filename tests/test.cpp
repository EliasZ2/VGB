#include <gtest/gtest.h>
#include "../CPU/CPU.h"

TEST(opcodes, ld_r_n){
    CPU cpu{};
    cpu.registers.reg_pc = 0x0100;
    cpu.memory.cartridge[0x0100] = 0x0E;
    cpu.memory.cartridge[0x0101] = 0x42;
    cpu.readOpcode();
    EXPECT_EQ(cpu.registers.reg_c, 0x42);
}

TEST(opcodes, ld_rr_nn){
    CPU cpu{};

    for(uint8_t i = 0x01; i <= 0x31; i += 0x10){
        cpu.registers.reg_pc = 0x0100;
        uint8_t index = (i >> 4) & 0x03;
        cpu.memory.cartridge[0x0100] = i;

        cpu.memory.cartridge[0x0101] = 0x16;
        cpu.memory.cartridge[0x0102] = 0x42;

        cpu.readOpcode();

        if(index == 3){
            EXPECT_EQ(cpu.registers.reg_sp, 0x4216);
        } else {
            uint8_t high = *cpu.registers.regMap8b[index * 2];
            uint8_t low = *cpu.registers.regMap8b[index * 2 + 1];

            EXPECT_EQ((high << 8) | low, 0x4216);
        }

        EXPECT_EQ(cpu.registers.reg_pc, 0x0103);
    }
}