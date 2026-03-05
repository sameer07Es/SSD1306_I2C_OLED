#include <Arduino.h>
#include "ssd1306_display.hpp"
#include <cstring>

void SSD1306_Display::begin() {
    core.init();
}

void SSD1306_Display::update() {
    core.setWindow(0, 127, 0, 7);
    transport.sendData(buffer.data(), 1024);
}

void SSD1306_Display::clearDisplay() {
    buffer.clear();
    update();
}

void SSD1306_Display::setBrightness(uint8_t value) {
    core.setContrast(value);
}

void SSD1306_Display::displayOn() {
    core.displayOn();
}

void SSD1306_Display::displayOff() {
    core.displayOff();
}

void SSD1306_Display::invertDisplay(bool invert) {
    core.invertDisplay(invert);
}

// Vertical scrolling using Display Start Line register (hardware-based, efficient)
void SSD1306_Display::setVerticalOffset(uint8_t offset) {
    // Clamp to valid range (0-63)
    if (offset > 63) offset = 63;
    
    currentYOffset = offset;
    core.setStartLine(offset);
}

void SSD1306_Display::animateToOffset(uint8_t targetOffset, uint16_t delayMs) {
    // Clamp target to valid range
    if (targetOffset > 63) targetOffset = 63;
    
    // Determine direction
    if (currentYOffset < targetOffset) {
        // Scroll down
        for (uint8_t offset = currentYOffset; offset <= targetOffset; offset++) {
            setVerticalOffset(offset);
            delay(delayMs);
        }
    } else if (currentYOffset > targetOffset) {
        // Scroll up
        for (uint8_t offset = currentYOffset; offset >= targetOffset; offset--) {
            setVerticalOffset(offset);
            delay(delayMs);
            if (offset == 0) break; // Prevent underflow
        }
    }
}

void SSD1306_Display::scrollBy(int16_t deltaY) {
    int16_t newOffset = currentYOffset + deltaY;
    
    // Clamp to valid range
    if (newOffset < 0) newOffset = 0;
    if (newOffset > 63) newOffset = 63;
    
    setVerticalOffset(newOffset);
}

// Horizontal scrolling (software-based, requires buffer manipulation)
void SSD1306_Display::setHorizontalOffset(int16_t offset) {
    currentXOffset = offset;
    updateWithHorizontalOffset();
}

void SSD1306_Display::animateHorizontalTo(int16_t targetOffset, uint16_t delayMs) {
    // Determine direction and step
    int16_t step = (currentXOffset < targetOffset) ? 1 : -1;
    
    while (currentXOffset != targetOffset) {
        currentXOffset += step;
        updateWithHorizontalOffset();
        delay(delayMs);
    }
}

void SSD1306_Display::updateWithHorizontalOffset() {
    // For horizontal scrolling, we need to shift the buffer contents
    // This is a simplified implementation - for production, consider
    // dirty region tracking or double buffering
    
    // Note: This is a basic implementation that assumes the application
    // will handle redrawing content at the shifted position
    // A more sophisticated approach would shift existing buffer content
    
    update();
}

// Hardware auto-scroll (uses SSD1306's built-in scrolling)
void SSD1306_Display::startScrollRight(uint8_t start, uint8_t stop) {
    core.startHorizontalScrollRight(start, stop);
}

void SSD1306_Display::startScrollLeft(uint8_t start, uint8_t stop) {
    core.startHorizontalScrollLeft(start, stop);
}

void SSD1306_Display::stopScroll() {
    core.stopScroll();
}
