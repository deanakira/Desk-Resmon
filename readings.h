#pragma once

#include <windows.h>
#using <LibreHardwareMonitorLib.dll>

inline bool isRunningAsAdministrator() {
    using namespace System::Security::Principal;
    WindowsPrincipal^ user = gcnew WindowsPrincipal(WindowsIdentity::GetCurrent());
    return user->IsInRole(WindowsBuiltInRole::Administrator);
}

inline float printCpuTemperatures(LibreHardwareMonitor::Hardware::Computer^ computer) {
    using namespace LibreHardwareMonitor::Hardware;
    bool found = false;
    float cpuTemp = -1.0f;
    for each (IHardware^ hardware in computer->Hardware) {
        if (hardware->HardwareType != HardwareType::Cpu) continue;
        hardware->Update();
        for each (ISensor^ sensor in hardware->Sensors) {
            if (sensor->SensorType == SensorType::Temperature && sensor->Value.HasValue) {
                if (sensor->Name == "Core (Tctl/Tdie)" && sensor->Value.Value == 0.0f &&
                    !isRunningAsAdministrator()) continue;
                System::Console::WriteLine("{0}: {1:F1} C", sensor->Name, sensor->Value.Value);
                if (sensor->Name == "Core (Tctl/Tdie)") {
                    cpuTemp = sensor->Value.Value;
                }
                found = true;
            }
        }
    }
    if (!found) System::Console::WriteLine("CPU temperature unavailable. Try running Desk-Resmon as administrator.");
    return cpuTemp;
}

inline int readRamUsagePercent() {
    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);
    if (!GlobalMemoryStatusEx(&memory)) {
        return -1;
    }

    return static_cast<int>(memory.dwMemoryLoad);
}
