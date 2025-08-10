#include <SFUI/TextField.h>

#include <SFUI/Panel.h>
#include <SFUI/Style.h>

sf::FloatRect sfui::TextField::GetBounds() const
{
	return m_textBoxSprite.getGlobalBounds();
}

sf::Vector2f sfui::TextField::GetPosition() const
{
	return m_textBoxSprite.getPosition();
}

sf::Vector2f sfui::TextField::GetSize() const
{
	return (sf::Vector2f)m_textBoxTarget.getSize();
}

void sfui::TextField::DrawTo(sf::RenderTarget& target)
{
	Style& style = Style::Get();
	if (m_doRedraw)
	{
		m_doRedraw = false;
		m_textBoxTarget.clear(style.elementBackroundColor);
		m_textBoxTarget.draw(m_text);
		if (m_isEditing)
		{
			m_cursor.setPosition(GetCursorPosition(m_cursorIndex));
			m_textBoxTarget.draw(m_cursor);
		}
		m_textBoxTarget.display();
	}

	target.draw(m_textBoxSprite);
}

void sfui::TextField::SetString(const std::string& str, bool invokeCallback)
{
	m_text.setString(str);
	m_doRedraw = true;

	if (invokeCallback)
		m_callback(str);
}

void sfui::TextField::SetPosition(const sf::Vector2f& pos)
{
	m_textBoxSprite.setPosition(pos);
}

void sfui::TextField::Initialize()
{
	OnWindowResize(GetPanel()->GetSize());
	
	Style& style = Style::Get();

	m_text.setFont(style.fontFace);
	m_text.setPosition({ style.textBoxPaddding, style.textBoxPaddding - (int)(style.textSize * SFUI_TEXT_OFFSET_FACTOR) });
	m_text.setFillColor(style.textColor);
	m_text.setCharacterSize(style.textSize);

	m_cursor.setFillColor(style.textColor);
	m_cursor.setSize({ style.cursorWidth, style.textSize * style.cursorHeightFactor });
}

void sfui::TextField::OnHoverEnter()
{
	sf::Cursor cursor;
	cursor.loadFromSystem(sf::Cursor::Text);
	GetPanel()->SetCursor(cursor);
}

void sfui::TextField::OnHoverExit()
{
	sf::Cursor cursor;
	cursor.loadFromSystem(sf::Cursor::Arrow);
	GetPanel()->SetCursor(cursor);
}

void sfui::TextField::OnClick(sf::Vector2f point)
{
	point -= GetPosition();

	m_doRedraw = true;
	m_isEditing = true;

	float closestDelta = FLT_MAX;
	size_t closestIndex = 0;

	for (size_t i = 0; i <= m_text.getString().getSize(); ++i) // Yes, we need to check when equal to size
	{
		float delta = std::fabsf(m_text.findCharacterPos(i).x - point.x);
		if (delta >= closestDelta)
			continue;

		closestDelta = delta;
		closestIndex = i;
	}

	m_cursorIndex = closestIndex;
}

void sfui::TextField::OnClickOutside(sf::Vector2f point)
{
	if (m_isEditing)
		m_doRedraw = true;

	m_isEditing = false;
}

void sfui::TextField::OnKeyPressed(const sf::Keyboard::Key key)
{
	if (!m_isEditing)
		return;

	if (key == sf::Keyboard::Left)
	{
		if (m_text.getString().isEmpty() || m_cursorIndex == 0)
			return;

		m_doRedraw = true;
		--m_cursorIndex;
	}
	if (key == sf::Keyboard::Right)
	{
		if (m_text.getString().isEmpty() || m_cursorIndex >= m_text.getString().getSize())
			return;

		m_doRedraw = true;
		++m_cursorIndex;
	}
	if (key == sf::Keyboard::Delete)
	{
		std::string content = m_text.getString();
		if (content.empty() || m_cursorIndex >= content.length())
			return;

		m_doRedraw = true;
		content.erase(m_cursorIndex, 1);
		m_text.setString(content);
		if (m_callback != nullptr)
			m_callback(content);
		return;
	}
}

void sfui::TextField::OnTextEntered(const sf::Uint32 unicode)
{
	if (!m_isEditing)
		return;

	m_doRedraw = true;
	std::string content = m_text.getString();

	if (unicode == 13) // Enter
	{
		m_doRedraw = true;
		m_isEditing = false;
		return;
	}
	if (unicode == 8) // Backspace
	{
		if (content.empty() || m_cursorIndex == 0)
			return;
		
		content.erase(m_cursorIndex - 1, 1);
		--m_cursorIndex;
		m_text.setString(content);
		if (m_callback != nullptr)
			m_callback(content);
		return;
	}

	content.insert(content.begin() + m_cursorIndex, (char)unicode);
	m_text.setString(content);
	++m_cursorIndex;

	if (m_callback != nullptr)
		m_callback(content);
}

void sfui::TextField::OnWindowResize(sf::Vector2u windowSize)
{
	Style& style = Style::Get();
	m_textBoxTarget.create(windowSize.x - style.windowPadding * 2.f, style.textSize + style.textBoxPaddding * 2.f);
	m_textBoxSprite.setTexture(m_textBoxTarget.getTexture(), true);
	m_doRedraw = true;
}

sf::Vector2f sfui::TextField::GetCursorPosition(size_t index) const
{
	sf::Vector2f result = m_text.findCharacterPos(index);

	result.y += Style::Get().textSize * SFUI_TEXT_OFFSET_FACTOR;
	return result;
}
