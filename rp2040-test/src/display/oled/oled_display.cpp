
#include "oled_display.h"

#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "../../constants/gpio_definitions.h"

namespace
{
    constexpr uint16_t OLED_ADDRESS = 0x3C;
    constexpr uint32_t I2C_BAUDRATE = 100000;

    pico_ssd1306::SSD1306* display = nullptr;
    bool initialized = false;
}

bool oled_init()
{
    if (initialized)
        return true;

    // Initialize I2C.
    i2c_init(I2C_PORT, I2C_BAUDRATE);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    // Allow the OLED controller to initialize.
    sleep_ms(250);

    // Create and initialize the OLED display.
    display = new pico_ssd1306::SSD1306(
    I2C_PORT,
    OLED_ADDRESS,
    pico_ssd1306::Size::W128xH64
    );

    // Rotate the display
    display->setOrientation(0);

    initialized = true;

    // Clear the initial framebuffer.
    oled_clear();

    return true;
}

bool oled_is_initialized()
{
    return initialized;
}

pico_ssd1306::SSD1306* oled_get_driver()
{
    return display;
}

void oled_clear()
{
    if (display == nullptr)
        return;

    display->clear();
    display->sendBuffer();
}

void oled_update()
{
    if (display == nullptr)
        return;

    display->sendBuffer();
}
