#include "PixelFont.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <unordered_map>

namespace {
using Glyph = std::array<unsigned char, 7>;

const Glyph& glyphFor(char rawCharacter) {
    static const std::unordered_map<char, Glyph> glyphs{
        {'A', {14, 17, 17, 31, 17, 17, 17}},
        {'B', {30, 17, 17, 30, 17, 17, 30}},
        {'C', {14, 17, 16, 16, 16, 17, 14}},
        {'D', {30, 17, 17, 17, 17, 17, 30}},
        {'E', {31, 16, 16, 30, 16, 16, 31}},
        {'F', {31, 16, 16, 30, 16, 16, 16}},
        {'G', {14, 17, 16, 23, 17, 17, 14}},
        {'H', {17, 17, 17, 31, 17, 17, 17}},
        {'I', {31, 4, 4, 4, 4, 4, 31}},
        {'J', {7, 2, 2, 2, 18, 18, 12}},
        {'K', {17, 18, 20, 24, 20, 18, 17}},
        {'L', {16, 16, 16, 16, 16, 16, 31}},
        {'M', {17, 27, 21, 21, 17, 17, 17}},
        {'N', {17, 25, 21, 19, 17, 17, 17}},
        {'O', {14, 17, 17, 17, 17, 17, 14}},
        {'P', {30, 17, 17, 30, 16, 16, 16}},
        {'Q', {14, 17, 17, 17, 21, 18, 13}},
        {'R', {30, 17, 17, 30, 20, 18, 17}},
        {'S', {15, 16, 16, 14, 1, 1, 30}},
        {'T', {31, 4, 4, 4, 4, 4, 4}},
        {'U', {17, 17, 17, 17, 17, 17, 14}},
        {'V', {17, 17, 17, 17, 17, 10, 4}},
        {'W', {17, 17, 17, 21, 21, 21, 10}},
        {'X', {17, 17, 10, 4, 10, 17, 17}},
        {'Y', {17, 17, 10, 4, 4, 4, 4}},
        {'Z', {31, 1, 2, 4, 8, 16, 31}},
        {'0', {14, 17, 19, 21, 25, 17, 14}},
        {'1', {4, 12, 4, 4, 4, 4, 14}},
        {'2', {14, 17, 1, 2, 4, 8, 31}},
        {'3', {30, 1, 1, 14, 1, 1, 30}},
        {'4', {2, 6, 10, 18, 31, 2, 2}},
        {'5', {31, 16, 16, 30, 1, 1, 30}},
        {'6', {14, 16, 16, 30, 17, 17, 14}},
        {'7', {31, 1, 2, 4, 8, 8, 8}},
        {'8', {14, 17, 17, 14, 17, 17, 14}},
        {'9', {14, 17, 17, 15, 1, 1, 14}},
        {':', {0, 4, 4, 0, 4, 4, 0}},
        {'-', {0, 0, 0, 31, 0, 0, 0}},
        {'+', {0, 4, 4, 31, 4, 4, 0}},
        {'.', {0, 0, 0, 0, 0, 4, 4}},
        {'/', {1, 2, 2, 4, 8, 8, 16}},
        {'=', {0, 31, 0, 31, 0, 0, 0}},
        {'<', {2, 4, 8, 16, 8, 4, 2}},
        {'>', {8, 4, 2, 1, 2, 4, 8}},
        {'[', {14, 8, 8, 8, 8, 8, 14}},
        {']', {14, 2, 2, 2, 2, 2, 14}},
        {'(', {2, 4, 8, 8, 8, 4, 2}},
        {')', {8, 4, 2, 2, 2, 4, 8}},
        {'_', {0, 0, 0, 0, 0, 0, 31}},
        {'?', {14, 17, 1, 2, 4, 0, 4}},
        {' ', {0, 0, 0, 0, 0, 0, 0}}
    };

    const char character = static_cast<char>(std::toupper(static_cast<unsigned char>(rawCharacter)));
    const auto iterator = glyphs.find(character);
    if (iterator != glyphs.end()) {
        return iterator->second;
    }

    return glyphs.at('?');
}
}

void PixelFont::draw(
    sf::RenderTarget& target,
    const std::string& text,
    sf::Vector2f position,
    float scale,
    sf::Color color,
    float letterSpacing,
    float lineSpacing
) {
    const float characterAdvance = (5.0f + letterSpacing) * scale;
    const float lineAdvance = (7.0f + lineSpacing) * scale;
    sf::Vector2f cursor = position;
    sf::RectangleShape pixel({scale, scale});
    pixel.setFillColor(color);

    for (char character : text) {
        if (character == '\n') {
            cursor.x = position.x;
            cursor.y += lineAdvance;
            continue;
        }

        const Glyph& glyph = glyphFor(character);

        for (int row = 0; row < 7; ++row) {
            for (int col = 0; col < 5; ++col) {
                const unsigned char mask = static_cast<unsigned char>(1U << (4 - col));
                if ((glyph[static_cast<std::size_t>(row)] & mask) == 0U) {
                    continue;
                }

                pixel.setPosition({
                    cursor.x + static_cast<float>(col) * scale,
                    cursor.y + static_cast<float>(row) * scale
                });
                target.draw(pixel);
            }
        }

        cursor.x += characterAdvance;
    }
}

sf::Vector2f PixelFont::measure(
    const std::string& text,
    float scale,
    float letterSpacing,
    float lineSpacing
) {
    std::size_t currentLineLength = 0;
    std::size_t longestLineLength = 0;
    std::size_t lineCount = 1;

    for (char character : text) {
        if (character == '\n') {
            longestLineLength = std::max(longestLineLength, currentLineLength);
            currentLineLength = 0;
            ++lineCount;
        } else {
            ++currentLineLength;
        }
    }

    longestLineLength = std::max(longestLineLength, currentLineLength);

    const float characterAdvance = (5.0f + letterSpacing) * scale;
    const float lineAdvance = (7.0f + lineSpacing) * scale;
    const float width = longestLineLength == 0
        ? 0.0f
        : static_cast<float>(longestLineLength) * characterAdvance - letterSpacing * scale;
    const float height = static_cast<float>(lineCount - 1) * lineAdvance + 7.0f * scale;

    return {width, height};
}
