#pragma once
#include <Wire.h>
#include "i2c_interface.hpp"

class ArduinoI2C : public II2C {
public:
    ArduinoI2C(TwoWire& wire) : w(wire) {}

    bool write(uint8_t address,
               const uint8_t* data,
               size_t length) override {
        w.beginTransmission(address);
        w.write(data, length);
        return (w.endTransmission() == 0);
    }

private:
    TwoWire& w;
};
