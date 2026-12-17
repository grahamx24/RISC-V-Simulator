#include "isa/Assembler.hpp"


Assembler::Assembler() {
}

void Assembler::first_pass() {
    std::string line;
    while (std::getline(std::cin, line)) {
        line = strip_instr(line);
        std::cout << line << "\n";
    }
}

std::string Assembler::strip_instr(std::string input_line) {
    size_t i = 0;
    size_t j = input_line.size() - 1;

    while (i < j && (std::isspace(input_line[i]) || std::isspace(input_line[j]))) {
        if (std::isspace(input_line[i])) {
            i++;
        }

        if (i < j && std::isspace(input_line[j])) {
            j--;
        }
    }

    return input_line.substr(i, j - i + 1);
}