# SSD1306 I²C Driver + Graphics Library (C++)

A production-quality, modular SSD1306 OLED driver with strict architectural separation and full graphics support.

## Architecture Compliance

✅ **I²C Clock Ownership Rule**: Library never manipulates Wire.begin() or Wire.setClock()  
✅ **Strict Layer Separation**: I²C HAL → Transport → Core → Buffer → Display  
✅ **No Global Variables**: All state is per-instance  
✅ **No Heap Allocation**: Stack-based design  
✅ **Platform Abstraction**: Easy porting via II2C interface  
✅ **RTOS Compatible**: No hidden state  
✅ **Multi-Display Support**: Multiple instances work independently  

📖 **See [ARCHITECTURE.md](ARCHITECTURE.md) for complete design documentation.**

---

## Features

### Core Functionality
- ✅ I2C communication via abstract interface
- ✅ Hardware abstraction for easy porting
- ✅ Efficient buffer management
- ✅ Full display control (on/off, brightness, invert, etc.)

### Graphics Primitives
- **Pixel Operations**: Set/get individual pixels
- **Lines**: Bresenham's line drawing algorithm
- **Rectangles**: Outlined and filled rectangles
- **Circles**: Outlined and filled circles
- **Text Rendering**: Full ASCII character set (5x8 font)

### Display Control
- **Power Management**: Display on/off
- **Brightness Control**: Adjustable contrast (0-255)
- **Display Inversion**: Normal/inverted modes
- **Vertical Scrolling**: Adjustable display offset
- **Hardware Scrolling**: Left/right/diagonal scrolling

## Architecture

```
┌─────────────────────┐
│  SSD1306_Display    │  High-level API
├─────────────────────┤
│  SSD1306_Buffer     │  Frame buffer with graphics
├─────────────────────┤
│  SSD1306_Core       │  Low-level commands
├─────────────────────┤
│  SSD1306_Transport  │  I2C communication
├─────────────────────┤
│  ArduinoI2C         │  Platform-specific I2C
└─────────────────────┘
```

## File Structure

```
ssd1306_full_driver/
├── src/
│   ├── SSD1306_I2C_OLED.h   # Main library include
│   ├── arduino_i2c.hpp      # Arduino I2C implementation
│   ├── i2c_interface.hpp    # I2C interface abstraction
│   ├── ssd1306_types.hpp    # Type definitions
│   ├── ssd1306_transport.hpp/cpp
│   ├── ssd1306_core.hpp/cpp
│   ├── ssd1306_buffer.hpp/cpp
│   ├── ssd1306_display.hpp/cpp
│   └── fonts/
│       ├── font.hpp
│       └── font5x8.hpp
└── examples/
    ├── simple/simple.ino
    ├── main/main.ino
    ├── menu_scroll/menu_scroll.ino
    ├── medicine_reminder_ui/medicine_reminder_ui.ino
    ├── ui_icon_gallery/ui_icon_gallery.ino
    └── ui_dashboard_basic/ui_dashboard_basic.ino
```

## Quick Start

### Basic Example

```cpp
#include <Arduino.h>
#include <Wire.h>
#include <SSD1306_I2C_OLED.h>

#define SDA_PIN 21
#define SCL_PIN 22

// Stack-allocated buffer
SSD1306_Buffer buffer;

// Driver objects
ArduinoI2C* i2c;
SSD1306_Transport* transport;
SSD1306_Core* core;
SSD1306_Display* display;

void setup() {
    // CRITICAL: I²C configuration belongs to APPLICATION LAYER
    // Library NEVER manipulates Wire.begin() or Wire.setClock()
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(400000);  // Application decides I²C speed
    
    // Driver assumes I²C is already configured
    i2c = new ArduinoI2C(Wire);
    transport = new SSD1306_Transport(*i2c, 0x3C);
    core = new SSD1306_Core(*transport);
    display = new SSD1306_Display(*core, *transport, buffer);
    
    display->begin();  // Only sends display initialization commands
    
    buffer.clear();
    buffer.drawString(20, 20, "Hello!", true);
    display->update();
}

void loop() {
    // Your code here
}
```

## API Reference

### SSD1306_Display

#### Basic Operations

- `void begin()` - Initialize the display
- `void update()` - Update display from buffer
- `void clearDisplay()` - Clear buffer and update display

#### Display Control

- `void setBrightness(uint8_t value)` - Set brightness (0-255)
- `void displayOn()` - Turn display on
- `void displayOff()` - Turn display off
- `void invertDisplay(bool invert)` - Invert display colors

#### Vertical Scrolling (Hardware-Based, Efficient)

- `void setVerticalOffset(uint8_t offset)` - Set vertical scroll offset (0-63)
- `void animateToOffset(uint8_t target, uint16_t delayMs)` - Smooth scroll animation
- `void scrollBy(int16_t deltaY)` - Scroll by relative amount
- `uint8_t getVerticalOffset()` - Get current vertical offset

**Note**: Uses Display Start Line register. Extremely efficient - single I²C command.

#### Horizontal Scrolling (Software-Based)

- `void setHorizontalOffset(int16_t offset)` - Set horizontal scroll offset
- `void animateHorizontalTo(int16_t target, uint16_t delayMs)` - Smooth horizontal animation
- `int16_t getHorizontalOffset()` - Get current horizontal offset

