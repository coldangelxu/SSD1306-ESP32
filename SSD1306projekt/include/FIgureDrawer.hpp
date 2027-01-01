#pragma once 
#include "LineDrawer.hpp"
namespace js{
    class FigureDrawer : public LineDrawer{
        private:
        static constexpr int crossArm = 2;
        void drawCross(const Point& center, int size, bool on);
        void drawCirclePoints(const Point& center, int x, int y, bool on);
        public:
        FigureDrawer() = default;
        FigureDrawer(int width, int height, uint8_t address, int reset, int sda = 21, int scl = 22);
        virtual ~FigureDrawer() = default;
        void drawTriangle(const Point& p1, const Point& p2, const Point& p3, bool on = true);
        void drawRectangle(const Point& topleftCorner, int width, int height, bool on = true);
        void drawSquare(const Point& topleftCorner, int side, bool on = true);
        void drawCircle(const Point& center, int radius, bool on = true);
    };
}