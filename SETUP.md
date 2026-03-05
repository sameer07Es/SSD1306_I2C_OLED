# SSD1306 Full Driver - Configuration

## Compilation Notes

This driver is designed to work with Arduino and ESP32 platforms. The include path errors you see in VS Code are normal and won't affect compilation.

### For PlatformIO

Create a `platformio.ini` file:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200

build_flags = 
    -I ssd1306_full_driver
    -I ssd1306_full_driver/fonts

src_filter = 
    +<ssd1306_full_driver/*.cpp>
    +<ssd1306_full_driver/example/main.cpp>
```

### For Arduino IDE

1. Copy all `.hpp` and `.cpp` files (except example files) to your Arduino sketch folder
2. Include in your sketch:
```cpp
#include "arduino_i2c.hpp"
#include "ssd1306_display.hpp"
```

### VS Code IntelliSense Configuration

If you want to fix the IntelliSense warnings in VS Code, create/update `.vscode/c_cpp_properties.json`:

```json
{
    "configurations": [
        {
            "name": "ESP32",
            "includePath": [
                "${workspaceFolder}/**",
                "C:/Users/YourUsername/.platformio/packages/framework-arduinoespressif32/cores/esp32",
                "C:/Users/YourUsername/.platformio/packages/framework-arduinoespressif32/libraries/**"
            ],
            "defines": [
                "ARDUINO=10819",
                "ESP32"
            ],
            "compilerPath": "C:/Users/YourUsername/.platformio/packages/toolchain-xtensa32/bin/xtensa-esp32-elf-g++.exe",
            "cStandard": "c11",
            "cppStandard": "c++11",
            "intelliSenseMode": "gcc-x64"
        }
    ],
    "version": 4
}
```

## Compilation Test

To verify your setup:

1. Compile the simple example first:
   - Copy `example/simple.cpp` content to your main file
   - Verify it compiles without errors

2. Then try the full demo:
   - Copy `example/main.cpp` content
   - Test all features

## Troubleshooting

### "Arduino.h not found"
- This is normal in VS Code without proper configuration
- Code will compile fine on actual Arduino/PlatformIO

### "Wire not declared"
- Make sure you have `#include <Wire.h>` in your main file
- For ESP32, Wire is automatically available

### Display not working
1. Check I2C address (0x3C or 0x3D)
2. Verify correct SDA/SCL pins
3. Test I2C scanner to confirm address
4. Check power supply (3.3V or 5V depending on module)

### Compilation errors
- Ensure all `.cpp` files are in the compilation path
- Check that all headers are properly included
