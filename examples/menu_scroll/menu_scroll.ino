#include <Arduino.h>
#include <Wire.h>

#include "../arduino_i2c.hpp"
#include "../ssd1306_transport.hpp"
#include "../ssd1306_core.hpp"
#include "../ssd1306_buffer.hpp"
#include "../ssd1306_display.hpp"

#define SDA_PIN 21
#define SCL_PIN 22
#define BUTTON_UP 23
#define BUTTON_DOWN 19

// Stack-allocated buffer
SSD1306_Buffer buffer;

// Pointers for driver objects
ArduinoI2C* i2c = nullptr;
SSD1306_Transport* transport = nullptr;
SSD1306_Core* core = nullptr;
SSD1306_Display* display = nullptr;

// Menu configuration
const int MENU_ITEMS = 12;
const int ITEM_HEIGHT = 10;
const int VISIBLE_ITEMS = 6;
int selectedItem = 0;
int scrollOffset = 0;

const char* menuItems[] = {
    "Settings",
    "Network",
    "Bluetooth",
    "Display",
    "Sound",
    "Battery",
    "About",
    "System",
    "Security",
    "Updates",
    "Storage",
    "Help"
};

void setup() {
    Serial.begin(115200);
    Serial.println("\n=== SSD1306 Menu Scroll Demo ===");
    Serial.println("Demonstrates vertical scrolling for UI");
    
    // Configure buttons
    pinMode(BUTTON_UP, INPUT_PULLUP);
    pinMode(BUTTON_DOWN, INPUT_PULLUP);
    
    // ===== APPLICATION LAYER I²C CONFIGURATION =====
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(400000);
    Serial.println("I2C: 400 kHz");
    
    // ===== DRIVER INITIALIZATION =====
    i2c = new ArduinoI2C(Wire);
    transport = new SSD1306_Transport(*i2c, 0x3C);
    core = new SSD1306_Core(*transport);
    display = new SSD1306_Display(*core, *transport, buffer);
    
    display->begin();
    display->setBrightness(128);
    
    Serial.println("Display initialized");
    
    // Draw initial menu
    drawMenu();
}

void drawMenu() {
    buffer.clear();
    
    // Draw title bar
    buffer.fillRect(0, 0, 128, 9, true);
    buffer.drawString(5, 1, "MENU", false);  // Inverted text
    
    // Draw menu items (extending beyond visible area)
    for (int i = 0; i < MENU_ITEMS; i++) {
        int yPos = 10 + (i * ITEM_HEIGHT);
        
        // Highlight selected item
        if (i == selectedItem) {
            buffer.fillRect(0, yPos, 128, ITEM_HEIGHT, true);
            buffer.drawString(5, yPos + 1, menuItems[i], false);  // Inverted
            buffer.drawString(115, yPos + 1, ">", false);
        } else {
            buffer.drawString(5, yPos + 1, menuItems[i], true);
        }
        
        // Draw separator
        if (i < MENU_ITEMS - 1) {
            buffer.drawLine(0, yPos + ITEM_HEIGHT - 1, 127, yPos + ITEM_HEIGHT - 1, true);
        }
    }
    
    display->update();
}

void updateScroll() {
    // Calculate target scroll offset to keep selected item visible
    int targetOffset = 0;
    
    // If selected item is below visible area, scroll down
    if (selectedItem >= VISIBLE_ITEMS) {
        targetOffset = (selectedItem - VISIBLE_ITEMS + 1) * ITEM_HEIGHT;
    }
    
    // Clamp to valid range (0-63 for SSD1306)
    if (targetOffset > 63) targetOffset = 63;
    
    // Animate scroll if offset changed
    if (targetOffset != scrollOffset) {
        Serial.print("Scrolling to offset: ");
        Serial.println(targetOffset);
        
        // Smooth hardware scroll animation
        display->animateToOffset(targetOffset, 10);
        scrollOffset = targetOffset;
    }
}

void loop() {
    static unsigned long lastButtonCheck = 0;
    static bool buttonUpPressed = false;
    static bool buttonDownPressed = false;
    
    unsigned long currentTime = millis();
    
    // Debounced button reading (every 50ms)
    if (currentTime - lastButtonCheck >= 50) {
        lastButtonCheck = currentTime;
        
        // Read button states
        bool upState = (digitalRead(BUTTON_UP) == LOW);
        bool downState = (digitalRead(BUTTON_DOWN) == LOW);
        
        // Up button pressed (move selection up)
        if (upState && !buttonUpPressed) {
            buttonUpPressed = true;
            
            if (selectedItem > 0) {
                selectedItem--;
                Serial.print("Selected: ");
                Serial.println(menuItems[selectedItem]);
                
                drawMenu();
                updateScroll();
            }
        } else if (!upState) {
            buttonUpPressed = false;
        }
        
        // Down button pressed (move selection down)
        if (downState && !buttonDownPressed) {
            buttonDownPressed = true;
            
            if (selectedItem < MENU_ITEMS - 1) {
                selectedItem++;
                Serial.print("Selected: ");
                Serial.println(menuItems[selectedItem]);
                
                drawMenu();
                updateScroll();
            }
        } else if (!downState) {
            buttonDownPressed = false;
        }
    }
}
