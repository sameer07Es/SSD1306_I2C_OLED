#include "ssd1306_buffer.hpp"
#include <cmath>

namespace {
constexpr uint8_t NOKIA_SIGNAL[8] = {
    0b00000001,
    0b00000011,
    0b00000111,
    0b00001111,
    0b00011111,
    0b00111111,
    0b01111111,
    0b11111111
};

constexpr uint8_t NOKIA_BATTERY[8] = {
    0b00111110,
    0b01111111,
    0b11000001,
    0b11011101,
    0b11011101,
    0b11000001,
    0b01111111,
    0b00111110
};

constexpr uint8_t NOKIA_MESSAGE[8] = {
    0b00111100,
    0b01000010,
    0b10000001,
    0b10011001,
    0b10100101,
    0b11000011,
    0b01000010,
    0b00111100
};

constexpr uint8_t NOKIA_PHONE[8] = {
    0b00000000,
    0b00110011,
    0b01100110,
    0b11001100,
    0b10011000,
    0b00110001,
    0b01100011,
    0b00000000
};

constexpr uint8_t NOKIA_HEART[8] = {
    0b00000000,
    0b01100110,
    0b11111111,
    0b11111111,
    0b11111111,
    0b01111110,
    0b00111100,
    0b00011000
};

constexpr uint8_t NOKIA_BELL[8] = {
    0b00011000,
    0b00111100,
    0b00111100,
    0b00111100,
    0b01111110,
    0b00011000,
    0b00000000,
    0b00011000
};

constexpr uint8_t NOKIA_CLOCK[8] = {
    0b00111100,
    0b01000010,
    0b10011001,
    0b10100001,
    0b10100001,
    0b10011101,
    0b01000010,
    0b00111100
};

constexpr uint8_t NOKIA_PILL[8] = {
    0b00011110,
    0b00111111,
    0b01111011,
    0b01110001,
    0b10001110,
    0b11011110,
    0b11111100,
    0b01111000
};

constexpr uint8_t NOKIA_CHECK[8] = {
    0b00000000,
    0b00000001,
    0b00000011,
    0b10000110,
    0b11001100,
    0b01111000,
    0b00110000,
    0b00000000
};

constexpr uint8_t NOKIA_ALERT[8] = {
    0b00011000,
    0b00111100,
    0b00111100,
    0b00111100,
    0b00111100,
    0b00011000,
    0b00000000,
    0b00011000
};

constexpr uint8_t NOKIA_HOME[8] = {
    0b00011000,
    0b00111100,
    0b01111110,
    0b11011011,
    0b11000011,
    0b11000011,
    0b11111111,
    0b00000000
};

constexpr uint8_t NOKIA_SETTINGS[8] = {
    0b00111100,
    0b01011010,
    0b10100101,
    0b10100101,
    0b10100101,
    0b10100101,
    0b01011010,
    0b00111100
};

constexpr uint8_t NOKIA_WIFI[8] = {
    0b00000000,
    0b00111100,
    0b01100110,
    0b00000000,
    0b00011000,
    0b00100100,
    0b00000000,
    0b00011000
};

constexpr uint8_t NOKIA_DOCTOR[8] = {
    0b00111100,
    0b01000010,
    0b10100101,
    0b10011001,
    0b10111101,
    0b01000010,
    0b00100100,
    0b01100110
};

constexpr uint8_t NOKIA_CALENDAR[8] = {
    0b01111110,
    0b01000010,
    0b01111110,
    0b01011010,
    0b01011010,
    0b01000010,
    0b01111110,
    0b00000000
};

constexpr uint8_t NOKIA_WATER[8] = {
    0b00011000,
    0b00111100,
    0b00111100,
    0b01111110,
    0b01111110,
    0b01111110,
    0b00111100,
    0b00011000
};

constexpr uint8_t NOKIA_LOCK[8] = {
    0b00111100,
    0b01100110,
    0b01100000,
    0b11111110,
    0b11011010,
    0b11011010,
    0b11111110,
    0b00000000
};

constexpr uint8_t NOKIA_UNLOCK[8] = {
    0b00011110,
    0b00110011,
    0b00000011,
    0b01111111,
    0b01101101,
    0b01101101,
    0b01111111,
    0b00000000
};

constexpr uint8_t NOKIA_THERMOMETER[8] = {
    0b00011000,
    0b00111100,
    0b00100100,
    0b00100100,
    0b00100100,
    0b00111100,
    0b01111110,
    0b00111100
};

constexpr uint8_t NOKIA_BLUETOOTH[8] = {
    0b00011000,
    0b00110000,
    0b01111100,
    0b00110110,
    0b00110110,
    0b01111100,
    0b00110000,
    0b00011000
};

constexpr uint8_t NOKIA_STETHOSCOPE[8] = {
    0b01100110,
    0b01100110,
    0b00111100,
    0b00011000,
    0b00011000,
    0b00111100,
    0b01100110,
    0b00100100
};

constexpr uint8_t NOKIA_SYRINGE[8] = {
    0b00000010,
    0b00000110,
    0b01111100,
    0b11111110,
    0b01111100,
    0b00110000,
    0b00010000,
    0b00001000
};

constexpr uint8_t NOKIA_MAIL[8] = {
    0b00000000,
    0b01111110,
    0b01000010,
    0b01100110,
    0b01011010,
    0b01000010,
    0b01111110,
    0b00000000
};

constexpr uint8_t NOKIA_STAR[8] = {
    0b00011000,
    0b10011001,
    0b01011010,
    0b00111100,
    0b00111100,
    0b01011010,
    0b10011001,
    0b00011000
};

constexpr uint8_t NOKIA_POWER[8] = {
    0b00011000,
    0b00011000,
    0b00011000,
    0b01000010,
    0b10000001,
    0b10000001,
    0b01000010,
    0b00111100
};

constexpr uint8_t NOKIA_USB[8] = {
    0b00011000,
    0b00011000,
    0b00111100,
    0b01111110,
    0b00011000,
    0b00111100,
    0b01011010,
    0b10000001
};

constexpr uint8_t NOKIA_LOCATION[8] = {
    0b00011000,
    0b00111100,
    0b01111110,
    0b01111110,
    0b00111100,
    0b00011000,
    0b00011000,
    0b00010000
};

constexpr uint8_t NOKIA_LIGHT[8] = {
    0b00011000,
    0b00111100,
    0b00111100,
    0b00111100,
    0b00111100,
    0b00011000,
    0b00111100,
    0b00011000
};

constexpr uint8_t NOKIA_OHM[8] = {
    0b00111100,
    0b01000010,
    0b10000001,
    0b10000001,
    0b10000001,
    0b01011010,
    0b11111111,
    0b00000000
};

constexpr uint8_t NOKIA_PI[8] = {
    0b11111111,
    0b00100100,
    0b00100100,
    0b00100100,
    0b00100100,
    0b00100100,
    0b00111100,
    0b00000000
};

constexpr uint8_t NOKIA_SIGMA[8] = {
    0b01111110,
    0b01100000,
    0b00110000,
    0b00011000,
    0b00110000,
    0b01100000,
    0b01111110,
    0b00000000
};

constexpr uint8_t NOKIA_INFINITY[8] = {
    0b00000000,
    0b01100110,
    0b10011001,
    0b10011001,
    0b01100110,
    0b10011001,
    0b10011001,
    0b01100110
};
}

