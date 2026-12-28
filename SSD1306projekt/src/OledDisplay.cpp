#include "OledDisplay.hpp"
#include <Arduino.h>
#include <Wire.h>
#include <cstring>
#include "ssd1306.h"

namespace js{
    std::unique_ptr<ssd1306> OledDisplay::oledDriver = nullptr;
    uint8_t OledDisplay::bufferTable[bufferMaxSize] = {};
    bool OledDisplay::oledInitialized = false;
    bool OledDisplay::oledToUpdate = false;
    int OledDisplay::oledActiveWidth = 128;
    int OledDisplay::oledActiveHeight = 64;
    OledDisplay::OledDisplay() : oledWidth(128), oledHeight(64), oledAddress(0x3C), resetPin(4), oledSDA(21), oledSCL(22){}
    OledDisplay::OledDisplay(int width, int height, uint8_t address, int reset, int sda, int scl) : 
    oledWidth(width), oledHeight(height), oledAddress(address), resetPin(reset), oledSDA(sda), oledSCL(scl){
        if (width < 1 || width > 128){
            throw OledInvalidArgumentException("Oled width has to be in range from 1 to 128");
        }
        if (height < 1 || height > 64 || height % 8 != 0){
            throw OledInvalidArgumentException("Oled height has to be in range from 1 to 64 and divided by 8");
        }
        if (address != 0x3C && address != 0x3D){
            throw OledInvalidArgumentException("Oled address has to be 0x3C or 0x3D");
        }
        if (reset < 0 || sda < 0 || scl < 0){
            throw OledInvalidArgumentException("Oled Pins: reset, sda, scl has to be positive");
        }
    }
    void OledDisplay::ensureOledInitialized(){
        if(!oledInitialized || !oledDriver){
            throw OledNotInitializedException("Oled or driver is not initialized");
        }
    }
    void OledDisplay::init(){
        if (oledInitialized){
            return;
        }
        Wire.begin(oledSDA,oledSCL);
        std::memset(bufferTable, 0, bufferMaxSize);
        oledDriver.reset(new ssd1306(static_cast<uint8_t>(oledWidth),static_cast<uint8_t>(oledHeight)));
        int status = oledDriver->setup(Wire, oledAddress, resetPin, bufferTable);
        if (status != 0){
            oledDriver.reset();
            throw OledInitException("Oled cannot be initialized");
        }
        bool detect = oledDriver->detect();
        if (!detect){
            oledDriver.reset();
            throw OledInitException("Oled cannot be initialized");
        }
        if (oledHeight == 64){
            oledDriver->command_send(ssd1306::COMMAND_PADS_CONFIGURATION, 0x12);
            oledDriver->command_send(ssd1306::COMMAND_MULTIPLEX_SET, 63);
            oledDriver->command_send(ssd1306::COMMAND_DISPLAY_OFFSET_SET, 0x00);
            oledDriver->command_send(ssd1306::COMMAND_STARTLINE_SET, 0x40);
        }
        oledActiveWidth = oledWidth;
        oledActiveHeight = oledHeight;
        oledInitialized = true;
        clear();
        update();
    }
    void OledDisplay::clear(){
        ensureOledInitialized();
        oledDriver->clear();
        oledToUpdate = true;
    }
    void OledDisplay::update(){
        ensureOledInitialized();
        if (!oledToUpdate){
            return;
        }
        int displayStatus = oledDriver->display();
        if (displayStatus != 0){
            throw OledInitException("Oled display update failed");
        }
        oledToUpdate = false;
    }
    void OledDisplay::drawPixel(const Point& point, bool on){
        ensureOledInitialized();
        int x = point.getX();
        int y = point.getY();
        if(x < 0 || x >= oledActiveWidth || y < 0 || y >= oledActiveHeight){
            throw OledOutOfBoundsException("Coordinates from point are out of bounds");
        }
        uint16_t index = x + (y / 8) * oledActiveWidth;
        uint8_t mask = 1U << (y % 8);
        bool wasActive = (bufferTable[index] & mask ) != 0;
        int result = oledDriver->pixel_set(static_cast<uint8_t>(x),static_cast<uint8_t>(y), on ? 1 : 0);
        if (result != 0){
            throw OledOutOfBoundsException("Coordinates from point are out of bounds");
        }
        if(on != wasActive){
            oledToUpdate = true;
        }
    }
    void OledDisplay::drawBitmap(const Point& point, const uint8_t* bitmap, int width, int height, bool on){
        ensureOledInitialized();
        if (bitmap == nullptr || width <= 0 || height <= 0){
            throw OledInvalidArgumentException("Bitmap is empty or have wrong size");
        }
        int bytesInRow = (width + 7)/8;
        for (int y = 0; y < height; y++){
            for (int x = 0; x < width; x++){
                uint8_t mask = static_cast<uint8_t>(0x80 >> (x % 8));
                int byteIndex = y * bytesInRow + (x / 8);
                if ((bitmap[byteIndex] & mask) != 0){
                    drawPixel(point + Point(x,y), on);
                }
            }
        }
    }
    void OledDisplay::drawAnimation(const Point& point, const std::vector<const uint8_t*>& frames, int width, int height, uint32_t delayFrame, int loops){
        ensureOledInitialized();
        if(frames.empty() || width <= 0 || height <= 0 || loops <= 0){
            throw OledInvalidArgumentException("frames is empty or have wrong size");
        }
        for (const uint8_t* frame : frames){
            if (frame == nullptr){
                throw OledInvalidArgumentException("One of the frames is empty");
            }
        }
        for (int loop = 0; loop < loops; loop++){
            for(const uint8_t* frame : frames){
                clear();
                drawBitmap(point, frame, width, height);
                update();
                delay(delayFrame);
            }
        }
    }
    int OledDisplay::getWidth() const{
        return oledInitialized ? oledActiveWidth : oledWidth;
    }
    int OledDisplay::getHeight() const{
        return oledInitialized ? oledActiveHeight : oledHeight;
    }
    bool OledDisplay::isInitialized() const{
        return oledInitialized;
    }
}