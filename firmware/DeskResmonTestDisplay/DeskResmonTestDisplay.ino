#include <M5Cardputer.h>

void setup() {
    auto cfg = M5.config();
    M5Cardputer.begin(cfg);

    Serial.begin(115200);

    M5Cardputer.Display.setRotation(1);
    M5Cardputer.Display.setTextSize(2);
    M5Cardputer.Display.fillScreen(BLACK);
    M5Cardputer.Display.println("Waiting for data...");
}

void printReading(const char* label, float value, const char* unit) {
    if (value < 0) {
        M5Cardputer.Display.printf("%s: N/A\n", label);
    } else {
        M5Cardputer.Display.printf("%s: %.1f%s\n", label, value, unit);
    }
}

void loop() {
    M5Cardputer.update();

    if (Serial.available()) {
        String data = Serial.readStringUntil('\n');

        int ram;
        float cpuTemp;
        float cpuUsage;
        float gpuTemp;
        float gpuUsage;
        float vramUsage;

        if (sscanf(data.c_str(), "%d,%f,%f,%f,%f,%f", &ram, &cpuTemp, &cpuUsage,
                   &gpuTemp, &gpuUsage, &vramUsage) == 6) {
            M5Cardputer.Display.fillScreen(BLACK);
            M5Cardputer.Display.setCursor(10, 8);

            if (ram < 0) M5Cardputer.Display.println("RAM: N/A");
            else M5Cardputer.Display.printf("RAM: %d%%\n", ram);
            printReading("CPU temp", cpuTemp, " C");
            printReading("CPU load", cpuUsage, "%");
            printReading("GPU temp", gpuTemp, " C");
            printReading("GPU load", gpuUsage, "%");
            printReading("VRAM", vramUsage, "%");
        }
    }
}
