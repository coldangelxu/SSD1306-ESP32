#include "FigureDrawer.hpp"
namespace js{
    FigureDrawer::FigureDrawer(int width, int height, uint8_t address,int reset,int sda,int scl) : LineDrawer(width, height, address, reset, sda, scl){}
    void FigureDrawer::drawCross(const Point& center, int size, bool on){
        int cx = center.getX();
        int cy = center.getY();
        int w = getWidth();
        int h = getHeight();
        for (int delta = -size; delta <=size; delta++){
            int px = cx + delta;
            if(px >= 0 && px < w && cy >= 0 && cy < h){
                drawPixel(Point(px, cy), on);
            }
            int py = cy + delta;
            if(cx >= 0 && cx < w && py >= 0 && py < h) {
                drawPixel(Point(cx, py), on);
            }
        }
    }
    void FigureDrawer::drawCirclePoints(const Point& center, int x, int y, bool on){
        int cx = center.getX();
        int cy = center.getY();
        drawPixel(Point(cx + x,cy + y), on);
        drawPixel(Point(cx - x,cy + y), on);
        drawPixel(Point(cx + x,cy - y), on);
        drawPixel(Point(cx - x,cy - y), on);
        drawPixel(Point(cx + y,cy + x), on);
        drawPixel(Point(cx - y,cy + x), on);
        drawPixel(Point(cx + y,cy - x), on);
        drawPixel(Point(cx - y,cy - x), on);
    }
    void FigureDrawer::drawTriangle(const Point& p1, const Point& p2, const Point& p3, bool on){
        if (!isInitialized()){
            throw OledNotInitializedException("Oled is not initialized");
        }
        int w = getWidth();
        int h = getHeight();
        if(p1.getX() < 0 || p1.getX() >= w || p1.getY() < 0 || p1.getY() >= h || 
           p2.getX() < 0 || p2.getX() >= w || p2.getY() < 0 || p2.getY() >= h ||
           p3.getX() < 0 || p3.getX() >= w || p3.getY() < 0 || p3.getY() >= h) {
            throw OledOutOfBoundsException("Triangle is out of bounds");
        };
        int crossProduct = (p2.getX() - p1.getX()) * (p3.getY() - p1.getY()) 
                         - (p2.getY() - p1.getY()) * (p3.getX() - p1.getX());
        if(crossProduct == 0){
            throw OledInvalidArgumentException("Triangle points are colinear");
        }
        drawLine(p1 ,p2, on);
        drawLine(p2, p3, on);
        drawLine(p3, p1, on);
        int cx = (p1.getX() + p2.getX() + p3.getX() + 1) / 3;
        int cy = (p1.getY() + p2.getY() + p3.getY() + 1) / 3;
        drawCross(Point(cx, cy), crossArm, on);
    }
    void FigureDrawer::drawRectangle(const Point& topleftCorner, int width, int height, bool on){
        if (!isInitialized()){
            throw OledNotInitializedException("Oled is not initialized");
        }  
        if (width <= 0 || height <= 0){
            throw OledInvalidArgumentException("Rectangle width or height has to be positive");
        }
        int x = topleftCorner.getX();
        int y = topleftCorner.getY();
        if (x < 0 || y < 0 || x + width > getWidth() || y + height > getHeight()) {
            throw OledOutOfBoundsException("Rectangle parameters are out of bounds");
        }
        Point topRightCorner = Point(x + width - 1, y);
        Point bottomRightCorner = Point(x + width - 1, y + height - 1);
        Point bottomLeftCorner = Point(x, y + height - 1);
        drawLine(topleftCorner, topRightCorner, on);
        drawLine(topRightCorner, bottomRightCorner, on);
        drawLine(bottomRightCorner, bottomLeftCorner, on);
        drawLine(bottomLeftCorner, topleftCorner, on);
        int cx = x + (width - 1) / 2;
        int cy = y + (height - 1) / 2;
        drawCross(Point(cx, cy), crossArm, on);
    }
    void FigureDrawer::drawSquare(const Point& topleftCorner, int side, bool on){
        drawRectangle(topleftCorner, side, side, on);
    }
    void FigureDrawer::drawCircle(const Point& center, int radius, bool on){
        if (!isInitialized()) {
            throw OledNotInitializedException("Oled is not initialized");
        }
        if (radius <= 0) {
            throw OledInvalidArgumentException("Circle radius must be positive");
        }
        int cx = center.getX();
        int cy = center.getY();
        if (cx - radius < 0 || cx + radius >= getWidth() ||
            cy - radius < 0 || cy + radius >= getHeight()) {
            throw OledOutOfBoundsException("Circle is out of bounds");
        }
        drawPixel(Point(cx, cy), on);
        int x = 0;
        int y = radius;
        int delta = 1 - radius;
        while (x <= y)
        {
            drawCirclePoints(center, x, y, on);
            if (delta < 0){
                delta += 2 * x + 3;
            }else{
                delta += 2 * (x - y) + 5;
                y--;
            }
            x++;
        }
        
    }
}