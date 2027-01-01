#include <Arduino.h>
#include "FigureDrawer.hpp"
js::FigureDrawer figures;
void setup() {
    Serial.begin(115200);
    delay(1000);
    try {
        figures.init();
        figures.clear();
        figures.drawTriangle(js::Point(5, 50), js::Point(32, 50), js::Point(18, 12));
        figures.drawRectangle(js::Point(42, 6), 36, 22);
        figures.drawSquare(js::Point(50, 36), 20);
        figures.drawCircle(js::Point(104, 32), 18);
        figures.update();   
    }catch (const js::OledException& e) {
        Serial.print("Blad OLED: ");
        Serial.println(e.what());
    }
}

void loop() {
}