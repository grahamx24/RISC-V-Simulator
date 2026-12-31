#include <iostream>
#include <stdint.h>
#include <vector>
#include <iostream>


class Memory {
    private:
        std::vector<uint8_t> memory;
    public:
        explicit Memory(size_t size);
        uint8_t read_byte(uint32_t address);
        uint16_t read_half(uint32_t address);
        uint32_t read_word(uint32_t address);
        void write_byte(uint32_t address, uint8_t value);
        void write_half(uint32_t address, uint16_t value);
        void write_word(uint32_t address, uint32_t value);
};