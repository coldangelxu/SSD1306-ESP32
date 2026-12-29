#include <Arduino.h>
#include "LineDrawer.hpp"
#include "Point.hpp"

void setup() {
    Serial.begin(115200);
    delay(1000);

    js::LineDrawer lines;
    try {
        lines.init();
        lines.clear();
        lines.drawLine(js::Point(64,62), js::Point(32, 32));
        lines.drawLine(js::Point(64,62), js::Point(96, 32));
        lines.update();
    } catch (const js::OledException& e) {
        Serial.println(e.what());
    }
}
void loop() {
}