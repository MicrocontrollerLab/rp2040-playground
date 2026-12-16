
#include "oled_drawing.h"

#include "../oled_display.h"


void oled_draw_bitmap(
    const uint8_t* data,
    uint8_t width,
    uint8_t height,
    int x,
    int y
)
{
    // Check whether the display is ready.
    if (!oled_is_initialized())
    {
        return;
    }

    // Reject invalid bitmap data.
    if (data == nullptr || width == 0 || height == 0)
    {
        return;
    }

    // Get access to the internal SSD1306 instance.
    ssd1306_t* display = oled_get_driver();

    if (display == nullptr)
    {
        return;
    }

    // Create bitmap metadata for the SSD1306 library.
    bitmap_t bitmap =
    {
        width,
        height,
        data
    };

    // Draw the bitmap into the display framebuffer.
    ssd1306_draw_bitmap(
        display,
        &bitmap,
        x,
        y
    );

    // Update the physical OLED.
    oled_update();
}

void oled_draw_text(
    const char* text,
    uint8_t x,
    uint8_t y
)
{
    if (!oled_is_initialized() || text == nullptr)
    {
        return;
    }

    ssd1306_t* display = oled_get_driver();

    if (display == nullptr)
    {
        return;
    }

    ssd1306_print(display, text, x, y);
}