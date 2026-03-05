#pragma once
#include <cstdint>

namespace ssd1306 {
constexpr uint8_t WIDTH  = 128;
constexpr uint8_t HEIGHT = 64;
constexpr uint16_t BUFFER_SIZE = WIDTH * HEIGHT / 8;
}
