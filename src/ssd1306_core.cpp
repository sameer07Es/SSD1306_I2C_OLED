#include "ssd1306_core.hpp"

void SSD1306_Core::init() {
    // Exact initialization sequence per SSD1306 specification
    transport.sendCommand(0xAE); // Display off
    transport.sendCommand(0x20); // Set memory addressing mode
    transport.sendCommand(0x00); // Horizontal addressing mode
    transport.sendCommand(0xA8); // Set multiplex ratio
    transport.sendCommand(0x3F); // 1/64 duty
    transport.sendCommand(0xD3); // Set display offset
    transport.sendCommand(0x00); // No offset
    transport.sendCommand(0x40); // Set display start line to 0
    transport.sendCommand(0xA1); // Set segment re-map (column 127 mapped to SEG0)
    transport.sendCommand(0xC8); // Set COM output scan direction (remapped mode)
    transport.sendCommand(0xDA); // Set COM pins hardware configuration
    transport.sendCommand(0x12); // Alternative COM pin configuration
    transport.sendCommand(0x81); // Set contrast control
    transport.sendCommand(0x7F); // Mid-level contrast
    transport.sendCommand(0xA4); // Entire display on (resume to RAM content)
    transport.sendCommand(0xA6); // Set normal display (not inverted)
    
    // Additional required initialization for most SSD1306 modules
    transport.sendCommand(0x8D); // Charge pump setting
    transport.sendCommand(0x14); // Enable charge pump
    transport.sendCommand(0xD5); // Set display clock divide ratio/oscillator frequency
    transport.sendCommand(0x80); // Default setting
    transport.sendCommand(0xD9); // Set pre-charge period
    transport.sendCommand(0xF1); // Phase 1: 15 DCLKs, Phase 2: 1 DCLK
    transport.sendCommand(0xDB); // Set VCOMH deselect level
    transport.sendCommand(0x40); // ~0.77 x VCC
    
    transport.sendCommand(0xAF); // Display on
}

void SSD1306_Core::displayOn() {
    transport.sendCommand(0xAF);
}

void SSD1306_Core::displayOff() {
    transport.sendCommand(0xAE);
}

void SSD1306_Core::setContrast(uint8_t value) {
    transport.sendCommand(0x81);
    transport.sendCommand(value);
}

void SSD1306_Core::setStartLine(uint8_t line) {
    transport.sendCommand(0x40 | (line & 0x3F));
}

void SSD1306_Core::setWindow(uint8_t colStart, uint8_t colEnd,
                             uint8_t pageStart, uint8_t pageEnd) {
    transport.sendCommand(0x21); // Set column address
    transport.sendCommand(colStart);
    transport.sendCommand(colEnd);

    transport.sendCommand(0x22); // Set page address
    transport.sendCommand(pageStart);
    transport.sendCommand(pageEnd);
}

void SSD1306_Core::setMemoryMode(uint8_t mode) {
    transport.sendCommand(0x20);
    transport.sendCommand(mode & 0x03);
}

void SSD1306_Core::setSegmentRemap(bool remap) {
    transport.sendCommand(remap ? 0xA1 : 0xA0);
}

void SSD1306_Core::setComScanDirection(bool decrement) {
    transport.sendCommand(decrement ? 0xC8 : 0xC0);
}

void SSD1306_Core::setMultiplexRatio(uint8_t ratio) {
    transport.sendCommand(0xA8);
    transport.sendCommand(ratio & 0x3F);
}

void SSD1306_Core::setDisplayOffset(uint8_t offset) {
    transport.sendCommand(0xD3);
    transport.sendCommand(offset & 0x3F);
}

void SSD1306_Core::setComPinsConfig(uint8_t config) {
    transport.sendCommand(0xDA);
    transport.sendCommand(config);
}

void SSD1306_Core::invertDisplay(bool invert) {
    transport.sendCommand(invert ? 0xA7 : 0xA6);
}

void SSD1306_Core::startHorizontalScrollRight(uint8_t startPage, uint8_t endPage) {
    transport.sendCommand(0x26); // Right horizontal scroll
    transport.sendCommand(0x00); // Dummy byte
    transport.sendCommand(startPage & 0x07); // Start page
    transport.sendCommand(0x00); // Time interval (fastest)
    transport.sendCommand(endPage & 0x07); // End page
    transport.sendCommand(0x00); // Dummy byte
    transport.sendCommand(0xFF); // Dummy byte
    transport.sendCommand(0x2F); // Activate scroll
}

void SSD1306_Core::startHorizontalScrollLeft(uint8_t startPage, uint8_t endPage) {
    transport.sendCommand(0x27); // Left horizontal scroll
    transport.sendCommand(0x00); // Dummy byte
    transport.sendCommand(startPage & 0x07); // Start page
    transport.sendCommand(0x00); // Time interval (fastest)
    transport.sendCommand(endPage & 0x07); // End page
    transport.sendCommand(0x00); // Dummy byte
    transport.sendCommand(0xFF); // Dummy byte
    transport.sendCommand(0x2F); // Activate scroll
}

void SSD1306_Core::stopScroll() {
    transport.sendCommand(0x2E); // Deactivate scroll
}
