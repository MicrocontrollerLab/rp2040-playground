
#pragma once

#include "../oled_display.h"
#include "5x8_font.h"

#include <array>
#include <cstdint>

namespace harbys_font
{
    constexpr uint16_t FIRST_CHAR = 32;
    constexpr uint16_t CHAR_COUNT = 95;

    constexpr uint8_t FONT_WIDTH = 5;
    constexpr uint8_t FONT_HEIGHT = 8;

    // Convert Harbys column-based font data
    // into the row-based bitmap format used by our SSD1306 driver.
    constexpr std::array<uint8_t, CHAR_COUNT * FONT_HEIGHT> convert()
    {
        std::array<uint8_t, CHAR_COUNT * FONT_HEIGHT> result{};

        for (uint16_t character = 0; character < CHAR_COUNT; character++)
        {
            for (uint8_t y = 0; y < FONT_HEIGHT; y++)
            {
                uint8_t row = 0;

                for (uint8_t x = 0; x < FONT_WIDTH; x++)
                {
                    const uint8_t column =
                        font_5x8[2 + character * FONT_WIDTH + x];

                    if (column & (1u << y))
                    {
                        row |= (1u << x);
                    }
                }

                result[character * FONT_HEIGHT + y] = row;
            }
        }

        return result;
    }

    // Create character offsets.
    constexpr std::array<uint32_t, CHAR_COUNT> create_offsets()
    {
        std::array<uint32_t, CHAR_COUNT> result{};

        for (uint16_t i = 0; i < CHAR_COUNT; i++)
        {
            result[i] = i * FONT_HEIGHT;
        }

        return result;
    }

    static constexpr auto converted_symbols = convert();
    static constexpr auto offsets = create_offsets();

    static const font_subset_t subset = {
        FIRST_CHAR,
        FIRST_CHAR + CHAR_COUNT - 1,
        CHAR_COUNT,
        converted_symbols.data(),
        offsets.data(),
        nullptr
    };

    static const font_t font = {
        FONT_WIDTH,
        FONT_HEIGHT,
        1,      // Letter spacing
        3,      // Word spacing
        1,      // Number of subsets
        &subset
    };
}
