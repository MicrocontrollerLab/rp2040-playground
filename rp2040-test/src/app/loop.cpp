#include "loop.h"

#include "pico/stdlib.h"
#include "../display/oled/animations/oled_animation.h"

void loop()
{
    // Main application logic will be implemented here.
    oled_animation_update();

    // can limit how often the loop runs per minute
    sleep_ms(50);
}
