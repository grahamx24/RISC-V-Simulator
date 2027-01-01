#include "cpu/Registers.hpp"
#include "cpu/Memory.hpp"

class CPU {
    protected:
        Memory memory;
        Registers registers;
    public:
        CPU();
        virtual void add_instruction(const uint32_t instruction, const uint32_t pc) = 0;
        virtual ~CPU() = default;
};