#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <cctype>
#include <sstream>
#include <stdint.h>
#include <stdexcept>
#include <fstream>
#include "cpu/CPUFactory.hpp"

struct Instruction {
    std::string name;
    std::string field0;
    std::string field1;
    std::string field2;

    Instruction(std::string name_in, std::string field0, std::string field1, std::string field2) :
                name(name_in), field0(field0), field1(field1), field2(field2) {}
};

enum class Instr_Names {
    ADD,
    SUB,
    AND,
    OR,
    XOR,
    ADDI,
    ANDI,
    ORI,
    XORI,
    SLL,
    SRL,
    SRA,
    SLLI,
    SRLI,
    SRAI,
    LB,
    LH,
    LW,
    LBU,
    LHU,
    SB,
    SH,
    SW,
    BEQ,
    BNE,
    BLT,
    BGE,
    BLTU,
    BGEU,
    NOP
};

class Assembler {
    private:
        std::unordered_map<std::string, Instr_Names> name_map = {
            {"add", Instr_Names::ADD},
            {"and", Instr_Names::AND},
            {"sub", Instr_Names::SUB},
            {"or", Instr_Names::OR},
            {"xor", Instr_Names::XOR},
            {"addi", Instr_Names::ADDI}, 
            {"andi", Instr_Names::ANDI},
            {"ori", Instr_Names::ORI},
            {"xori", Instr_Names::XORI},
            {"sll", Instr_Names::SLL},
            {"srl", Instr_Names::SRL},
            {"sra", Instr_Names::SRA},
            {"slli", Instr_Names::SLLI},
            {"srli", Instr_Names::SRLI},
            {"srai", Instr_Names::SRAI},
            {"lb", Instr_Names::LB},
            {"lh", Instr_Names::LH},
            {"lw", Instr_Names::LW},
            {"lbu", Instr_Names::LBU},
            {"lhu", Instr_Names::LHU},
            {"sb", Instr_Names::SB},
            {"sh", Instr_Names::SH},
            {"sw", Instr_Names::SW},
            {"beq", Instr_Names::BEQ},
            {"bne", Instr_Names::BNE},
            {"blt", Instr_Names::BLT},
            {"bge", Instr_Names::BGE},
            {"bltu", Instr_Names::BLTU},
            {"bgeu", Instr_Names::BGEU},
            {"nop", Instr_Names::NOP}
        };
        // label string -> defined address
        std::unordered_map<std::string, int> labels;
        // store for the second pass
        std::vector<Instruction> instr_lines;
        //helper function, dealing with text input
        std::vector<std::string> get_tokens(std::string input_line);
        uint32_t encode_instr(const Instruction &instr, const uint32_t pc);
        uint32_t encode_R_type(const Instruction &instr);
        uint32_t encode_I_type(const Instruction &instr);
        uint32_t encode_load_type(const Instruction &instr);
        uint32_t encode_S_type(const Instruction &instr);
        uint32_t encode_B_type(const Instruction &instr, const uint32_t pc);
        uint32_t get_funct3(const std::string &instr_name);
        uint32_t get_funct7(const std::string &instr_name);
        void first_pass(std::string file_name);
        void second_pass(CPU* cpu);
    public:
        Assembler();
        void assemble_program(std::string file_name, CPU* cpu);
};
