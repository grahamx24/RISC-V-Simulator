#include "isa/Assembler.hpp"

bool is_num(std::string s) {
    if (s.empty()) return false;

    size_t i = 0;
    if (s[0] == 's' && s.size() > 1) {i++;}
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

void Assembler::first_pass() {
    size_t pc = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = get_tokens(line);

        // found a defined label
        if (tokens.size() == 1) {
            labels[tokens[0]] = pc;
        }
        else {
            //remove commas after field0 and field1
            tokens[1] = tokens[1].substr(0, tokens[1].size() - 1);
            tokens[2] = tokens[2].substr(0, tokens[2].size() - 1);
            instr_lines.emplace_back(tokens[0], tokens[1], tokens[2], tokens[3]);
            pc += 4;
        }
    }
}

uint32_t Assembler::encode_R_type(const Instruction &instr) {
    try {
        uint32_t rd = std::stoi(instr.field0);
        uint32_t r1 = std::stoi(instr.field1);
        uint32_t r2 = std::stoi(instr.field2);
        uint32_t opcode = 0b0110011;
        
        uint32_t funct7 = 0;
        if (instr.name == "sub" || instr.name == "sra") {
            funct7 = 0b0100000;
        }

        uint32_t funct3 = 0;
        if (instr.name == "and") {
            funct3 = 0b111;
        }
        else if (instr.name == "or") {
            funct3 = 0b110;
        }
        else if (instr.name == "xor") {
            funct3 = 0b100;
        }
        else if (instr.name == "sll") {
            funct3 = 0b001;
        }
        else if (instr.name == "srl" || instr.name == "sra") {
            funct3 = 0b101;
        }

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
        uint32_t immediate = is_num(instr.field2) ? std::stoi(instr.field2) : labels[instr.field2];
        uint32_t opcode = 0b0010011;

        uint32_t funct3 = 0;
        if (instr.name == "andi") {
            funct3 = 0b111;
        }
        else if (instr.name == "ori") {
            funct3 = 0b110;
        }
        else if (instr.name == "xori") {
            funct3 = 0b100;
        }
        else if (instr.name == "slli") {
            funct3 = 0b001;
        }
        else if (instr.name == "srli" || instr.name == "srai") {
            funct3 = 0b101;
        }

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
        std::cout << "Urecognized register\n";
        exit(1);
    }
}

uint32_t Assembler::encode_instr(const Instruction &instr) {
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
        default:
            std::cout << "Unrecognized instruction\n";
            exit(1);
    }
}

void Assembler::second_pass() {
    size_t pc = 0;
    for (int i = 0; i < instr_lines.size(); i++) {
        std::cout << std::hex << encode_instr(instr_lines[pc / 4]) << std::endl;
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