
#include "oled_animation.h"

#include "../oled_display.h"
#include "../fonts/harbys_font_adapter.h"

#include "pico/stdlib.h"
#include <stdint.h>

// Defines one animation frame with four text lines.
struct AnimationFrame
{
    const char* line1;
    const char* line2;
    const char* line3;
    const char* line4;
};

// line heigt depending on the font size
constexpr uint8_t LINE_HEIGHT = 16;

// Stores all animation frames.
static const AnimationFrame animation_frames[] =
{
    { "HELLO!",    " ",       " ", "| [ o_o ] /" },
    { "CURIOUS?",  " ",       " ", "/ [ ^_^ ] |" },
    { "LET'S ",    "TALK!",   " ", "| [ o_o ] |" },
    { "I'M",       "LISTENING!", " ", "/ [ ^o^ ] \\" }
};

// Calculate the number of frames automatically.
constexpr uint8_t FRAME_COUNT =
    sizeof(animation_frames) / sizeof(animation_frames[0]);

// Animation interval in milliseconds.
constexpr uint32_t FRAME_INTERVAL_MS = 3000;

// Animation state.
static uint8_t current_frame = 0;
static uint32_t last_frame_time = 0;
static bool first_frame = true;


void oled_animation_update()
{
    // Get the current time in milliseconds.
    const uint32_t now = to_ms_since_boot(get_absolute_time());

    // Wait until the next frame is due.
    if (!first_frame && now - last_frame_time < FRAME_INTERVAL_MS)
        return;

    // Get the OLED driver.
    ssd1306_t* display = oled_get_driver();

    if (display == nullptr)
        return;

    // Update animation timing.
    first_frame = false;
    last_frame_time = now;

    // Get the current frame.
    const AnimationFrame& frame = animation_frames[current_frame];

    // Configure the font.
    ssd1306_set_font(display, &harbys_font::font_12x16);

    // Clear the previous frame.
    ssd1306_clear_display(display);

    // Draw all four lines.
    ssd1306_print(display, frame.line1, 0, 0);
    ssd1306_print(display, frame.line2, 0, LINE_HEIGHT + 1);
    ssd1306_print(display, frame.line3, 0, (2 * LINE_HEIGHT) + 1);
    ssd1306_print(display, frame.line4, 0, (3 * LINE_HEIGHT) + 1);

    // Update the physical display.
    oled_update();

    // Advance to the next frame.
    current_frame = (current_frame + 1) % FRAME_COUNT;
}
