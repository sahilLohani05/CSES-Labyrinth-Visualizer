#pragma once

#include <SFML/Graphics.hpp>

#include <string>

class PixelFont {
public:
    static void draw(
        sf::RenderTarget& target,
        const std::string& text,
        sf::Vector2f position,
        float scale,
        sf::Color color,
        float letterSpacing = 1.0f,
        float lineSpacing = 2.0f
    );

    [[nodiscard]] static sf::Vector2f measure(
        const std::string& text,
        float scale,
        float letterSpacing = 1.0f,
        float lineSpacing = 2.0f
    );
};
