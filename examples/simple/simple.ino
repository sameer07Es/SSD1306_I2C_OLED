#include <Arduino.h>
#include <Wire.h>

#include "../arduino_i2c.hpp"
#include "../ssd1306_transport.hpp"
#include "../ssd1306_core.hpp"
#include "../ssd1306_buffer.hpp"
#include "../ssd1306_display.hpp"

#define SDA_PIN 21
#define SCL_PIN 22

// Stack-allocated objects (no heap)
SSD1306_Buffer buffer;

// Pointers for objects that need to be constructed after Wire.begin()
ArduinoI2C* i2c = nullptr;
SSD1306_Transport* transport = nullptr;
SSD1306_Core* core = nullptr;
SSD1306_Display* display = nullptr;

void setup() {
    Serial.begin(115200);
    Serial.println("SSD1306 Simple Example");
    
    // ===== APPLICATION LAYER I²C CONFIGURATION =====
    // Wire configuration MUST be done here, not in library
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(400000);  // 400 kHz - configured by application
    Serial.println("I2C initialized at 400 kHz");
    
    // ===== DRIVER INITIALIZATION =====
    // Driver assumes I²C is already configured
    i2c = new ArduinoI2C(Wire);
    transport = new SSD1306_Transport(*i2c, 0x3C);
    core = new SSD1306_Core(*transport);
    display = new SSD1306_Display(*core, *transport, buffer);
    
    // Initialize display (sends initialization sequence)
    display->begin();
    display->setBrightness(128);
    Serial.println("Display initialized");
    
    // Draw a simple welcome screen
    buffer.clear();
    buffer.drawString(20, 10, "Hello", true);
    buffer.drawString(20, 20, "SSD1306!", true);
    buffer.drawRect(15, 5, 90, 30, true);
    display->update();
    
    Serial.println("Setup complete");
}

void loop() {
    // Your application code here
    delay(100);
}
