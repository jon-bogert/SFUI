#include <SFUI/Button.h>

#include <SFUI/Style.h>

sf::FloatRect sfui::Button::GetBounds() const
{
	return m_background.getGlobalBounds();
}

sf::Vector2f sfui::Button::GetPosition() const
{
	return m_background.getPosition();
}

sf::Vector2f sfui::Button::GetSize() const
{
	return { m_background.getLocalBounds().width, m_background.getLocalBounds().height };
}

void sfui::Button::DrawTo(sf::RenderTarget& target)
{
	target.draw(m_background);
	target.draw(m_text);
}

void sfui::Button::SetString(const std::string& str)
{
	m_text.setString(str);

	Style& style = Style::Get();

	sf::FloatRect txtBound = m_text.getLocalBounds();
	m_background.setSize({
		txtBound.width /*- txtBound.left*/ + (style.buttonPadding * 2.f),
		txtBound.height /*- txtBound.top*/ + (style.buttonPadding * 2.f)
	});

	m_text.setPosition(GetPosition()
		+ sf::Vector2f(style.buttonPadding, style.buttonPadding)
		- sf::Vector2f(txtBound.left, txtBound.top));
}

void sfui::Button::SetCallback(const std::function<void()>& callback)
{
	m_callback = callback;
}

void sfui::Button::ClearCallback()
{
	m_callback = nullptr;
}

void sfui::Button::SetPosition(const sf::Vector2f& pos)
{
	Style& style = Style::Get();
	m_background.setPosition(pos);
	sf::FloatRect txtBound = m_text.getLocalBounds();
	m_text.setPosition(GetPosition()
		+ sf::Vector2f(style.buttonPadding, style.buttonPadding)
		- sf::Vector2f(txtBound.left, txtBound.top));
}

void sfui::Button::Initialize()
{
	Style& style = Style::Get();
	m_background.setFillColor(style.accentColor);
	m_background.setSize({ style.buttonPadding * 2, style.buttonPadding * 2 });

	m_text.setFont(style.fontFace);
	m_text.setFillColor(style.textColor);
	m_text.setCharacterSize(style.textSize);
}

void sfui::Button::OnClick(const sf::Vector2f point)
{
	if (m_callback == nullptr)
		return;

	m_callback();
}
