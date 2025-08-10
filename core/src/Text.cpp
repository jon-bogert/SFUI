#include <SFUI/Text.h>

#include <SFUI/Style.h>
#include <SFUI/Button.h>
#include <SFUI/TextField.h>

sf::FloatRect sfui::Text::GetBounds() const
{
    return m_text.getGlobalBounds();
}

sf::Vector2f sfui::Text::GetPosition() const
{
    return m_text.getPosition();
}

sf::Vector2f sfui::Text::GetSize() const
{
    sf::FloatRect bounds = m_text.getLocalBounds();
    return { bounds.left + bounds.width, bounds.top + bounds.height };
}

void sfui::Text::DrawTo(sf::RenderTarget& target)
{
    target.draw(m_text);
}

void sfui::Text::SetString(const std::string& str)
{
    m_text.setString(str);
}

void sfui::Text::SetStyle(sf::Uint32 style)
{
    m_text.setStyle(style);
}

void sfui::Text::SetPosition(const sf::Vector2f& pos)
{
    m_text.setPosition(pos);
}

void sfui::Text::Initialize()
{
    Style& style = Style::Get();
    m_text.setFont(style.fontFace);
    m_text.setFillColor(style.textColor);
    m_text.setCharacterSize(style.textSize);
}