// Bresenham's line algorithm
void SSD1306_Buffer::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color) {
    bool steep = abs(y1 - y0) > abs(x1 - x0);
    
    if (steep) {
        swap(x0, y0);
        swap(x1, y1);
    }
    
    if (x0 > x1) {
        swap(x0, x1);
        swap(y0, y1);
    }
    
    int16_t dx = x1 - x0;
    int16_t dy = abs(y1 - y0);
    int16_t err = dx / 2;
    int16_t ystep = (y0 < y1) ? 1 : -1;
    
    for (; x0 <= x1; x0++) {
        if (steep) {
            setPixel(y0, x0, color);
        } else {
            setPixel(x0, y0, color);
        }
        err -= dy;
        if (err < 0) {
            y0 += ystep;
            err += dx;
        }
    }
}

void SSD1306_Buffer::drawRect(int16_t x, int16_t y, uint8_t w, uint8_t h, bool color) {
    drawLine(x, y, x + w - 1, y, color);         // Top
    drawLine(x, y + h - 1, x + w - 1, y + h - 1, color); // Bottom
    drawLine(x, y, x, y + h - 1, color);         // Left
    drawLine(x + w - 1, y, x + w - 1, y + h - 1, color); // Right
}

void SSD1306_Buffer::fillRect(int16_t x, int16_t y, uint8_t w, uint8_t h, bool color) {
    for (int16_t i = x; i < x + w; i++) {
        for (int16_t j = y; j < y + h; j++) {
            setPixel(i, j, color);
        }
    }
}

