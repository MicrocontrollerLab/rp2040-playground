
#include "oled_screens.h"

#include "../oled_display.h"
#include "textRenderer/TextRenderer.h"

using namespace pico_ssd1306;

void oled_screen_startup()
{
    SSD1306* display = oled_get_driver();

    if (display == nullptr)
        return;

    display->clear();

    drawText(display, font_12x16, "HELLO WORLD!", 0, 0);
    drawText(display, font_8x8, "RP2040 ZERO", 0, 24);
    drawText(display, font_8x8, "OLED READY", 0, 40);

    display->sendBuffer();
}
