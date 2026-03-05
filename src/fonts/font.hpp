// font.hpp - Font structure definition
#pragma once

#include <cstdint>

struct Font {
    uint8_t width;
    uint8_t height;
    uint8_t first_char;
    uint8_t num_chars;
    const uint8_t* data;
};
