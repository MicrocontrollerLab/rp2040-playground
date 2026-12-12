
#include <stdio.h>
#include "pico/stdlib.h"
#include "src/display/oled_display.h"

int main()
{
    stdio_init_all();

    while (true)
    {
        printf("\n============================\n");
        printf("[MAIN] RP2040 PLAYGROUND\n");
        printf("============================\n");

        oled_init();

        printf("[MAIN] Next scan in 3 seconds...\n");

        sleep_ms(3000);
    }
}
