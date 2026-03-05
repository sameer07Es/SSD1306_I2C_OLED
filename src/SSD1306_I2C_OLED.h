#ifndef SSD1306_I2C_OLED_H
#define SSD1306_I2C_OLED_H

/**
 * @file SSD1306_I2C_OLED.h
 * @brief Main header file for SSD1306 I2C OLED Display Library
 * 
 * This library provides a modular, layered driver for SSD1306 displays
 * connected via I2C interface. It supports various graphics operations
 * and includes a complete medicine reminder UI system.
 * 
 * @author Sameer Shaik
 * @version 1.0.0
 */

// I2C Interface
#include "i2c_interface.hpp"
#include "arduino_i2c.hpp"

// Transport Layer
#include "ssd1306_transport.hpp"

// Core Display
#include "ssd1306_core.hpp"

// Type Definitions
#include "ssd1306_types.hpp"

// Configuration
#include "ssd1306_config.hpp"

// Graphics Buffer
#include "ssd1306_buffer.hpp"

// High-level Display API
#include "ssd1306_display.hpp"

// Fonts
#include "fonts/font.hpp"
#include "fonts/font5x8.hpp"

#endif // SSD1306_I2C_OLED_H
