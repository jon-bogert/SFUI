#include <SFUI/Checkbox.h>

#include <SFUI/Style.h>

sf::FloatRect sfui::Checkbox::GetBounds() const
{
    sf::FloatRect result;
    sf::FloatRect txtBound = m_text.getGlobalBounds();
    sf::FloatRect boxBound = m_boxBackground.getGlobalBounds();

    result.left = boxBound.left;
    result.top = std::min(boxBound.top, txtBound.top);
    result.width = (txtBound.left + txtBound.width) - boxBound.left;

    float bottom = std::max(boxBound.top + boxBound.height, txtBound.top + txtBound.height);
    result.height = bottom - result.top;
    
    return result;
}
 
sf::Vector2f sfui::Checkbox::GetPosition() const
{
    return m_boxBackground.getPosition();
}
 
sf::Vector2f sfui::Checkbox::GetSize() const
{
    sf::FloatRect bounds = GetBounds();
    return { bounds.width, bounds.height };
}

void sfui::Checkbox::DrawTo(sf::RenderTarget& target)
{
    target.draw(m_text);
    target.draw(m_boxBackground);
    if (m_value)
        target.draw(m_checkShape);
}

void sfui::Checkbox::SetLabel(const std::string& str)
{
    m_text.setString(str);
}

void sfui::Checkbox::SetValue(const bool val, bool invokeCallback)
{
    m_value = val;
    if (invokeCallback && m_callback != nullptr)
        m_callback(m_value);
}

void sfui::Checkbox::SetPosition(const sf::Vector2f& pos)
{
    Style& style = Style::Get();

    m_boxBackground.setPosition(pos);
    float checkOffset = style.checkBoxSize * 0.5f * (1.f - style.checkBoxInnerFactor);
    m_checkShape.setPosition(pos + sf::Vector2f(checkOffset, checkOffset));

    m_text.setPosition({
        (float)(int)(m_boxBackground.getPosition().x + m_boxBackground.getLocalBounds().width + style.labelOffset),
        (float)(int)((m_boxBackground.getPosition().y  + m_boxBackground.getLocalBounds().height * 0.5f) - (m_text.getLocalBounds().top + m_text.getLocalBounds().height) * 0.5f)
    });
}

void sfui::Checkbox::Initialize()
{
    Style& style = Style::Get();

    m_boxBackground.setSize({ style.checkBoxSize, style.checkBoxSize });
    m_boxBackground.setFillColor(style.elementBackroundColor);

    float checkSize = style.checkBoxSize * style.checkBoxInnerFactor;
    m_checkShape.setSize({ checkSize, checkSize });
    m_checkShape.setFillColor(style.accentColor);

    m_text.setFont(style.fontFace);
    m_text.setFillColor(style.textColor);
    m_text.setCharacterSize(style.textSize);
}

void sfui::Checkbox::OnClick(sf::Vector2f point)
{
    if (!m_boxBackground.getGlobalBounds().contains(point))
        return;

    m_value = !m_value;
    if (m_callback != nullptr)
        m_callback(m_value);
}
