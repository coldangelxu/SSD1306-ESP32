#include "LineDrawer.hpp"
namespace js{
    LineDrawer::LineDrawer(int width, int height, uint8_t address, int reset, int sda, int scl)
    : OledDisplay(width, height, address, reset, sda, scl ){};
    void LineDrawer::drawLine(const Point& pointStart, const Point& pointEnd, bool on){
        if(!isInitialized()){
            throw OledNotInitializedException("Oled is not initialized");
        }
        int x1 = pointStart.getX();
        int y1 = pointStart.getY();
        int x2 = pointEnd.getX();
        int y2 = pointEnd.getY();
        int w = getWidth();
        int h = getHeight();
        if(x1 < 0 || x1 >= w || x2 < 0 || x2 >= w || y1 < 0 || y1 >= h || y2 < 0 || y2 >= h){
            throw OledOutOfBoundsException("Points are out of OLED screen");
        }
        int d, dx, dy, ai, bi, xi, yi;
        int x = x1, y = y1;
        if (x1 < x2){
            xi = 1;
            dx = x2 - x1;
        }else{
            xi = -1;
            dx =  x1 - x2;
        }
        if(y1 < y2){
            yi = 1;
            dy = y2 - y1;
        }else{
            yi = -1;
            dy = y1 - y2;
        }
        drawPixel(Point(x1,y1), on);
        if (dx > dy){
            ai = (dy - dx) * 2;
            bi = dy * 2;
            d = bi - dx;
            while (x != x2){
                if(d >= 0){
                    x += xi;
                    y += yi;
                    d += ai;
                }else{
                    d += bi;
                    x += xi;
                }
                drawPixel(Point(x,y), on);
            }
        }else{
            ai = (dx - dy) * 2;
            bi = dx * 2;
            d = bi - dy;
            while(y != y2){
                if (d >= 0){
                    x += xi;
                    y += yi;
                    d += ai;
                }else{
                    d += bi;
                    y += yi;
                }
                drawPixel(Point(x,y), on);
            }
        }
    }
}