
#include "oled_screens.h"

#include "../oled_display.h"
#include "../drawing/oled_drawing.h"

#include "../../../constants/gpio_definitions.h"

#include <stdint.h>

namespace
{
    // A filled 16x16 pixel bitmap.
    // Each row contains two bytes.
    constexpr uint8_t TEST_BITMAP[] =
    {
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF,
        0xFF, 0xFF
    };
}


void oled_screen_startup()
{
    // Clear the previous display content.
    oled_clear();

    // Calculate the centered position of the bitmap.
    constexpr int bitmap_width = 16;
    constexpr int bitmap_height = 16;

    const int x = (OLED_WIDTH - bitmap_width) / 2;
    const int y = (OLED_HEIGHT - bitmap_height) / 2;

    // Draw the startup test pattern.
    oled_draw_bitmap(
        TEST_BITMAP,
        bitmap_width,
        bitmap_height,
        x,
        y
    );
}


void oled_screen_test()
{
    // Reuse the startup screen for now.
    oled_screen_startup();
}
