
#include "oled_screens.h"

#include "../oled_display.h"
#include "../drawing/oled_drawing.h"

#include "../../../constants/gpio_definitions.h"

#include <stdint.h>


#include "../fonts/google_sans_code_32.h"
#include "../fonts/raspberry_pi_logo.h"
#include "../fonts/harbys_font_adapter.h"

void oled_screen_startup()
{
    if (!oled_is_initialized())
        return;

    ssd1306_t* display = oled_get_driver();

    // Set the font
    ssd1306_set_font(display, &harbys_font::font);
    
    // Clear display
    ssd1306_clear_display(display);

    // Print text
    ssd1306_print(display, "Hello World!", 0, 0);

    // Transfer framebuffer to OLED
    ssd1306_show(display);
}

void oled_screen_test()
{
    if (!oled_is_initialized())
        return;

    ssd1306_t* display = oled_get_driver();

    // Clear display
    ssd1306_clear_display(display);

    // Draw Raspberry Pi logo
    ssd1306_draw_bitmap(display, &raspberry_pi_logo, 0, 0);

    // Transfer framebuffer to OLED
    ssd1306_show(display);
}
