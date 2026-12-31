#include "include/cpu/Registers.hpp"


uint32_t Registers::read_reg(uint8_t reg) {
    if (reg > 31 || reg < 0) {
        std::cout << "Invalid Register Access\n";
        exit(1);
    }

    if (reg == 0) {
        return 0;
    }
    return registers[reg];
}

void Registers::write_reg(uint8_t reg, uint32_t value) {
    if (reg > 31 || reg < 0) {
        std::cout << "Invalid Register Access\n";
        exit(1);
    }

    if (reg == 0) {
        // x0 must always remain 0
        return;
    }

    registers[reg] = value;
}