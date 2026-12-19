#pragma once

#include "ssd1306.h"

// Initialize the OLED hardware.
bool oled_init();

// Check whether the display is initialized.
bool oled_is_initialized();

// Clear the entire display.
void oled_clear();

// Transfer the framebuffer to the physical display.
void oled_update();

// Get access to the SSD1306 driver instance.
pico_ssd1306::SSD1306* oled_get_driver();
