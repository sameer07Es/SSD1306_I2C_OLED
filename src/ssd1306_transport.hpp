#pragma once
#include "i2c_interface.hpp"

class SSD1306_Transport {
public:
    SSD1306_Transport(II2C& bus, uint8_t address)
        : i2c(bus), addr(address) {}

    bool sendCommand(uint8_t cmd);
    bool sendData(const uint8_t* data, size_t length);

private:
    II2C& i2c;
    uint8_t addr;
};
