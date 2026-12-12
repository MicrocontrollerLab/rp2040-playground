#include "oled_display.h"
#include "../constants/gpio_definitions.h"

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"
extern "C" {
    #include "ssd1306.h"
}

#include <stdio.h>

#define OLED_ADDRESS 0x3C

static ssd1306_t display;
static bool initialized = false;

// A 16x16 white bitmap for the display test
static const uint8_t test_bitmap_data[] = {
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF,
    0xFF, 0xFF
};

static const bitmap_t test_bitmap = {
    16,
    16,
    test_bitmap_data
};

bool oled_init()
{
    if (initialized)
        return true;

    printf("[OLED] Initializing I2C...\n");

    i2c_init(I2C_PORT, 100 * 1000);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    printf("[OLED] Creating display...\n");

    display = ssd1306_create(
        I2C_PORT,
        OLED_ADDRESS,
        SSD1306_DISPLAY_SIZE_128x64
    );

    ssd1306_config_t config = ssd1306_get_default_config();
    config.contrast = 100;

    printf("[OLED] Initializing SSD1306...\n");

    if (!ssd1306_init(&display, &config))
    {
        printf("[OLED] Initialization failed!\n");
        return false;
    }

    initialized = true;

    ssd1306_clear_display(&display);
    ssd1306_show(&display);

    printf("[OLED] Display initialized successfully!\n");

    return true;
}

void oled_clear()
{
    if (!initialized)
        return;

    ssd1306_clear_display(&display);
    ssd1306_show(&display);
}

void oled_show_test_pattern()
{
    if (!initialized)
        return;

    ssd1306_clear_display(&display);

    ssd1306_draw_bitmap(
        &display,
        &test_bitmap,
        56,
        24
    );

    ssd1306_show(&display);

    printf("[OLED] Test pattern displayed!\n");
}