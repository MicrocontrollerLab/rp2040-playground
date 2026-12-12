#include <stdio.h>
#include "pico/stdlib.h"
#include "src/display/oled_display.h"

int main()
{
    stdio_init_all();

    sleep_ms(2000);

    printf("========================\n");
    printf("RP2040 OLED TEST\n");
    printf("========================\n");

    if (!oled_init())
    {
        printf("[ERROR] OLED initialization failed!\n");

        while (true)
            sleep_ms(1000);
    }

    oled_show_test_pattern();

    while (true)
    {
        sleep_ms(1000);
    }
}