#include "isa/Assembler.hpp"

bool is_num(std::string s) {
    if (s.empty()) return false;

    size_t i = 0;
    if (s[0] == '-' && s.size() > 1) {i++;}
    while (i < s.size()) {
        if (!std::isdigit(s[i])) {
            return false;
        }
        i++;
    }
    return true;
}


Assembler::Assembler() {
}

uint32_t Assembler::get_funct3(const std::string &instr_name) {
    switch (name_map[instr_name]) {
        case Instr_Names::AND:
            return 0b111;
        case Instr_Names::OR:
            return 0b110;
        case Instr_Names::XOR:
            return 0b100;
        case Instr_Names::SLL:
            return 0b001;
        case Instr_Names::SRL:
            return 0b101;
        case Instr_Names::SRA:
            return 0b101;
        case Instr_Names::ANDI:
            return 0b111;
        case Instr_Names::ORI:
            return 0b110;
        case Instr_Names::XORI:
            return 0b100;
        case Instr_Names::SLLI:
            return 0b001;
        case Instr_Names::SRLI:
            return 0b101;
        case Instr_Names::SRAI:
            return 0b101;
        case Instr_Names::LH:
            return 0b001;
        case Instr_Names::LW:
            return 0b010;
        case Instr_Names::LBU:
            return 0b100;
        case Instr_Names::LHU:
            return 0b101;
        case Instr_Names::SH:
            return 0b001;
        case Instr_Names::SW:
            return 0b010;
        case Instr_Names::BNE:
            return 0b001;
        case Instr_Names::BLT:
            return 0b100;
        case Instr_Names::BGE:
            return 0b101;
        case Instr_Names::BLTU:
            return 0b110;
        case Instr_Names::BGEU:
            return 0b111;
        default:
            return 0;
    }

}

uint32_t Assembler::get_funct7(const std::string &instr_name) {
    switch (name_map[instr_name]) {
        case Instr_Names::SUB:
            return 0b0100000;
        case Instr_Names::SRA:
            return 0b0100000;
        default:
            return 0;
    }
}

void Assembler::first_pass(std::string file_name) {
    size_t pc = 0;
    std::string line;
    std::ifstream file(file_name);
    while (std::getline(file, line)) {
        std::vector<std::string> tokens = get_tokens(line);

        // found a defined label
        if (tokens.size() == 1) {
            if (tokens[0] == "nop") {
                // same function as a NOP instruction
                instr_lines.emplace_back("addi", "0", "0", "0");
            }
            else {
                labels[tokens[0].substr(0, tokens[0].size() - 1)] = pc;
            }
        }
        else if (tokens.size() == 3) { // for load instructions
            //strip comma from field1
            tokens[1] = tokens[1].substr(0, tokens[1].size() - 1);
            std::string offset = "";
            size_t i = 0;
            while (i < tokens[2].size() && tokens[2][i] != '(') {
                offset += tokens[2][i];
                i++;
            }
            i++;
            std::string reg = "";
            while (i < tokens[2].size() && tokens[2][i] != ')') {
                reg += tokens[2][i];
                i++;
            }
            instr_lines.emplace_back(tokens[0], tokens[1], reg, offset);
            pc += 4;
        }
        else {
            //remove commas after field0 and field1
            tokens[1] = tokens[1].substr(0, tokens[1].size() - 1);
            tokens[2] = tokens[2].substr(0, tokens[2].size() - 1);
            instr_lines.emplace_back(tokens[0], tokens[1], tokens[2], tokens[3]);
            pc += 4;
        }
    }
    file.close();
}

uint32_t Assembler::encode_R_type(const Instruction &instr) {
    try {
        uint32_t rd = std::stoi(instr.field0);
        uint32_t r1 = std::stoi(instr.field1);
        uint32_t r2 = std::stoi(instr.field2);
        uint32_t opcode = 0b0110011;
        
        uint32_t funct7 = get_funct7(instr.name);

        uint32_t funct3 = get_funct3(instr.name);

        uint32_t instruction = 0;
        instruction |= opcode;
        instruction |= (rd << 7);
        instruction |= (funct3 << 12);
        instruction |= (r1 << 15);
        instruction |= (r2 << 20);
        instruction |= (funct7 << 25);
        return instruction;
    }
    catch (std::invalid_argument) {
        std::cout << "Unrecognized register\n";
        exit(1);
    }
}

uint32_t Assembler::encode_I_type(const Instruction &instr) {
    try {
        uint32_t rd = std::stoi(instr.field0);
        uint32_t r1 = std::stoi(instr.field1);
        int32_t immediate = is_num(instr.field2) ? std::stoi(instr.field2) : labels[instr.field2];
        uint32_t opcode = 0b0010011;

        uint32_t funct3 = get_funct3(instr.name);

        uint32_t instruction = 0;
        instruction |= opcode;
        instruction |= (rd << 7);
        instruction |= (funct3 << 12);
        instruction |= (r1 << 15);
        if (instr.name == "slli" || instr.name == "srli" || instr.name == "srai") {
            uint32_t shift_type = instr.name == "srai" ? 0b0100000 : 0;
            uint32_t mask = 31;
            immediate &= mask;
            immediate |= (shift_type << 5);
         }
        instruction |= (immediate << 20); //could be an overflow problem
        
        return instruction;
    }
    catch (std::invalid_argument) {
        std::cout << "Unrecognized register\n";
        exit(1);
    }
}

