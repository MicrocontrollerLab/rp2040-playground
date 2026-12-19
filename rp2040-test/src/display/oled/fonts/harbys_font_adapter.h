
#pragma once

// Provides the SSD1306 font structures.
#include "../oled_display.h"

// Original Harbys font data.
#include "5x8_font.h"
#include "8x8_font.h"
#include "12x16_font.h"

#include <array>
#include <cstdint>


namespace harbys_font
{

    // ==================================================
    // CHARACTER SET
    // ==================================================

    // ASCII characters 32 to 126 (95 characters).
    // Includes letters, numbers, spaces and punctuation.
    constexpr uint16_t FIRST_CHAR = 32;
    constexpr uint16_t CHAR_COUNT = 95;


    // ==================================================
    // 5x8 FONT
    // ==================================================

    constexpr uint8_t FONT_5X8_WIDTH = 5;
    constexpr uint8_t FONT_5X8_HEIGHT = 8;


    // Converts the original column-based font into
    // the row-based format required by the SSD1306 library.
    constexpr std::array<uint8_t, CHAR_COUNT * FONT_5X8_HEIGHT> convert_5x8()
    {
        std::array<uint8_t, CHAR_COUNT * FONT_5X8_HEIGHT> result{};

        // Process every character in the font.
        for (uint16_t character = 0; character < CHAR_COUNT; character++)
        {
            // Process every horizontal pixel row.
            for (uint8_t y = 0; y < FONT_5X8_HEIGHT; y++)
            {
                uint8_t row = 0;

                // Read all columns of the current character.
                for (uint8_t x = 0; x < FONT_5X8_WIDTH; x++)
                {
                    // Get the original column data.
                    // The first two bytes in the source array are skipped.
                    const uint8_t column =
                        font_5x8[2 + character * FONT_5X8_WIDTH + x];

                    // Check whether the pixel at position (x, y) is set.
                    if (column & (1u << y))
                    {
                        // Set the corresponding pixel in the output row.
                        row |= (1u << x);
                    }
                }

                // Store the converted row.
                result[character * FONT_5X8_HEIGHT + y] = row;
            }
        }

        return result;
    }


    // ==================================================
    // 8x8 FONT
    // ==================================================

    constexpr uint8_t FONT_8X8_WIDTH = 8;
    constexpr uint8_t FONT_8X8_HEIGHT = 8;


    // Converts the original column-based font into
    // the row-based format required by the SSD1306 library.
    constexpr std::array<uint8_t, CHAR_COUNT * FONT_8X8_HEIGHT>
    convert_8x8()
    {
        std::array<uint8_t, CHAR_COUNT * FONT_8X8_HEIGHT> result{};

        // Process every character in the font.
        for (uint16_t character = 0; character < CHAR_COUNT; character++)
        {
            // Process every horizontal pixel row.
            for (uint8_t y = 0; y < FONT_8X8_HEIGHT; y++)
            {
                uint8_t row = 0;

                // Read all columns of the current character.
                for (uint8_t x = 0; x < FONT_8X8_WIDTH; x++)
                {
                    // Get the original column data.
                    // The first two bytes in the source array are skipped.
                    const uint8_t column =
                        font_8x8[2 + character * FONT_8X8_WIDTH + x];

                    // Check whether the pixel at position (x, y) is set.
                    if (column & (1u << y))
                    {
                        // Set the corresponding pixel in the output row.
                        row |= (1u << x);
                    }
                }

                // Store the converted row.
                result[character * FONT_8X8_HEIGHT + y] = row;
            }
        }

        return result;
    }


    // ==================================================
    // 12x16 FONT
    // ==================================================

    constexpr uint8_t FONT_12X16_WIDTH = 12;
    constexpr uint8_t FONT_12X16_HEIGHT = 16;

    // A 12-pixel row requires two bytes:
    // 8 bits in the first byte and 4 bits in the second.
    constexpr uint8_t FONT_12X16_BYTES_PER_ROW = 2;


