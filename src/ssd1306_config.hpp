// ssd1306_config.hpp - Configuration constants for SSD1306 driver
#pragma once

#include <cstdint>
#include <cstddef>

namespace ssd1306 {

// Display dimensions
constexpr uint8_t WIDTH  = 128;
constexpr uint8_t HEIGHT = 64;
constexpr uint8_t PAGES  = HEIGHT / 8;
constexpr uint16_t BUFFER_SIZE = WIDTH * HEIGHT / 8;

// I²C transport settings
constexpr uint8_t CONTROL_BYTE_COMMAND = 0x00;
constexpr uint8_t CONTROL_BYTE_DATA    = 0x40;
constexpr size_t  CHUNK_SIZE           = 32;  // Safe chunk size for I²C

// SSD1306 Commands
constexpr uint8_t CMD_DISPLAY_OFF              = 0xAE;
constexpr uint8_t CMD_DISPLAY_ON               = 0xAF;
constexpr uint8_t CMD_SET_MEMORY_MODE          = 0x20;
constexpr uint8_t CMD_SET_COLUMN_ADDRESS       = 0x21;
constexpr uint8_t CMD_SET_PAGE_ADDRESS         = 0x22;
constexpr uint8_t CMD_SET_CONTRAST             = 0x81;
constexpr uint8_t CMD_SET_SEGMENT_REMAP_0      = 0xA0;
constexpr uint8_t CMD_SET_SEGMENT_REMAP_127    = 0xA1;
constexpr uint8_t CMD_NORMAL_DISPLAY           = 0xA6;
constexpr uint8_t CMD_INVERT_DISPLAY           = 0xA7;
constexpr uint8_t CMD_SET_MULTIPLEX_RATIO      = 0xA8;
constexpr uint8_t CMD_SET_DISPLAY_OFFSET       = 0xD3;
constexpr uint8_t CMD_SET_START_LINE_BASE      = 0x40;
constexpr uint8_t CMD_SET_COM_SCAN_NORMAL      = 0xC0;
constexpr uint8_t CMD_SET_COM_SCAN_REMAP       = 0xC8;
constexpr uint8_t CMD_SET_COM_PINS             = 0xDA;
constexpr uint8_t CMD_CHARGE_PUMP              = 0x8D;
constexpr uint8_t CMD_ENTIRE_DISPLAY_ON        = 0xA4;
constexpr uint8_t CMD_SCROLL_RIGHT             = 0x26;
constexpr uint8_t CMD_SCROLL_LEFT              = 0x27;
constexpr uint8_t CMD_SCROLL_ACTIVATE          = 0x2F;
constexpr uint8_t CMD_SCROLL_DEACTIVATE        = 0x2E;

// Memory addressing modes
constexpr uint8_t MEMORY_MODE_HORIZONTAL = 0x00;
constexpr uint8_t MEMORY_MODE_VERTICAL   = 0x01;
constexpr uint8_t MEMORY_MODE_PAGE       = 0x02;

} // namespace ssd1306
