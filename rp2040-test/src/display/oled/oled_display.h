#pragma once

extern "C"
{
    #include "ssd1306.h"
}

// Initialize the OLED hardware.
bool oled_init();

// Clear the entire display.
void oled_clear();

// Check whether the display is initialized.
bool oled_is_initialized();

// Transfer the framebuffer to the physical display.
void oled_update();

// Get access to the SSD1306 driver instance.
ssd1306_t* oled_get_driver();
