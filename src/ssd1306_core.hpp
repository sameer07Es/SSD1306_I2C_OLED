#pragma once
#include "ssd1306_transport.hpp"

class SSD1306_Core {
public:
    SSD1306_Core(SSD1306_Transport& t) : transport(t) {}

    // Initialization and power
    void init();
    void displayOn();
    void displayOff();
    
    // Display configuration
    void setContrast(uint8_t value);
    void setStartLine(uint8_t line);
    void setWindow(uint8_t colStart, uint8_t colEnd,
                   uint8_t pageStart, uint8_t pageEnd);
    void setMemoryMode(uint8_t mode);
    void setSegmentRemap(bool remap);
    void setComScanDirection(bool decrement);
    void setMultiplexRatio(uint8_t ratio);
    void setDisplayOffset(uint8_t offset);
    void setComPinsConfig(uint8_t config);
    void invertDisplay(bool invert);
    
    // Hardware scrolling (SSD1306 auto-scroll feature)
    void startHorizontalScrollRight(uint8_t startPage, uint8_t endPage);
    void startHorizontalScrollLeft(uint8_t startPage, uint8_t endPage);
    void stopScroll();

private:
    SSD1306_Transport& transport;
};
