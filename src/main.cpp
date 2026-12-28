#include "isa/Assembler.hpp"
#include <iostream>
#include <cstdint>
#include <iomanip>

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cout << "Requires path to RISC-V Assembly File\n";
        exit(1);
    }

    std::string file_name = argv[1];

    Assembler a;
    a.first_pass(file_name);
    a.second_pass();
}