    // Converts the original 12x16 column-based font
    // into the row-based format required by the SSD1306 library.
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

        // Process every character in the font.
        for (uint16_t character = 0; character < CHAR_COUNT; character++)
        {
            // Process every vertical pixel column.
            for (uint8_t x = 0; x < FONT_12X16_WIDTH; x++)
            {
                // Each source column consists of two bytes.
                // The first byte contains pixels 0-7.
                // The second byte contains pixels 8-15.
                const uint8_t column_low =
                    font_12x16[2 + character * 24 + x * 2];

                const uint8_t column_high =
                    font_12x16[2 + character * 24 + x * 2 + 1];

                // Process every pixel in the current column.
                for (uint8_t y = 0; y < FONT_12X16_HEIGHT; y++)
                {
                    // Select the correct source byte for this pixel.
                    const bool pixel_on = (y < 8)
                        ? ((column_low & (1u << y)) != 0)
                        : ((column_high & (1u << (y - 8))) != 0);

                    if (pixel_on)
                    {
                        // Calculate the position of the current row
                        // inside the converted character data.
                        const uint32_t offset =
                            character * FONT_12X16_HEIGHT * 2 + y * 2;

                        // Select the correct output byte and bit.
                        // x / 8 selects the byte.
                        // x % 8 selects the bit inside that byte.
                        result[offset + (x / 8)] |= (1u << (x % 8));
                    }
                }
            }
        }

        return result;
    }


    // ==================================================
    // CHARACTER OFFSETS
    // ==================================================

    // Creates an offset table for all characters.
    // Each entry points to the beginning of one character
    // inside the converted font data.
    constexpr std::array<uint32_t, CHAR_COUNT>
    create_offsets(uint8_t bytes_per_character)
    {
        std::array<uint32_t, CHAR_COUNT> result{};

        for (uint16_t i = 0; i < CHAR_COUNT; i++)
        {
            result[i] = i * bytes_per_character;
        }

        return result;
    }


    // ==================================================
    // CONVERTED FONT DATA
    // ==================================================

    // Convert all fonts at compile time.
    // No conversion is required while the Pico is running.
    static constexpr auto converted_5x8 = convert_5x8();
    static constexpr auto converted_8x8 = convert_8x8();
    static constexpr auto converted_12x16 = convert_12x16();


    // Create the offset tables for each font.
    static constexpr auto offsets_5x8 =
        create_offsets(FONT_5X8_HEIGHT);

    static constexpr auto offsets_8x8 =
        create_offsets(FONT_8X8_HEIGHT);

    static constexpr auto offsets_12x16 =
        create_offsets(FONT_12X16_HEIGHT * FONT_12X16_BYTES_PER_ROW);


    // ==================================================
    // FONT SUBSETS
    // ==================================================

    // Connect each converted font to the SSD1306 font structure.
    // Width tables are not required because all characters
    // use a fixed width.
    static const font_subset_t subset_5x8 = {
        FIRST_CHAR,
        FIRST_CHAR + CHAR_COUNT - 1,
        CHAR_COUNT,
        converted_5x8.data(),
        offsets_5x8.data(),
        nullptr
    };

    static const font_subset_t subset_8x8 = {
        FIRST_CHAR,
        FIRST_CHAR + CHAR_COUNT - 1,
        CHAR_COUNT,
        converted_8x8.data(),
        offsets_8x8.data(),
        nullptr
    };

    static const font_subset_t subset_12x16 = {
        FIRST_CHAR,
        FIRST_CHAR + CHAR_COUNT - 1,
        CHAR_COUNT,
        converted_12x16.data(),
        offsets_12x16.data(),
        nullptr
    };


    // ==================================================
    // FINAL FONT DEFINITIONS
    // ==================================================

    // These are the font objects used by the OLED application.
    //
    // Parameters:
    // Width, height, letter spacing, word spacing,
    // number of subsets, pointer to the font subset.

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
