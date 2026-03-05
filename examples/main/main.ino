#include <Arduino.h>
#include <Wire.h>

#include "../arduino_i2c.hpp"
#include "../ssd1306_transport.hpp"
#include "../ssd1306_core.hpp"
#include "../ssd1306_buffer.hpp"
#include "../ssd1306_display.hpp"

#define SDA_PIN 21
#define SCL_PIN 22

// Stack-allocated buffer
SSD1306_Buffer buffer;

// Pointers for objects requiring post-Wire initialization
ArduinoI2C* i2c = nullptr;
SSD1306_Transport* transport = nullptr;
SSD1306_Core* core = nullptr;
SSD1306_Display* display = nullptr;

enum DemoMode {
    MODE_PIXELS,
    MODE_LINES,
    MODE_RECTANGLES,
    MODE_CIRCLES,
    MODE_TEXT,
    MODE_NOKIA_ICONS,
    MODE_VERTICAL_SCROLL,
    MODE_HORIZONTAL_SCROLL,
    MODE_HARDWARE_SCROLL,
    MODE_COUNT
};

DemoMode currentMode = MODE_PIXELS;
unsigned long lastModeChange = 0;
const unsigned long MODE_DURATION = 4000; // 4 seconds per demo

void setup() {
    Serial.begin(115200);
    Serial.println("\n=== SSD1306 Full Driver Demo ===");
    Serial.println("Architecture: Layered, modular design");
    Serial.println("No clock manipulation in library");
    
    // ===== APPLICATION LAYER I²C CONFIGURATION =====
    // Critical: I²C must be configured HERE, not in library
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(500000); // 500 kHz selected by application
    Serial.println("I2C: 500 kHz (application-configured)");
    
    // ===== DRIVER INITIALIZATION =====
    // Driver assumes I²C is ready
    i2c = new ArduinoI2C(Wire);
    transport = new SSD1306_Transport(*i2c, 0x3C);
    core = new SSD1306_Core(*transport);
    display = new SSD1306_Display(*core, *transport, buffer);
    
    display->begin();
    display->setBrightness(128);
    
    Serial.println("Display: Initialized");
    Serial.println("Starting demo cycle...\n");
}

void demoPixels() {
    Serial.println("Demo: Pixel drawing");
    buffer.clear();
    
    // Diagonal lines
    for (int i = 0; i < 64; i++) {
        buffer.setPixel(i, i, true);
        buffer.setPixel(i + 64, i, true);
    }
    
    // Border
    for (int x = 0; x < 128; x++) {
        buffer.setPixel(x, 0, true);
        buffer.setPixel(x, 63, true);
    }
    for (int y = 0; y < 64; y++) {
        buffer.setPixel(0, y, true);
        buffer.setPixel(127, y, true);
    }
    
    display->update();
}

void demoLines() {
    Serial.println("Demo: Line drawing (Bresenham)");
    buffer.clear();
    
    // Radiating lines from center
    int cx = 64, cy = 32;
    for (int angle = 0; angle < 360; angle += 30) {
        float rad = angle * 3.14159 / 180.0;
        int x = cx + (int)(40 * cos(rad));
        int y = cy + (int)(25 * sin(rad));
        buffer.drawLine(cx, cy, x, y, true);
    }
    
    display->update();
}

void demoRectangles() {
    Serial.println("Demo: Rectangles");
    buffer.clear();
    
    // Nested rectangles
    for (int i = 0; i < 5; i++) {
        buffer.drawRect(10 + i * 8, 8 + i * 5, 108 - i * 16, 48 - i * 10, true);
    }
    
    // Filled rectangles
    buffer.fillRect(60, 8, 8, 8, true);
    buffer.fillRect(60, 48, 8, 8, true);
    
    display->update();
}

void demoCircles() {
    Serial.println("Demo: Circles (Midpoint algorithm)");
    buffer.clear();
    
    // Concentric circles
    for (int r = 5; r < 30; r += 6) {
        buffer.drawCircle(64, 32, r, true);
    }
    
    // Filled circles
    buffer.fillCircle(32, 32, 10, true);
    buffer.fillCircle(96, 32, 10, true);
    
    display->update();
}

