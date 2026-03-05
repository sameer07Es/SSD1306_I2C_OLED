#include "ssd1306_transport.hpp"

bool SSD1306_Transport::sendCommand(uint8_t cmd) {
    uint8_t buffer[2] = {0x00, cmd};
    return i2c.write(addr, buffer, 2);
}

bool SSD1306_Transport::sendData(const uint8_t* data, size_t length) {
    const size_t chunk = 32;
    size_t remaining = length;

    while (remaining > 0) {
        size_t sendLen = remaining > chunk ? chunk : remaining;
        uint8_t buffer[chunk + 1];
        buffer[0] = 0x40;
        for (size_t i = 0; i < sendLen; i++)
            buffer[i + 1] = data[i];

        if (!i2c.write(addr, buffer, sendLen + 1))
            return false;

        data += sendLen;
        remaining -= sendLen;
    }
    return true;
}
