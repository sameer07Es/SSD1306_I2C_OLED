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

struct IconCell {
    SSD1306_Buffer::NokiaIcon icon;
    const char* label;
};

IconCell iconPages[][6] = {
    {
        {SSD1306_Buffer::ICON_SIGNAL, "SIG"},
        {SSD1306_Buffer::ICON_BATTERY, "BAT"},
        {SSD1306_Buffer::ICON_MESSAGE, "MSG"},
        {SSD1306_Buffer::ICON_PHONE, "CALL"},
        {SSD1306_Buffer::ICON_HEART, "LOVE"},
        {SSD1306_Buffer::ICON_WIFI, "WIFI"}
    },
    {
        {SSD1306_Buffer::ICON_BELL, "BELL"},
        {SSD1306_Buffer::ICON_CLOCK, "TIME"},
        {SSD1306_Buffer::ICON_PILL, "MED"},
        {SSD1306_Buffer::ICON_CHECK, "DONE"},
        {SSD1306_Buffer::ICON_ALERT, "ALRT"},
        {SSD1306_Buffer::ICON_SETTINGS, "SET"}
    },
    {
        {SSD1306_Buffer::ICON_HOME, "HOME"},
        {SSD1306_Buffer::ICON_DOCTOR, "DOC"},
        {SSD1306_Buffer::ICON_CALENDAR, "DATE"},
        {SSD1306_Buffer::ICON_WATER, "H2O"},
        {SSD1306_Buffer::ICON_LOCK, "LOCK"},
        {SSD1306_Buffer::ICON_UNLOCK, "OPEN"}
    },
    {
        {SSD1306_Buffer::ICON_THERMOMETER, "TEMP"},
        {SSD1306_Buffer::ICON_BLUETOOTH, "BT"},
        {SSD1306_Buffer::ICON_STETHOSCOPE, "CARE"},
        {SSD1306_Buffer::ICON_SYRINGE, "SHOT"},
        {SSD1306_Buffer::ICON_ALERT, "WARN"},
        {SSD1306_Buffer::ICON_CHECK, "SAFE"}
    },
    {
        {SSD1306_Buffer::ICON_MAIL, "MAIL"},
        {SSD1306_Buffer::ICON_STAR, "STAR"},
        {SSD1306_Buffer::ICON_POWER, "PWR"},
        {SSD1306_Buffer::ICON_USB, "USB"},
        {SSD1306_Buffer::ICON_LOCATION, "GPS"},
        {SSD1306_Buffer::ICON_LIGHT, "LITE"}
    },
    {
        {SSD1306_Buffer::ICON_OHM, "OHM"},
        {SSD1306_Buffer::ICON_PI, "PI"},
        {SSD1306_Buffer::ICON_SIGMA, "SUM"},
        {SSD1306_Buffer::ICON_INFINITY, "INF"},
        {SSD1306_Buffer::ICON_CLOCK, "T"},
        {SSD1306_Buffer::ICON_SETTINGS, "CFG"}
    }
};

const uint8_t totalPages = sizeof(iconPages) / sizeof(iconPages[0]);
uint8_t pageIndex = 0;
unsigned long lastPageChange = 0;
unsigned long lastFrameTick = 0;
uint8_t animFrame = 0;

void drawPage(uint8_t page, uint8_t frame) {
    buffer.clear();
    buffer.drawRect(0, 0, 128, 64, true);
    buffer.drawString(26, 2, "UI ICON GALLERY", true);
    buffer.drawLine(2, 10, 125, 10, true);

    const int startX[6] = {8, 48, 88, 8, 48, 88};
    const int startY[6] = {16, 16, 16, 40, 40, 40};
    const int8_t bounceLut[8] = {0, 1, 2, 1, 0, -1, -2, -1};
    const uint8_t activeCard = frame % 6;
    const bool blink = ((frame / 2) % 2) == 0;

    for (uint8_t i = 0; i < 6; i++) {
        int16_t cardX = startX[i] - 3;
        int16_t cardY = startY[i] - 3;
        int16_t iconY = startY[i] + bounceLut[(frame + i) & 0x07];

        if (i == activeCard && blink) {
            buffer.fillRect(cardX, cardY, 30, 20, true);
            buffer.drawRect(cardX, cardY, 30, 20, false);
            buffer.drawNokiaIcon(startX[i], iconY, iconPages[page][i].icon, false);
            buffer.drawString(startX[i] + 10, startY[i] + 1, iconPages[page][i].label, false);
        } else {
            buffer.drawRect(cardX, cardY, 30, 20, true);
            buffer.drawNokiaIcon(startX[i], iconY, iconPages[page][i].icon, true);
            buffer.drawString(startX[i] + 10, startY[i] + 1, iconPages[page][i].label, true);
        }
    }

    char footer[16];
    snprintf(footer, sizeof(footer), "PAGE %d/%d", page + 1, totalPages);
    buffer.drawString(38, 55, footer, true);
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
    display->setBrightness(180);
    drawPage(pageIndex, animFrame);
}

void loop() {
    unsigned long now = millis();
    if (now - lastFrameTick >= 120) {
        lastFrameTick = now;
        animFrame++;
        drawPage(pageIndex, animFrame);
    }

    if (now - lastPageChange >= 2800) {
        lastPageChange = now;
        pageIndex = (pageIndex + 1) % totalPages;
        drawPage(pageIndex, animFrame);
    }
}