// Midpoint circle algorithm
void SSD1306_Buffer::drawCircle(int16_t x0, int16_t y0, uint8_t r, bool color) {
    int16_t x = r;
    int16_t y = 0;
    int16_t err = 0;
    
    while (x >= y) {
        setPixel(x0 + x, y0 + y, color);
        setPixel(x0 + y, y0 + x, color);
        setPixel(x0 - y, y0 + x, color);
        setPixel(x0 - x, y0 + y, color);
        setPixel(x0 - x, y0 - y, color);
        setPixel(x0 - y, y0 - x, color);
        setPixel(x0 + y, y0 - x, color);
        setPixel(x0 + x, y0 - y, color);
        
        if (err <= 0) {
            y += 1;
            err += 2 * y + 1;
        }
        if (err > 0) {
            x -= 1;
            err -= 2 * x + 1;
        }
    }
}

void SSD1306_Buffer::fillCircle(int16_t x0, int16_t y0, uint8_t r, bool color) {
    int16_t x = r;
    int16_t y = 0;
    int16_t err = 0;
    
    while (x >= y) {
        drawLine(x0 - x, y0 + y, x0 + x, y0 + y, color);
        drawLine(x0 - y, y0 + x, x0 + y, y0 + x, color);
        drawLine(x0 - x, y0 - y, x0 + x, y0 - y, color);
        drawLine(x0 - y, y0 - x, x0 + y, y0 - x, color);
        
        if (err <= 0) {
            y += 1;
            err += 2 * y + 1;
        }
        if (err > 0) {
            x -= 1;
            err -= 2 * x + 1;
        }
    }
}

