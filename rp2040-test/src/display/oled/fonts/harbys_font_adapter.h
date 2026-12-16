#pragma once

#include "../oled_display.h"

#include "5x8_font.h"
#include "8x8_font.h"
#include "12x16_font.h"

#include <array>
#include <cstdint>

namespace harbys_font
{
    constexpr uint16_t FIRST_CHAR = 32;
    constexpr uint16_t CHAR_COUNT = 95;

    // --------------------------------------------------
    // 5x8 FONT
    // --------------------------------------------------

    constexpr uint8_t FONT_5X8_WIDTH = 5;
    constexpr uint8_t FONT_5X8_HEIGHT = 8;

    constexpr std::array<uint8_t, CHAR_COUNT * FONT_5X8_HEIGHT>
    convert_5x8()
    {
        std::array<uint8_t, CHAR_COUNT * FONT_5X8_HEIGHT> result{};

        for (uint16_t character = 0; character < CHAR_COUNT; character++)
        {
            for (uint8_t y = 0; y < FONT_5X8_HEIGHT; y++)
            {
                uint8_t row = 0;

                for (uint8_t x = 0; x < FONT_5X8_WIDTH; x++)
                {
                    const uint8_t column =
                        font_5x8[2 + character * FONT_5X8_WIDTH + x];

                    if (column & (1u << y))
                        row |= (1u << x);
                }

                result[character * FONT_5X8_HEIGHT + y] = row;
            }
        }

        return result;
    }

    // --------------------------------------------------
    // 8x8 FONT
    // --------------------------------------------------

    constexpr uint8_t FONT_8X8_WIDTH = 8;
    constexpr uint8_t FONT_8X8_HEIGHT = 8;

    constexpr std::array<uint8_t, CHAR_COUNT * FONT_8X8_HEIGHT>
    convert_8x8()
    {
        std::array<uint8_t, CHAR_COUNT * FONT_8X8_HEIGHT> result{};

        for (uint16_t character = 0; character < CHAR_COUNT; character++)
        {
            for (uint8_t y = 0; y < FONT_8X8_HEIGHT; y++)
            {
                uint8_t row = 0;

                for (uint8_t x = 0; x < FONT_8X8_WIDTH; x++)
                {
                    const uint8_t column =
                        font_8x8[2 + character * FONT_8X8_WIDTH + x];

                    if (column & (1u << y))
                        row |= (1u << x);
                }

                result[character * FONT_8X8_HEIGHT + y] = row;
            }
        }

        return result;
    }

    // --------------------------------------------------
// 12x16 FONT
// --------------------------------------------------

constexpr uint8_t FONT_12X16_WIDTH = 12;
constexpr uint8_t FONT_12X16_HEIGHT = 16;
constexpr uint8_t FONT_12X16_BYTES_PER_ROW = 2;

constexpr std::array<
    uint8_t,
    CHAR_COUNT * FONT_12X16_HEIGHT * FONT_12X16_BYTES_PER_ROW
>
convert_12x16()
{
    std::array<
        uint8_t,
        CHAR_COUNT * FONT_12X16_HEIGHT * FONT_12X16_BYTES_PER_ROW
    > result{};

    for (uint16_t character = 0; character < CHAR_COUNT; character++)
    {
        for (uint8_t x = 0; x < FONT_12X16_WIDTH; x++)
        {
            // Each column contains two bytes: lower 8 and upper 8 pixels.
            const uint8_t column_low =
                font_12x16[2 + character * 24 + x * 2];

            const uint8_t column_high =
                font_12x16[2 + character * 24 + x * 2 + 1];

            for (uint8_t y = 0; y < FONT_12X16_HEIGHT; y++)
            {
                bool pixel_on = (y < 8) ? ((column_low & (1u << y)) != 0): ((column_high & (1u << (y - 8))) != 0);

                if (pixel_on)
                {
                    const uint32_t offset =
                        character * FONT_12X16_HEIGHT * 2 + y * 2;

                    result[offset + (x / 8)] |= (1u << (x % 8));
                }
            }
        }
    }

    return result;
}

    // --------------------------------------------------
    // CHARACTER OFFSETS
    // --------------------------------------------------

    constexpr std::array<uint32_t, CHAR_COUNT>
    create_offsets(uint8_t font_height)
    {
        std::array<uint32_t, CHAR_COUNT> result{};

        for (uint16_t i = 0; i < CHAR_COUNT; i++)
            result[i] = i * font_height;

        return result;
    }

    // --------------------------------------------------
    // CONVERTED FONT DATA
    // --------------------------------------------------

    static constexpr auto converted_5x8 = convert_5x8();
    static constexpr auto converted_8x8 = convert_8x8();
    static constexpr auto converted_12x16 = convert_12x16();

    static constexpr auto offsets_5x8 = create_offsets(FONT_5X8_HEIGHT);

    static constexpr auto offsets_8x8 = create_offsets(FONT_8X8_HEIGHT);

    static constexpr auto offsets_12x16 =
        create_offsets(FONT_12X16_HEIGHT * FONT_12X16_BYTES_PER_ROW);

    // --------------------------------------------------
    // FONT SUBSETS
    // --------------------------------------------------

    static const font_subset_t subset_5x8 = {
        FIRST_CHAR, FIRST_CHAR + CHAR_COUNT - 1, CHAR_COUNT,
        converted_5x8.data(), offsets_5x8.data(), nullptr
    };

    static const font_subset_t subset_8x8 = {
        FIRST_CHAR, FIRST_CHAR + CHAR_COUNT - 1, CHAR_COUNT,
        converted_8x8.data(), offsets_8x8.data(), nullptr
    };

    static const font_subset_t subset_12x16 = {
        FIRST_CHAR, FIRST_CHAR + CHAR_COUNT - 1, CHAR_COUNT,
        converted_12x16.data(), offsets_12x16.data(), nullptr
    };

    // --------------------------------------------------
    // FONT DEFINITIONS
    // --------------------------------------------------

    static const font_t font_5x8 = {
        FONT_5X8_WIDTH, FONT_5X8_HEIGHT, 1, 3, 1, &subset_5x8
    };

    static const font_t font_8x8 = {
        FONT_8X8_WIDTH, FONT_8X8_HEIGHT, 1, 3, 1, &subset_8x8
    };

    static const font_t font_12x16 = {
        FONT_12X16_WIDTH, FONT_12X16_HEIGHT, 1, 3, 1, &subset_12x16
    };
}
