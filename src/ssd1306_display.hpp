#pragma once
#include "ssd1306_core.hpp"
#include "ssd1306_buffer.hpp"

class SSD1306_Display {
public:
    SSD1306_Display(SSD1306_Core& c,
                    SSD1306_Transport& t,
                    SSD1306_Buffer& b)
        : core(c), transport(t), buffer(b), currentXOffset(0), currentYOffset(0) {}

    // Basic operations
    void begin();
    void update();
    void clearDisplay();
    
    // Display control
    void setBrightness(uint8_t value);
    void displayOn();
    void displayOff();
    void invertDisplay(bool invert);
    
    // Vertical scrolling (hardware-based, efficient)
    void setVerticalOffset(uint8_t offset);
    void animateToOffset(uint8_t targetOffset, uint16_t delayMs);
    uint8_t getVerticalOffset() const { return currentYOffset; }
    
    // Horizontal scrolling (software-based, requires redraw)
    void setHorizontalOffset(int16_t offset);
    void animateHorizontalTo(int16_t targetOffset, uint16_t delayMs);
    int16_t getHorizontalOffset() const { return currentXOffset; }
    
    // Alternative scrolling methods for convenience
    void scrollBy(int16_t deltaY);  // Vertical scroll by delta
    
    // Hardware auto-scroll (wraparound behavior)
    void startScrollRight(uint8_t start, uint8_t stop);
    void startScrollLeft(uint8_t start, uint8_t stop);
    void stopScroll();
    
    // Buffer access
    SSD1306_Buffer& getBuffer() { return buffer; }

private:
    SSD1306_Core& core;
    SSD1306_Transport& transport;
    SSD1306_Buffer& buffer;
    
    // Offset tracking (no globals, per-instance state)
    int16_t currentXOffset;
    uint8_t currentYOffset;
    
    // Helper for horizontal scrolling redraw
    void updateWithHorizontalOffset();
};
