#pragma once
#include "OledDisplay.hpp"
#include <string>
namespace js{
    class StringDrawer : public OledDisplay{
        private:
        static constexpr int charWidth = 5;
        static constexpr int charHeight = 7;
        static constexpr int spacing = 1;
        static constexpr int firstChar = 32;
        static constexpr int lastChar = 126;
        Point cursor;
        public:
        StringDrawer();
        StringDrawer(int width, int height, uint8_t address, int reset, int sda = 21, int scl = 22);
        virtual ~StringDrawer() = default;
        void setCursor(const Point& position);
        Point getCursor() const;
        void drawChar(const Point& point, char character, bool on = true);
        void drawString(const Point& start, const std::string& text, bool on = true);
        StringDrawer& operator<<(char character);
        StringDrawer& operator<<(const char* text);
        StringDrawer& operator<<(const std::string& text);
        StringDrawer& operator<<(int value);
    };
}