// Simple 5x8 font character rendering
void SSD1306_Buffer::drawChar(int16_t x, int16_t y, char c, bool color) {
    // Basic ASCII font (5x8 pixels)
    static const uint8_t font5x8[][5] = {
        // Space (32)
        {0x00, 0x00, 0x00, 0x00, 0x00},
        // ! (33)
        {0x00, 0x00, 0x5F, 0x00, 0x00},
        // " (34)
        {0x00, 0x07, 0x00, 0x07, 0x00},
        // # (35)
        {0x14, 0x7F, 0x14, 0x7F, 0x14},
        // $ (36)
        {0x24, 0x2A, 0x7F, 0x2A, 0x12},
        // % (37)
        {0x23, 0x13, 0x08, 0x64, 0x62},
        // & (38)
        {0x36, 0x49, 0x55, 0x22, 0x50},
        // ' (39)
        {0x00, 0x05, 0x03, 0x00, 0x00},
        // ( (40)
        {0x00, 0x1C, 0x22, 0x41, 0x00},
        // ) (41)
        {0x00, 0x41, 0x22, 0x1C, 0x00},
        // * (42)
        {0x14, 0x08, 0x3E, 0x08, 0x14},
        // + (43)
        {0x08, 0x08, 0x3E, 0x08, 0x08},
        // , (44)
        {0x00, 0x50, 0x30, 0x00, 0x00},
        // - (45)
        {0x08, 0x08, 0x08, 0x08, 0x08},
        // . (46)
        {0x00, 0x60, 0x60, 0x00, 0x00},
        // / (47)
        {0x20, 0x10, 0x08, 0x04, 0x02},
        // 0-9 (48-57)
        {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
        {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
        {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
        {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
        {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
        {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
        {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
        {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
        {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
        {0x06, 0x49, 0x49, 0x29, 0x1E}, // 9
        // : ; < = > ? @ (58-64)
        {0x00, 0x36, 0x36, 0x00, 0x00}, // :
        {0x00, 0x56, 0x36, 0x00, 0x00}, // ;
        {0x08, 0x14, 0x22, 0x41, 0x00}, // <
        {0x14, 0x14, 0x14, 0x14, 0x14}, // =
        {0x00, 0x41, 0x22, 0x14, 0x08}, // >
        {0x02, 0x01, 0x51, 0x09, 0x06}, // ?
        {0x32, 0x49, 0x79, 0x41, 0x3E}, // @
        // A-Z (65-90)
        {0x7E, 0x11, 0x11, 0x11, 0x7E}, // A
        {0x7F, 0x49, 0x49, 0x49, 0x36}, // B
        {0x3E, 0x41, 0x41, 0x41, 0x22}, // C
        {0x7F, 0x41, 0x41, 0x22, 0x1C}, // D
        {0x7F, 0x49, 0x49, 0x49, 0x41}, // E
        {0x7F, 0x09, 0x09, 0x09, 0x01}, // F
        {0x3E, 0x41, 0x49, 0x49, 0x7A}, // G
        {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
        {0x00, 0x41, 0x7F, 0x41, 0x00}, // I
        {0x20, 0x40, 0x41, 0x3F, 0x01}, // J
        {0x7F, 0x08, 0x14, 0x22, 0x41}, // K
        {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
        {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // M
        {0x7F, 0x04, 0x08, 0x10, 0x7F}, // N
        {0x3E, 0x41, 0x41, 0x41, 0x3E}, // O
        {0x7F, 0x09, 0x09, 0x09, 0x06}, // P
        {0x3E, 0x41, 0x51, 0x21, 0x5E}, // Q
        {0x7F, 0x09, 0x19, 0x29, 0x46}, // R
        {0x46, 0x49, 0x49, 0x49, 0x31}, // S
        {0x01, 0x01, 0x7F, 0x01, 0x01}, // T
        {0x3F, 0x40, 0x40, 0x40, 0x3F}, // U
        {0x1F, 0x20, 0x40, 0x20, 0x1F}, // V
        {0x3F, 0x40, 0x38, 0x40, 0x3F}, // W
        {0x63, 0x14, 0x08, 0x14, 0x63}, // X
        {0x07, 0x08, 0x70, 0x08, 0x07}, // Y
        {0x61, 0x51, 0x49, 0x45, 0x43}, // Z
    };
    
    if (c < 32 || c > 90) return;
    
    const uint8_t* glyph = font5x8[c - 32];
    for (uint8_t i = 0; i < 5; i++) {
        uint8_t line = glyph[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (line & (1 << j)) {
                setPixel(x + i, y + j, color);
            }
        }
    }
}

void SSD1306_Buffer::drawString(int16_t x, int16_t y, const char* str, bool color) {
    int16_t cursorX = x;
    while (*str) {
        drawChar(cursorX, y, *str, color);
        cursorX += 6; // 5 pixels + 1 pixel spacing
        str++;
    }
}

void SSD1306_Buffer::drawBitmap8x8(int16_t x, int16_t y, const uint8_t bitmap[8], bool color) {
    for (uint8_t row = 0; row < 8; row++) {
        for (uint8_t col = 0; col < 8; col++) {
            if (bitmap[row] & (0x80 >> col)) {
                setPixel(x + col, y + row, color);
            }
        }
    }
}

void SSD1306_Buffer::drawNokiaIcon(int16_t x, int16_t y, NokiaIcon icon, bool color) {
    switch (icon) {
        case ICON_SIGNAL:
            drawBitmap8x8(x, y, NOKIA_SIGNAL, color);
            break;
        case ICON_BATTERY:
            drawBitmap8x8(x, y, NOKIA_BATTERY, color);
            break;
        case ICON_MESSAGE:
            drawBitmap8x8(x, y, NOKIA_MESSAGE, color);
            break;
        case ICON_PHONE:
            drawBitmap8x8(x, y, NOKIA_PHONE, color);
            break;
        case ICON_HEART:
            drawBitmap8x8(x, y, NOKIA_HEART, color);
            break;
        case ICON_BELL:
            drawBitmap8x8(x, y, NOKIA_BELL, color);
            break;
        case ICON_CLOCK:
            drawBitmap8x8(x, y, NOKIA_CLOCK, color);
            break;
        case ICON_PILL:
            drawBitmap8x8(x, y, NOKIA_PILL, color);
            break;
        case ICON_CHECK:
            drawBitmap8x8(x, y, NOKIA_CHECK, color);
            break;
        case ICON_ALERT:
            drawBitmap8x8(x, y, NOKIA_ALERT, color);
            break;
        case ICON_HOME:
            drawBitmap8x8(x, y, NOKIA_HOME, color);
            break;
        case ICON_SETTINGS:
            drawBitmap8x8(x, y, NOKIA_SETTINGS, color);
            break;
        case ICON_WIFI:
            drawBitmap8x8(x, y, NOKIA_WIFI, color);
            break;
        case ICON_DOCTOR:
            drawBitmap8x8(x, y, NOKIA_DOCTOR, color);
            break;
        case ICON_CALENDAR:
            drawBitmap8x8(x, y, NOKIA_CALENDAR, color);
            break;
        case ICON_WATER:
            drawBitmap8x8(x, y, NOKIA_WATER, color);
            break;
        case ICON_LOCK:
            drawBitmap8x8(x, y, NOKIA_LOCK, color);
            break;
        case ICON_UNLOCK:
            drawBitmap8x8(x, y, NOKIA_UNLOCK, color);
            break;
        case ICON_THERMOMETER:
            drawBitmap8x8(x, y, NOKIA_THERMOMETER, color);
            break;
        case ICON_BLUETOOTH:
            drawBitmap8x8(x, y, NOKIA_BLUETOOTH, color);
            break;
        case ICON_STETHOSCOPE:
            drawBitmap8x8(x, y, NOKIA_STETHOSCOPE, color);
            break;
        case ICON_SYRINGE:
            drawBitmap8x8(x, y, NOKIA_SYRINGE, color);
            break;
        case ICON_MAIL:
            drawBitmap8x8(x, y, NOKIA_MAIL, color);
            break;
        case ICON_STAR:
            drawBitmap8x8(x, y, NOKIA_STAR, color);
            break;
        case ICON_POWER:
            drawBitmap8x8(x, y, NOKIA_POWER, color);
            break;
        case ICON_USB:
            drawBitmap8x8(x, y, NOKIA_USB, color);
            break;
        case ICON_LOCATION:
            drawBitmap8x8(x, y, NOKIA_LOCATION, color);
            break;
        case ICON_LIGHT:
            drawBitmap8x8(x, y, NOKIA_LIGHT, color);
            break;
        case ICON_OHM:
            drawBitmap8x8(x, y, NOKIA_OHM, color);
            break;
        case ICON_PI:
            drawBitmap8x8(x, y, NOKIA_PI, color);
            break;
        case ICON_SIGMA:
            drawBitmap8x8(x, y, NOKIA_SIGMA, color);
            break;
        case ICON_INFINITY:
            drawBitmap8x8(x, y, NOKIA_INFINITY, color);
            break;
    }
}