void demoText() {
    Serial.println("Demo: Text rendering");
    buffer.clear();
    
    buffer.drawString(10, 2, "SSD1306", true);
    buffer.drawString(10, 12, "Layered", true);
    buffer.drawString(10, 22, "Driver", true);
    buffer.drawString(10, 34, "Graphics", true);
    buffer.drawString(10, 46, "ESP32", true);
    
    display->update();
}

void demoNokiaIcons() {
    Serial.println("Demo: Nokia-style icons");
    buffer.clear();

    buffer.drawString(30, 2, "NOKIA UI", true);
    buffer.drawLine(6, 12, 121, 12, true);

    buffer.drawNokiaIcon(10, 20, SSD1306_Buffer::ICON_SIGNAL);
    buffer.drawNokiaIcon(32, 20, SSD1306_Buffer::ICON_BATTERY);
    buffer.drawNokiaIcon(54, 20, SSD1306_Buffer::ICON_MESSAGE);
    buffer.drawNokiaIcon(76, 20, SSD1306_Buffer::ICON_PHONE);
    buffer.drawNokiaIcon(98, 20, SSD1306_Buffer::ICON_HEART);

    buffer.drawString(24, 40, "MENU   SMS", true);
    buffer.drawRect(18, 36, 92, 16, true);

    display->update();
}

void demoVerticalScroll() {
    Serial.println("Demo: Vertical scroll (Display Start Line)");
    buffer.clear();
    
    // Draw reference pattern
    for (int y = 0; y < 64; y += 8) {
        buffer.drawLine(0, y, 127, y, true);
        char buf[8];
        snprintf(buf, sizeof(buf), "Y:%d", y);
        buffer.drawString(50, y + 1, buf, true);
    }
    
    display->update();
    delay(500);
    
    // Animate vertical scroll (hardware-based, efficient)
    Serial.println("  Scrolling down...");
    display->animateToOffset(32, 20);
    delay(500);
    
    Serial.println("  Scrolling back up...");
    display->animateToOffset(0, 20);
}

void demoHorizontalScroll() {
    Serial.println("Demo: Horizontal scroll (software-based)");
    buffer.clear();
    
    // Draw content wider than screen
    buffer.drawString(10, 10, "Horizontal", true);
    buffer.drawString(10, 20, "Scrolling", true);
    buffer.drawString(10, 30, "Software", true);
    buffer.drawString(10, 40, "Driven", true);
    
    display->update();
    delay(1000);
    
    // Note: Full horizontal scrolling requires application-level
    // content management. This is a placeholder demonstration.
    Serial.println("  (Requires application-level content mgmt)");
}

void demoHardwareScroll() {
    Serial.println("Demo: Hardware auto-scroll");
    buffer.clear();
    
    buffer.drawString(20, 8, "HARDWARE", true);
    buffer.drawString(20, 24, "SCROLL", true);
    buffer.drawString(20, 40, "MODE", true);
    
    display->update();
    delay(1000);
    
    // Hardware scroll right
    Serial.println("  Scrolling right...");
    display->startScrollRight(0, 7);
    delay(2000);
    display->stopScroll();
    delay(500);
    
    // Hardware scroll left
    Serial.println("  Scrolling left...");
    display->startScrollLeft(0, 7);
    delay(2000);
    display->stopScroll();
}

void loop() {
    unsigned long currentTime = millis();
    
    // Mode transition
    if (currentTime - lastModeChange >= MODE_DURATION) {
        lastModeChange = currentTime;
        currentMode = (DemoMode)((currentMode + 1) % MODE_COUNT);
        Serial.println();
    }
    
    // Execute current demo
    switch (currentMode) {
        case MODE_PIXELS:
            demoPixels();
            break;
        case MODE_LINES:
            demoLines();
            break;
        case MODE_RECTANGLES:
            demoRectangles();
            break;
        case MODE_CIRCLES:
            demoCircles();
            break;
        case MODE_TEXT:
            demoText();
            break;
        case MODE_NOKIA_ICONS:
            demoNokiaIcons();
            break;
        case MODE_VERTICAL_SCROLL:
            demoVerticalScroll();
            lastModeChange = millis(); // Reset after animated demo
            break;
        case MODE_HORIZONTAL_SCROLL:
            demoHorizontalScroll();
            lastModeChange = millis();
            break;
        case MODE_HARDWARE_SCROLL:
            demoHardwareScroll();
            lastModeChange = millis();
            break;
    }
    
    delay(50);
}
