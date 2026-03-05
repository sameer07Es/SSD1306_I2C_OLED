#include <Arduino.h>
#include <Wire.h>
#include <SSD1306_I2C_OLED.h>

#define SDA_PIN 21
#define SCL_PIN 22

SSD1306_Buffer buffer;
ArduinoI2C* i2c = nullptr;
SSD1306_Transport* transport = nullptr;
SSD1306_Core* core = nullptr;
SSD1306_Display* display = nullptr;

uint8_t selected = 0;
unsigned long lastFrame = 0;

void drawHeader() {
    buffer.drawString(2, 2, "SMART MED DASH", true);
    buffer.drawLine(0, 10, 127, 10, true);

    buffer.drawNokiaIcon(104, 1, SSD1306_Buffer::ICON_WIFI);
    buffer.drawNokiaIcon(114, 1, SSD1306_Buffer::ICON_BATTERY);
}

void drawCard(int x, int y, const char* title, const char* value, SSD1306_Buffer::NokiaIcon icon, bool active) {
    buffer.drawRect(x, y, 60, 24, true);
    if (active) {
        buffer.fillRect(x + 1, y + 1, 58, 22, true);
        buffer.drawNokiaIcon(x + 3, y + 8, icon, false);
        buffer.drawString(x + 14, y + 4, title, false);
        buffer.drawString(x + 14, y + 14, value, false);
    } else {
        buffer.drawNokiaIcon(x + 3, y + 8, icon, true);
        buffer.drawString(x + 14, y + 4, title, true);
        buffer.drawString(x + 14, y + 14, value, true);
    }
}

void drawFooter() {
    buffer.drawLine(0, 56, 127, 56, true);
    buffer.drawString(6, 58, "AUTO UI DEMO MODE", true);
}

void renderDashboard() {
    buffer.clear();
    drawHeader();

    drawCard(2, 15, "NEXT", "08:00", SSD1306_Buffer::ICON_CLOCK, selected == 0);
    drawCard(66, 15, "MED", "3 DUE", SSD1306_Buffer::ICON_PILL, selected == 1);
    drawCard(2, 41, "TAKEN", "1/4", SSD1306_Buffer::ICON_CHECK, selected == 2);
    drawCard(66, 41, "ALERT", "ON", SSD1306_Buffer::ICON_BELL, selected == 3);

    drawFooter();
    display->update();
}

void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(500000);

    i2c = new ArduinoI2C(Wire);
    transport = new SSD1306_Transport(*i2c, 0x3C);
    core = new SSD1306_Core(*transport);
    display = new SSD1306_Display(*core, *transport, buffer);

    display->begin();
    display->setBrightness(170);
    renderDashboard();
}

void loop() {
    unsigned long now = millis();
    if (now - lastFrame >= 1000) {
        lastFrame = now;
        selected = (selected + 1) % 4;
        renderDashboard();
    }
}
