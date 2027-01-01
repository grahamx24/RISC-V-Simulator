#include "../include/cpu/Registers.hpp"
#include <cassert>

void test_basic_rw() {
    Registers r;

    //should all be intialized to 0
    for (int i = 0; i < 32; i++) {
        assert(r.read_reg(i) == 0);
    }
    // attempt to overwrite 0 reg, should remain 0
    r.write_reg(0, 1997);
    assert(r.read_reg(0) == 0);

    // basic read and write functionality
    r.write_reg(1, 4);
    assert(r.read_reg(1) == 4);

    r.write_reg(31, 27);
    assert(r.read_reg(31) == 27);

    r.write_reg(12, 1);
    assert(r.read_reg(12) == 1);

    r.write_reg(1, 3);
    assert(r.read_reg(1) == 3);

    std::cout << "Pass Basic RW Register Test\n";
}


int main() {
    test_basic_rw();
}