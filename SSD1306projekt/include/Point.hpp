#pragma once
namespace js {
    class Point{
        private:
        int m_x;
        int m_y;
        public:
        Point();
        Point(int x, int y);
        void setX(int sx);
        int getX() const;
        void setY(int sy);
        int getY() const;
        Point operator+(const Point& other) const;
        Point operator-(const Point& other) const;
        bool operator==(const Point& other) const;
        bool operator!=(const Point& other) const;
    };
}