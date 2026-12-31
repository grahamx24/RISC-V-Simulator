#include <array>
#include <stdint.h>
#include <iostream>


class Registers {
    private:
        std::array<int32_t, 32> registers = {};
    public:
        uint32_t read_reg(uint8_t reg);
        void write_reg(uint8_t reg, int32_t value);
};