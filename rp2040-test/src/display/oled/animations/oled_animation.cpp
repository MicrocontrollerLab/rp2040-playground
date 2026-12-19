
#include "oled_animation.h"

#include "../oled_display.h"
#include "textRenderer/TextRenderer.h"

#include "pico/stdlib.h"
#include <stdint.h>

using namespace pico_ssd1306;

// Defines one animation frame with four text lines.
struct AnimationFrame
{
    const char* line1;
    const char* line2;
    const char* line3;
    const char* line4;
};

// Stores all animation frames.
static const AnimationFrame animation_frames[] =
{
    { "HELLO!", " ", " ", "|[ o_o ]/" },
    { "CURIOUS?", " ", " ", "/[ ^_^ ]|" },
    { "LET'S", "TALK!", " ", "|[ o_o ]|" },
    { "I'M", "LISTENING!", " ", "/[ ^o^ ]\\" }
};

//lineheight depending on font size
constexpr uint8_t LINE_HEIGHT = 16; // 12x16 font has a height of 16 pixels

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
    // Make sure the display is initialized.
    if (!oled_is_initialized())
        return;

    // Get the current time.
    const uint32_t now =
        to_ms_since_boot(get_absolute_time());

    // Wait until the next frame is due.
    if (!first_frame &&
        now - last_frame_time < FRAME_INTERVAL_MS)
        return;

    // Get the OLED driver.
    SSD1306* display = oled_get_driver();

    if (display == nullptr)
        return;

    // Update animation timing.
    first_frame = false;
    last_frame_time = now;

    // Get the current animation frame.
    const AnimationFrame& frame =
        animation_frames[current_frame];

    // Clear the previous frame.
    display->clear();

    // Draw all four lines using the 12x16 font.
    drawText(display, font_12x16, frame.line1, 0, 0);
    drawText(display, font_12x16, frame.line2, 0, LINE_HEIGHT + 1);
    drawText(display, font_12x16, frame.line3, 0, (LINE_HEIGHT * 2) + 1);
    drawText(display, font_12x16, frame.line4, 0, (LINE_HEIGHT * 3) + 1);

    // Transfer the framebuffer to the OLED.
    display->sendBuffer();

    // Advance to the next frame.
    current_frame = (current_frame + 1) % FRAME_COUNT;
}
