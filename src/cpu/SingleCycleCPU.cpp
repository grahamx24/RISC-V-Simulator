#include "cpu/SingleCycleCPU.hpp"


const uint32_t MAX_MEM_SIZE = 4294967296;

SingleCycleCPU::SingleCycleCPU() : instr_mem(MAX_MEM_SIZE) {}

void SingleCycleCPU::add_instruction(const uint32_t instruction, const uint32_t pc) {
    instr_mem.write_word(pc, instruction);
}

