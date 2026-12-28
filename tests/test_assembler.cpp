#include "../include/isa/Assembler.hpp"
#include <cassert>

void test_basic_assembly() {
    Assembler assembler;
    
    std::stringstream ss;
    std::streambuf *old_buffer = std::cout.rdbuf(ss.rdbuf());
    
    assembler.assemble_program("./tests/basic.s");
    
    std::cout.rdbuf(old_buffer);
    std::string output = ss.str();
    assert(output == "3100b3\n");

    std::cout << "Pass Basic Assembly Test\n";
}

void test_assembler_1() {
    Assembler a;
    std::stringstream ss;
    std::streambuf *old_buffer = std::cout.rdbuf(ss.rdbuf());

    a.assemble_program("./tests/test_assembler_1.s");

    std::cout.rdbuf(old_buffer);
    std::string output = ss.str();

    std::string correct = "3100b3\n"
                   "c08213\n"
                   "20f2b3\n"
                   "f27313\n"
                   "20e3b3\n"
                   "103e413\n"
                   "20c4b3\n"
                   "40208533\n";
    
    assert(output == correct);

    std::cout << "Pass Assembler Test 1\n";
}

void test_assembler_2() {
    Assembler a;
    std::stringstream ss;
    std::streambuf *old_buffer = std::cout.rdbuf(ss.rdbuf());

    a.assemble_program("./tests/test_assembler_2.s");

    std::cout.rdbuf(old_buffer);
    std::string output = ss.str();

    std::string correct = "a14093\n7211b3\n";
    
    assert(output == correct);

    std::cout << "Pass Assembler Test 2\n";
}

void test_assembler_branches() {
    Assembler a;
    std::stringstream ss;
    std::streambuf *old_buffer = std::cout.rdbuf(ss.rdbuf());

    a.assemble_program("./tests/test_assembler_branches.s");

    std::cout.rdbuf(old_buffer);
    std::string output = ss.str();

    std::string correct = "208463\n"
                          "209263\n"
                          "20c063\n"
                          "fe20dee3\n"
                          "fe20ece3\n"
                          "fe20fae3\n";
    
    
    assert(output == correct);

    std::cout << "Pass Assembler Branches Test\n";
}

void test_assembler_loads() {
    Assembler a;
    std::stringstream ss;
    std::streambuf *old_buffer = std::cout.rdbuf(ss.rdbuf());

    a.assemble_program("./tests/test_assembler_loads.s");

    std::cout.rdbuf(old_buffer);
    std::string output = ss.str();

    std::string correct = "8103\n"
                          "409183\n"
                          "80a203\n"
                          "c0c283\n"
                          "100d303\n";
    
    assert(output == correct);

    std::cout << "Pass Assembler Loads Test\n";
}

void test_assembler_saves() {
    Assembler a;
    std::stringstream ss;
    std::streambuf *old_buffer = std::cout.rdbuf(ss.rdbuf());

    a.assemble_program("./tests/test_assembler_saves.s");

    std::cout.rdbuf(old_buffer);
    std::string output = ss.str();

    std::string correct = "208023\n"
                          "309223\n"
                          "40a423\n";
    
    assert(output == correct);

    std::cout << "Pass Assembler Saves Test\n";
}

int main() {
    test_basic_assembly();
    test_assembler_1();
    test_assembler_2();
    test_assembler_branches();
    test_assembler_loads();
    test_assembler_saves();
}


