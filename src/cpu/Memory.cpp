#include "include/cpu/Memory.hpp"


explicit Memory::Memory(size_t size) : memory(size, 0) {}

uint8_t Memory::read_byte(uint32_t address) {
    if (address >= memory.size() || address < 0) {
        std::cout << "Invalid Memory Access\n";
        exit(1);
    }
    //byte addressable system
    return memory[address];
}

uint16_t Memory::read_half(uint32_t address) {
    if (address + 1 >= memory.size() || address < 0) {
        std::cout << "Invalid Memory Access\n";
        exit(1);
    }

    uint16_t mem_value = memory[address + 1];
    mem_value <<= 8;
    mem_value |= memory[address];

    return mem_value;
}

uint32_t Memory::read_word(uint32_t address) {
    if (address + 3 >= memory.size() || address < 0) {
        std::cout << "Invalid Memory Access\n";
        exit(1);
    }

    uint32_t mem_value = memory[address + 3];
    mem_value <<= 8;
    mem_value |= memory[address + 2];
    mem_value <<= 8;
    mem_value |= memory[address + 1];
    mem_value <<= 8;
    mem_value |= memory[address];

    return mem_value;
}

void Memory::write_byte(uint32_t address, uint8_t value) {
    if (address >= memory.size() || address < 0) {
        std::cout << "Invalid Memory Access\n";
        exit(1);
    }
    memory[address] = value;
}

void Memory::write_half(uint32_t address, uint16_t value) {
    if (address + 1 >= memory.size() || address < 0) {
        std::cout << "Invalid Memory Access\n";
        exit(1);
    }

    memory[address] = value;
    value >>= 8 ;
    memory[address + 1] = value;
}

void Memory::write_word(uint32_t address, uint32_t value) {
    if (address + 3 >= memory.size() || address < 0 ) {
        std::cout << "Invalid Memory Access\n";
        exit(1);
    }
    
    memory[address] = value;
    value >>= 8;
    memory[address + 1] = value;
    value >>= 8;
    memory[address + 2] = value;
    value >>= 8;
    memory[address + 3] = value;
}