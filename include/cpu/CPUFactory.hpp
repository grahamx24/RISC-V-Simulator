#include "cpu/CPU.hpp"
#include "cpu/SingleCycleCPU.hpp"


enum class CPU_types {
    SingleCycleCPU
};


class CPUFactory {
    private:
    public:
        CPU* create_cpu(const CPU_types type);
};