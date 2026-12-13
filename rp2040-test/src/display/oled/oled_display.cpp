
#include "oled_display.h"

#include "../../constants/gpio_definitions.h"

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"

#include <stdio.h>
#include <stdint.h>

// anonymous namespace for internal linkage
namespace
{
    // OLED hardware configuration.
    constexpr uint8_t OLED_ADDRESS = 0x3C;
    constexpr uint32_t I2C_BAUDRATE = 100 * 1000;

    // Internal SSD1306 display instance.
    ssd1306_t display;

    bool initialized = false;
}


// --------------------------------------------------
// Public display functions
// --------------------------------------------------

bool oled_init()
{
    if (initialized)
    {
        return true;
    }

    printf("[OLED] Initializing I2C...\n");

    // Initialize I2C communication.
    i2c_init(I2C_PORT, I2C_BAUDRATE);

    // Configure GPIO pins for I2C.
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    // Create the SSD1306 display instance.
    display = ssd1306_create(
        I2C_PORT,
        OLED_ADDRESS,
        SSD1306_DISPLAY_SIZE_128x64
    );

    // Load default display configuration.
    ssd1306_config_t config = ssd1306_get_default_config();
    config.contrast = 100;

    // Initialize the SSD1306 controller.
    if (!ssd1306_init(&display, &config))
    {
        printf("[OLED] Initialization failed!\n");
        return false;
    }

    // if init successful = true
    initialized = true;

    oled_clear();

    printf("[OLED] Display initialized successfully!\n");

    return true;
}


void oled_clear()
{
    if (!initialized)
    {
        return;
    }

    ssd1306_clear_display(&display);
    ssd1306_show(&display);
}


bool oled_is_initialized()
{
    return initialized;
}


// --------------------------------------------------
// Internal interface for the drawing module
// --------------------------------------------------

ssd1306_t* oled_get_driver()
{
    if (!initialized)
    {
        return nullptr;
    }

    return &display;
}


void oled_update()
{
    if (!initialized)
    {
        return;
    }

    // Send the framebuffer to the physical OLED.
    ssd1306_show(&display);
}
