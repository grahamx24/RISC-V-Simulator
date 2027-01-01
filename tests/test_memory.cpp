#include "../include/cpu/Memory.hpp"
#include <cassert>


void test_rw_bytes() {
    Memory m(256);

    assert(m.read_byte(150) == 0);

    m.write_byte(0, 4);
    assert(m.read_byte(0) == 4);

    m.write_byte(40, 12);
    assert(m.read_byte(40) == 12);

    m.write_byte(200, 128);
    assert(m.read_byte(200) == 128);

    std::cout << "Pass Memory RW Byte Test\n";
}

void test_rw_half() {
    Memory m(256);

    m.write_half(4, 0b1110111000010001);
    assert(m.read_half(4) == 0b1110111000010001);
    assert(m.read_byte(4) == 0b00010001);
    assert(m.read_byte(5) == 0b11101110);

    m.write_byte(4, 0xFF);
    assert(m.read_byte(4) == 0xFF);
    assert(m.read_byte(5) == 0b11101110);

    m.write_half(25, 0xFAAF);
    assert(m.read_half(25) == 0xFAAF);
    assert(m.read_byte(25) == 0xAF);
    assert(m.read_byte(26) == 0xFA);

    std::cout << "Pass Memory RW Half Test\n";
}

void test_rw_word() {
    Memory m(256);

    m.write_word(4, 0xAFCBABCA);
    assert(m.read_word(4) == 0xAFCBABCA);
    assert(m.read_half(4) == 0xABCA);
    assert(m.read_half(6) == 0xAFCB);
    assert(m.read_byte(4) == 0xCA);

    std::cout << "Pass Memory RW Word Test\n";
}


int main() {
    test_rw_bytes();
    test_rw_half();
    test_rw_word();
}