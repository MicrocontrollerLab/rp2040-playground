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
