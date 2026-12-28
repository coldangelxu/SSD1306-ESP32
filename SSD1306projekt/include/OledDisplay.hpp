#pragma once
#include <cstdint>
#include <memory>
#include "OledExceptions.hpp"
#include "Point.hpp"
#include <vector>
class ssd1306;
namespace js {
    class OledDisplay{
        private:
        static constexpr int bufferMaxSize = 1024;
        static std::unique_ptr<ssd1306> oledDriver;
        static uint8_t bufferTable[bufferMaxSize];
        static bool oledInitialized;
        static bool oledToUpdate;
        static int oledActiveWidth;
        static int oledActiveHeight;
        int oledWidth;
        int oledHeight;
        uint8_t oledAddress;
        int resetPin;
        int oledSDA;
        int oledSCL;
        static void ensureOledInitialized();
        public:
        OledDisplay();
        OledDisplay(int width, int height, uint8_t address, int reset, int sda = 21, int scl = 22);
        virtual ~OledDisplay() = default;
        void init();
        void clear();
        void update();
        void drawPixel(const Point& point, bool on = true);
        void drawBitmap(const Point& point, const uint8_t* bitmap, int width, int height, bool on = true);
        void drawAnimation(const Point& point, const std::vector<const uint8_t*>& frames, int width, int height, uint32_t delayFrame, int loops = 1);
        int getWidth() const;
        int getHeight() const;
        bool isInitialized() const;
    };
}