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
    -I ssd1306_full_driver/src
    -I ssd1306_full_driver/src/fonts

src_filter = 
    +<ssd1306_full_driver/src/*.cpp>
    +<ssd1306_full_driver/examples/main/main.ino>
```

### For Arduino IDE

1. Install this folder as an Arduino library (Sketch > Include Library > Add .ZIP Library)
2. Include in your sketch:
```cpp
#include <SSD1306_I2C_OLED.h>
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
    - Open `examples/simple/simple.ino`
   - Verify it compiles without errors

2. Then try the full demo:
    - Open `examples/main/main.ino`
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
- Ensure `src/*.cpp` files are in the compilation path
- Use `<SSD1306_I2C_OLED.h>` from examples for include pattern
