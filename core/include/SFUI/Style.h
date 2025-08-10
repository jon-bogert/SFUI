#pragma once

#include <SFML/Graphics.hpp>

#include <string>

#define SFUI_TEXT_OFFSET_FACTOR 0.15f

namespace sfui
{
    class Style final
    {
        Style()
        {
            fontFace.loadFromFile(fontPath);
        }

    public:
        static Style& Get() { static Style instance; return instance; }
        ~Style() = default;
        Style(const Style& other) = delete;
        Style(const Style&& other) = delete;
        Style operator=(const Style& other) = delete;
        Style operator=(const Style&& other) = delete;

        float windowPadding = 10.f;
        float elementPadding = 10.f;
        float buttonPadding = 5.f;
        float labelOffset = 10.f;
        float textBoxPaddding = 5.f;
        
        sf::Color backgroundColor = { 15, 15, 15 };
        sf::Color accentColor = { 113, 96, 232 };
        sf::Color elementBackroundColor = { 50, 50, 50 };
        bool useDarkWindow = true;

        std::string fontPath = "C:\\Windows\\Fonts\\segoeui.ttf";
        sf::Font fontFace;
        sf::Color textColor = sf::Color::White;
        uint32_t textSize = 16;

        float checkBoxSize = 25.f;
        float checkBoxInnerFactor = 0.6f;
        float cursorWidth = 1.f;
        float cursorHeightFactor = 1.f; // To font size

    };
}