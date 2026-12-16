#include "loop.h"

#include "pico/stdlib.h"
#include "../display/oled/animations/oled_animation.h"

void loop()
{
    // Main application logic will be implemented here.
    oled_animation_update();

    // 
    sleep_ms(50);
}
