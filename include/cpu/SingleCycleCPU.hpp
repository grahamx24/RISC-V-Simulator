#include "cpu/CPU.hpp"


class SingleCycleCPU : public CPU {
    private:
        Memory instr_mem;
    public:
        SingleCycleCPU();
        void add_instruction(const uint32_t instruction, const uint32_t pc) override;
};