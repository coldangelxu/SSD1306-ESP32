#pragma once
#include "OledDisplay.hpp"
namespace js{
    class LineDrawer : public OledDisplay{
        public:
        LineDrawer() = default;
        LineDrawer(int width, int height, uint8_t address, int reset, int sda = 21, int scl = 22);
        virtual ~LineDrawer() = default;
        void drawLine(const Point& pointStart, const Point& pointEnd, bool on = true);

    };
}