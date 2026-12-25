#using <System.dll>
#include "readings.h"
using namespace System::IO::Ports;

ref class MonitorControl {
public:
    static System::Threading::ManualResetEvent^ stopRequested =
        gcnew System::Threading::ManualResetEvent(false);

    static void onCancel(System::Object^, System::ConsoleCancelEventArgs^ args) {
        args->Cancel = true;
        stopRequested->Set();
    }
};

int main() {
    using namespace System;
    using namespace LibreHardwareMonitor::Hardware;

    SerialPort^ port = gcnew SerialPort("COM3", 115200);
    port->WriteTimeout = 1000;

    Console::CancelKeyPress += gcnew ConsoleCancelEventHandler(&MonitorControl::onCancel);
    Computer^ computer = gcnew Computer();
    computer->IsCpuEnabled = true;

    try {
        computer->Open();
        port->Open();
        Console::WriteLine("Desk-Resmon  Refresh: 1 second  Ctrl+C to stop");

        do {
            const int usedPercent = readRamUsagePercent();
            if (usedPercent == -1) {
                Console::WriteLine("Could not read RAM usage.");
            } else {
                Console::WriteLine("RAM in use: {0}%", usedPercent);
            }

            float cpuTemp = printCpuTemperatures(computer);
            String^ data = String::Format(
                System::Globalization::CultureInfo::InvariantCulture,
                "{0},{1:F1}",
                usedPercent,
                cpuTemp
            );
            port->WriteLine(data);

            Console::WriteLine();
        } while (!MonitorControl::stopRequested->WaitOne(1000)); // Refresh interval in milliseconds.
    }
    finally {
        computer->Close();
        if (port->IsOpen) {
            port->Close();
        }
    }
    return 0;
}
