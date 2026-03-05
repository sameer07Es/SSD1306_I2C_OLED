#pragma once
#include <cstdint>
#include <cstring>

class SSD1306_Buffer {
public:
    enum NokiaIcon : uint8_t {
        ICON_SIGNAL,
        ICON_BATTERY,
        ICON_MESSAGE,
        ICON_PHONE,
        ICON_HEART,
        ICON_BELL,
        ICON_CLOCK,
        ICON_PILL,
        ICON_CHECK,
        ICON_ALERT,
        ICON_HOME,
        ICON_SETTINGS,
        ICON_WIFI,
        ICON_DOCTOR,
        ICON_CALENDAR,
        ICON_WATER,
        ICON_LOCK,
        ICON_UNLOCK,
        ICON_THERMOMETER,
        ICON_BLUETOOTH,
        ICON_STETHOSCOPE,
        ICON_SYRINGE,
        ICON_MAIL,
        ICON_STAR,
        ICON_POWER,
        ICON_USB,
        ICON_LOCATION,
        ICON_LIGHT,
        ICON_OHM,
        ICON_PI,
        ICON_SIGMA,
        ICON_INFINITY
    };

    static constexpr uint8_t WIDTH = 128;
    static constexpr uint8_t HEIGHT = 64;
    static constexpr uint16_t BUFFER_SIZE = WIDTH * HEIGHT / 8;

    void clear() { std::memset(buffer, 0, sizeof(buffer)); }
    void fill() { std::memset(buffer, 0xFF, sizeof(buffer)); }

    void setPixel(uint8_t x, uint8_t y, bool color) {
        if (x >= WIDTH || y >= HEIGHT) return;
        uint16_t index = x + (y / 8) * WIDTH;
        uint8_t bit = y % 8;
        if (color) buffer[index] |= (1 << bit);
        else buffer[index] &= ~(1 << bit);
    }

    bool getPixel(uint8_t x, uint8_t y) const {
        if (x >= WIDTH || y >= HEIGHT) return false;
        uint16_t index = x + (y / 8) * WIDTH;
        uint8_t bit = y % 8;
        return (buffer[index] & (1 << bit)) != 0;
    }

    // Drawing primitives
    void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color);
    void drawRect(int16_t x, int16_t y, uint8_t w, uint8_t h, bool color);
    void fillRect(int16_t x, int16_t y, uint8_t w, uint8_t h, bool color);
    void drawCircle(int16_t x0, int16_t y0, uint8_t r, bool color);
    void fillCircle(int16_t x0, int16_t y0, uint8_t r, bool color);
    
    // Text rendering
    void drawChar(int16_t x, int16_t y, char c, bool color);
    void drawString(int16_t x, int16_t y, const char* str, bool color);

    // Bitmap & icon rendering
    void drawBitmap8x8(int16_t x, int16_t y, const uint8_t bitmap[8], bool color = true);
    void drawNokiaIcon(int16_t x, int16_t y, NokiaIcon icon, bool color = true);

    const uint8_t* data() const { return buffer; }

private:
    uint8_t buffer[1024] = {0};
    
    void swap(int16_t& a, int16_t& b) {
        int16_t t = a;
        a = b;
        b = t;
    }
};
