#pragma once

#include <stdint.h>

// Draw a bitmap at the specified position.
void oled_draw_bitmap(
    const uint8_t* data,
    uint8_t width,
    uint8_t height,
    int x,
    int y
);

// Draw text at the specified position.
void oled_draw_text(
    const char* text,
    uint8_t x,
    uint8_t y
);