uint32_t Assembler::encode_load_type(const Instruction &instr) {
    try {
        uint32_t rd = std::stoi(instr.field0);
        uint32_t r1 = std::stoi(instr.field1);
        int32_t immediate = is_num(instr.field2) ? std::stoi(instr.field2) : labels[instr.field2];
        uint32_t opcode = 0b0000011;

        uint32_t funct3 = get_funct3(instr.name);
        uint32_t instruction = 0;
        instruction |= opcode;
        instruction |= (rd << 7);
        instruction |= (funct3 << 12);
        instruction |= (r1 << 15);
        instruction |= (immediate << 20);
        return instruction;
    }
    catch (std::invalid_argument) {
        std::cout << "Unrecognized register\n";
        exit(1);
    }
}

uint32_t Assembler::encode_S_type(const Instruction &instr) {
    try {
        uint32_t rd = std::stoi(instr.field0);
        uint32_t r1 = std::stoi(instr.field1);
        int32_t immediate = is_num(instr.field2) ? std::stoi(instr.field2) : labels[instr.field2];
        uint32_t opcode = 0b0100011;
        
        uint32_t mask = 31;
        uint32_t imm_1 = immediate & mask;
        immediate = immediate >> 5;

        uint32_t funct3 = get_funct3(instr.name);

        uint32_t instruction = 0;
        instruction |= opcode;
        instruction |= (imm_1 << 7);
        instruction |= (funct3 << 12);
        instruction |= (r1 << 15);
        instruction |= (rd << 20);
        instruction |= (immediate << 25);

        return instruction;
    }
    catch (std::invalid_argument) {
        std::cout << "Unrecognized register\n";
        exit(1);
    }
}

uint32_t Assembler::encode_B_type(const Instruction &instr, const uint32_t pc) {
    try {
        uint32_t r0 = std::stoi(instr.field0);
        uint32_t r1 = std::stoi(instr.field1);
        int32_t offset = 0;
        if (is_num(instr.field2)) {
            offset = std::stoi(instr.field2);
        }
        else {
            int32_t target = labels[instr.field2];
            offset = target - pc;
        }
        uint32_t opcode = 0b1100011;
        uint32_t funct3 = get_funct3(instr.name);
        
        uint32_t instruction = 0;
        instruction |= opcode;
        instruction |= ((offset >> 11) & 1) << 7;
        instruction |= ((offset >> 1) & 15) << 8;
        instruction |= (funct3 << 12);
        instruction |= (r0 << 15);
        instruction |= (r1 << 20);
        instruction |= ((offset >> 5) & 63) << 25;
        instruction |= ((offset >> 12) & 1) << 31;
        
        return instruction;
    }
    catch (std::invalid_argument) {
        std::cout << "Unrecognized register\n";
        exit(1);
    }
}

uint32_t Assembler::encode_instr(const Instruction &instr, const uint32_t pc) {
    switch (name_map[instr.name]) {
        case Instr_Names::ADD:
            return encode_R_type(instr);
        case Instr_Names::AND:
            return encode_R_type(instr);
        case Instr_Names::SUB:
            return encode_R_type(instr);
        case Instr_Names::OR:
            return encode_R_type(instr);
        case Instr_Names::XOR:
            return encode_R_type(instr);
        case Instr_Names::ADDI:
            return encode_I_type(instr);
        case Instr_Names::ANDI:
            return encode_I_type(instr);
        case Instr_Names::ORI:
            return encode_I_type(instr);
        case Instr_Names::XORI:
            return encode_I_type(instr);
        case Instr_Names::SLL:
            return encode_R_type(instr);
        case Instr_Names::SRL:
            return encode_R_type(instr);
        case Instr_Names::SRA:
            return encode_R_type(instr);
        case Instr_Names::SLLI:
            return encode_I_type(instr);
        case Instr_Names::SRLI:
            return encode_I_type(instr);
        case Instr_Names::SRAI:
            return encode_I_type(instr);
        case Instr_Names::LB:
            return encode_load_type(instr);
        case Instr_Names::LH:
            return encode_load_type(instr);
        case Instr_Names::LW:
            return encode_load_type(instr);
        case Instr_Names::LBU:
            return encode_load_type(instr);
        case Instr_Names::LHU:
            return encode_load_type(instr);
        case Instr_Names::SB:
            return encode_S_type(instr);
        case Instr_Names::SH:
            return encode_S_type(instr);
        case Instr_Names::SW:
            return encode_S_type(instr);
        case Instr_Names::BEQ:
            return encode_B_type(instr, pc);
        case Instr_Names::BNE:
            return encode_B_type(instr, pc);
        case Instr_Names::BLT:
            return encode_B_type(instr, pc);
        case Instr_Names::BGE:
            return encode_B_type(instr, pc);
        case Instr_Names::BLTU:
            return encode_B_type(instr, pc);
        case Instr_Names::BGEU:
            return encode_B_type(instr, pc);
        default:
            std::cout << "Unrecognized instruction\n";
            exit(1);
    }
}

void Assembler::second_pass(CPU* cpu) {
    size_t pc = 0;
    for (int i = 0; i < instr_lines.size(); i++) {
        // std::cout << std::hex << encode_instr(instr_lines[pc / 4], pc) << std::endl;
        cpu->add_instruction(encode_instr(instr_lines[pc / 4], pc), pc);
        pc += 4;
    }
}

std::vector<std::string> Assembler::get_tokens(std::string input_line) {
    std::stringstream ss(input_line);
    std::string token;
    std::vector<std::string> tokens;
    
    while (ss >> token) {
        tokens.push_back(token);
    }

    return tokens;
}

void Assembler::assemble_program(std::string file_name, CPU* cpu) {
    first_pass(file_name);
    second_pass(cpu);
}