**Note**: Requires buffer manipulation. ~30 FPS practical limit.

#### Hardware Auto-Scroll (Wraparound Mode)

- `void startScrollRight(uint8_t start, uint8_t stop)` - Start right scroll
- `void startScrollLeft(uint8_t start, uint8_t stop)` - Start left scroll
- `void stopScroll()` - Stop scrolling

**Note**: Uses SSD1306 built-in scrolling. Content wraps around edges.

### SSD1306_Buffer

#### Pixel Operations
- `void clear()` - Clear entire buffer
- `void fill()` - Fill entire buffer
- `void setPixel(uint8_t x, uint8_t y, bool color)` - Set pixel
- `bool getPixel(uint8_t x, uint8_t y)` - Get pixel value

#### Drawing Primitives
- `void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color)`
- `void drawRect(int16_t x, int16_t y, uint8_t w, uint8_t h, bool color)`
- `void fillRect(int16_t x, int16_t y, uint8_t w, uint8_t h, bool color)`
- `void drawCircle(int16_t x0, int16_t y0, uint8_t r, bool color)`
- `void fillCircle(int16_t x0, int16_t y0, uint8_t r, bool color)`

#### Text Rendering
- `void drawChar(int16_t x, int16_t y, char c, bool color)` - Draw single character
- `void drawString(int16_t x, int16_t y, const char* str, bool color)` - Draw string

#### UI Icon Rendering
- `void drawNokiaIcon(int16_t x, int16_t y, NokiaIcon icon, bool color=true)`
- Built-in icons: `ICON_SIGNAL`, `ICON_BATTERY`, `ICON_MESSAGE`, `ICON_PHONE`, `ICON_HEART`, `ICON_BELL`, `ICON_CLOCK`, `ICON_PILL`, `ICON_CHECK`, `ICON_ALERT`, `ICON_HOME`, `ICON_SETTINGS`, `ICON_WIFI`, `ICON_DOCTOR`, `ICON_CALENDAR`, `ICON_WATER`, `ICON_LOCK`, `ICON_UNLOCK`, `ICON_THERMOMETER`, `ICON_BLUETOOTH`, `ICON_STETHOSCOPE`, `ICON_SYRINGE`, `ICON_MAIL`, `ICON_STAR`, `ICON_POWER`, `ICON_USB`, `ICON_LOCATION`, `ICON_LIGHT`, `ICON_OHM`, `ICON_PI`, `ICON_SIGMA`, `ICON_INFINITY`

## Examples

- `examples/simple` - minimal setup and text draw
- `examples/main` - full graphics + scrolling showcase
- `examples/menu_scroll` - button-based menu navigation
- `examples/medicine_reminder_ui` - smart medicine UI flow
- `examples/ui_icon_gallery` - animated icon gallery (bouncing icons + highlight)
- `examples/ui_dashboard_basic` - basic embedded dashboard layout

### Drawing Shapes

```cpp
buffer.clear();

// Draw rectangles
buffer.drawRect(10, 10, 40, 30, true);
buffer.fillRect(60, 10, 40, 30, true);

// Draw circles
buffer.drawCircle(30, 50, 10, true);
buffer.fillCircle(90, 50, 10, true);

display->update();
```

### Text Display

```cpp
buffer.clear();
buffer.drawString(10, 10, "Line 1", true);
buffer.drawString(10, 20, "Line 2", true);
buffer.drawString(10, 30, "Line 3", true);
display->update();
```

### Animated Graphics

```cpp
void loop() {
    static int frame = 0;
    buffer.clear();
    
    int x = 64 + 40 * cos(frame * 0.1);
    int y = 32 + 20 * sin(frame * 0.1);
    buffer.fillCircle(x, y, 5, true);
    
    display->update();
    frame++;
    delay(20);
}
```

## Hardware Requirements

- **Display**: SSD1306 128x64 OLED (I2C)
- **Microcontroller**: Arduino/ESP32 or compatible
- **I2C Address**: 0x3C (default) or 0x3D

## Connections

| Display Pin | ESP32/Arduino |
|-------------|---------------|
| VCC         | 3.3V or 5V    |
| GND         | GND           |
| SDA         | GPIO 21 (SDA) |
| SCL         | GPIO 22 (SCL) |

## Configuration

Default pins can be changed in your code:
```cpp
#define SDA_PIN 21  // Change to your SDA pin
#define SCL_PIN 22  // Change to your SCL pin
```

I2C address (0x3C or 0x3D):
```cpp
transport = new SSD1306_Transport(*i2c, 0x3C);
```

## Performance Notes

- **Buffer Size**: 1024 bytes (128x64 / 8)
- **I2C Speed**: 400kHz recommended (up to 1MHz possible)
- **Update Rate**: ~60 FPS possible with optimized code
- **Memory Usage**: ~2KB (buffer + minimal overhead)

## Porting to Other Platforms

To port to other platforms, implement the `II2C` interface:

```cpp
class MyI2C : public II2C {
public:
    bool write(uint8_t address, const uint8_t* data, size_t length) override {
        // Implement your I2C write function
        return true;
    }
};
```

## License

This driver is provided as-is for educational and commercial use.

## Credits

Developed as a modular, extensible SSD1306 driver with full graphics support.
