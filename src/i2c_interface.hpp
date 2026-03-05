#pragma once
#include <cstdint>
#include <cstddef>

class II2C {
public:
    virtual bool write(uint8_t address,
                       const uint8_t* data,
                       size_t length) = 0;
    virtual ~II2C() = default;
};
