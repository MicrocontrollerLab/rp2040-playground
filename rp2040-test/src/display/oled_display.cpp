
#include "oled_display.h"
#include "../constants/gpio_definitions.h"

#include "hardware/i2c.h"
#include "hardware/gpio.h"
#include <stdio.h>

void oled_init()
{
    static bool initialized = false;

    if (!initialized)
    {
        i2c_init(I2C_PORT, 100 * 1000);

        gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
        gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);

        gpio_pull_up(I2C_SDA);
        gpio_pull_up(I2C_SCL);

        initialized = true;

        printf("[OLED] I2C initialized\n");
    }

    printf("[OLED] Checking display addresses...\n");

    const uint8_t addresses[] = {0x3C, 0x3D};

    // Send a harmless display command as an address probe
    const uint8_t probe[] = {0x00, 0x00};

    bool found = false;

    for (uint8_t address : addresses)
    {
        int result = i2c_write_timeout_us(
            I2C_PORT,
            address,
            probe,
            sizeof(probe),
            false,
            10000
        );

        if (result == sizeof(probe))
        {
            printf("[OLED] Device acknowledged at 0x%02X\n", address);
            found = true;
        }
        else
        {
            printf("[OLED] No response at 0x%02X (result: %d)\n",
                address, result);
        }
    }

    if (!found)
    {
        printf("[OLED] No display detected!\n");
    }
}
