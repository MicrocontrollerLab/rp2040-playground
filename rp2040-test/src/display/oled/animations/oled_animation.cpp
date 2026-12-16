
#include "oled_animation.h"

#include "../oled_display.h"
#include "../fonts/harbys_font_adapter.h"

#include "pico/stdlib.h"
#include <stdint.h>
#include <ssd1306_def.h>

// Animation frame structure.
struct AnimationFrame
{
    const char* line1;
    const char* line2;
    const char* line3;
    const char* line4;
};

// Animation frames.
static const AnimationFrame animation_frames[] =
{
    {
        "HELLO!",
        " ",
        " ",
        "| [ o_o ] /"
    },
    {
        "CURIOUS?",
        " ",
        " ",
        "/ [ ^_^ ] |"
    },
    {
        "LET'S ",
        "TALK!",
        " ",
        "| [ o_o ] |"
    },
    {
        "I'M",
        "LISTENING!",
        " ",
        "/ [ ^o^ ] \\"
    }
};
// Calculate frame count.
constexpr uint8_t FRAME_COUNT =
    sizeof(animation_frames) / sizeof(animation_frames[0]);

// Animation settings.
constexpr uint32_t FRAME_INTERVAL_MS = 3000;

// Animation state.
static uint8_t current_frame = 0;
static uint32_t last_frame_time = 0;
static bool first_frame = true;


void oled_animation_update()
{
    const uint32_t current_time =
        to_ms_since_boot(get_absolute_time());

    // Check whether it is time to display the next frame.
    if (!first_frame &&
        current_time - last_frame_time < FRAME_INTERVAL_MS)
    {
        return;
    }

    first_frame = false;
    last_frame_time = current_time;

    // Get OLED driver.
    ssd1306_t* display = oled_get_driver();

    if (display == nullptr)
        return;

    // Configure font.
    ssd1306_set_font(display, &harbys_font::font_12x16);

    // Clear previous frame.
    ssd1306_clear_display(display);

    // Draw current frame.
    ssd1306_print(display, animation_frames[current_frame].line1, 0, 0);
    ssd1306_print(display, animation_frames[current_frame].line2, 0, 16);
    ssd1306_print(display, animation_frames[current_frame].line3, 0, 32);
    ssd1306_print(display, animation_frames[current_frame].line4, 0, 48);

// Update physical OLED.
oled_update();

    // Update physical OLED.
    oled_update();

    // Advance to the next frame.
    current_frame++;

    // Restart animation after the last frame.
    if (current_frame >= FRAME_COUNT)
    {
        current_frame = 0;
    }
}
