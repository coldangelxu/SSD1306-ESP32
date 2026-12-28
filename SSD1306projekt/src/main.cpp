#include "Point.hpp"
#include <Arduino.h>
#include "OledDisplay.hpp"
void setup() {
    Serial.begin(115200); // Starting Serial Port
    js::OledDisplay oled;
    oled.init();
    oled.drawPixel(js::Point(10,2));
    oled.drawPixel(js::Point(11,2));
    oled.drawPixel(js::Point(12,2));
    oled.drawPixel(js::Point(13,2));
    oled.drawPixel(js::Point(14,2));
    oled.drawPixel(js::Point(15,2));
    oled.drawPixel(js::Point(16,2));
    oled.drawPixel(js::Point(17,2));
    oled.update();
}
void loop() {
}