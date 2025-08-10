#include <SFUI/Image.h>

sf::FloatRect sfui::Image::GetBounds() const
{
    return m_sprite.getGlobalBounds();
}

sf::Vector2f sfui::Image::GetPosition() const
{
    return m_sprite.getPosition();
}

sf::Vector2f sfui::Image::GetSize() const
{
    return m_sprite.getGlobalBounds().getSize();
}

void sfui::Image::DrawTo(sf::RenderTarget& target)
{
    target.draw(m_sprite);
}

void sfui::Image::SetTexture(const sf::Texture& texture)
{
    m_sprite.setTexture(texture, true);
}

void sfui::Image::SetTextureRect(sf::IntRect& rect)
{
    m_sprite.setTextureRect(rect);
}

void sfui::Image::SetScale(float scale)
{
    m_sprite.setScale({ scale,scale });
}

void sfui::Image::SetPosition(const sf::Vector2f& pos)
{
    m_sprite.setPosition(pos);
}
