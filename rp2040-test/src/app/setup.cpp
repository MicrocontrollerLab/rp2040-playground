#include "setup.h"
#include "pico/stdlib.h"

#include "../display/oled/oled_display.h"
#include "../display/oled/screens/oled_screens.h"
#include <stdio.h>

void setup()
{
    stdio_init_all();

    if (!oled_init())
    {
        while (true)
        {
            sleep_ms(1000);
        }
    }

    oled_screen_startup();
}