#pragma once

#include <windows.h>

inline int readRamUsagePercent() {
    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);
    if (!GlobalMemoryStatusEx(&memory)) {
        return -1;
    }

    return static_cast<int>(memory.dwMemoryLoad);
}
