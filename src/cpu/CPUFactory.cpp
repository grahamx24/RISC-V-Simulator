#include "cpu/CPUFactory.hpp"


CPU* CPUFactory::create_cpu(const CPU_types type) {
    switch (type) {
        case CPU_types::SingleCycleCPU:
            return new SingleCycleCPU();
        default:
            std::cout << "Invalid CPU Type\n";
            exit(1);
    }
}