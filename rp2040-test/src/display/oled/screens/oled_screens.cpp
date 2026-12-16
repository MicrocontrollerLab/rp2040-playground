#include "oled_screens.h"

#include "../oled_display.h"
#include "../fonts/harbys_font_adapter.h"

void oled_screen_startup()
{
    if (!oled_is_initialized())
        return;

    ssd1306_t* display = oled_get_driver();

    // Set the font
    ssd1306_set_font(display, &harbys_font::font_12x16);
    
    // Clear display
    ssd1306_clear_display(display);

    // Print text
    ssd1306_print(display, "Hello World!", 0, 0);

    // Transfer framebuffer to OLED
    ssd1306_show(display);
}