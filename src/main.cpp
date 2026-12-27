#include "isa/Assembler.hpp"
#include <iostream>
#include <cstdint>
#include <iomanip>

int main() {
    Assembler a;
    a.first_pass();
    a.second_pass();
}
