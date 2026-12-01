#include <iostream>
#include "readings.h"

int main() {
    const int usedPercent = readRamUsagePercent();
    if (usedPercent == -1) {
        std::cerr << "Could not read ram usage.\n";
        return 1;
    }

    std::cout << "RAM in use: " << usedPercent << "%\n";
    printCpuTemperatures();
    return 0;
}
