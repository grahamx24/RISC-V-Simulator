#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <cctype>

struct Instruction {
    std::string name;
    std::string field0;
    std::string field1;
    std::string field2;
};

class Assembler {
    private:
        // label string -> defined address
        std::unordered_map<std::string, int> labels;
        // store for the second pass
        std::vector<Instruction> instr_lines;

        std::string strip_instr(std::string input_line);
    public:
        Assembler();
        void first_pass();
};
