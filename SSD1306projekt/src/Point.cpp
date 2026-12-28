#include "Point.hpp"

namespace js {
        Point::Point() : m_x(64), m_y(32) {}
        Point::Point(int x, int y) : m_x(x), m_y(y){}
        void Point::setX(int sx){
            m_x = sx;
        }
        int Point::getX() const{
            return m_x;
        }
        void Point::setY(int sy){
            m_y = sy;
        }
        int Point::getY() const{
            return m_y;
        }
        Point Point::operator+(const Point& other) const {
            return Point(m_x + other.m_x, m_y + other.m_y);
        }
        Point Point::operator-(const Point& other) const {
            return Point(m_x - other.m_x, m_y - other.m_y);
        }
        bool Point::operator==(const Point& other) const {
            return m_x==other.m_x && m_y==other.m_y;
        }
        bool Point::operator!=(const Point& other) const {
            return m_x!=other.m_x || m_y!=other.m_y;
        }
};