#include <SFUI/Panel.h>

#include <SFUI/CommandElements.h>
#include <SFUI/Element.h>
#include <SFUI/Style.h>

void sfui::Panel::SetSize(const sf::Vector2u& size)
{
	sf::ContextSettings ctx;
	ctx.antialiasingLevel = 8;
	m_target.create(size.x, size.y);

	m_sprite.setTexture(m_target.getTexture(), true);

	m_doRecalculate = true;

	for (std::unique_ptr<ElementEntry>& element : m_elements)
	{
		if (element->GetElementType() != ElementType::Standard)
			continue;

		element->As<Element>().OnWindowResize(size);
	}
}

void sfui::Panel::PopElement()
{
	m_doRecalculate = true;
	m_elements.pop_back();
}

void sfui::Panel::RemoveElement(size_t index)
{
	m_doRecalculate = true;
	m_elements.erase(m_elements.begin() + index);
}

void sfui::Panel::ClearElements()
{
	m_doRecalculate = true;
	m_elements.clear();
}

sfui::ElementEntry& sfui::Panel::operator[](size_t index)
{
	m_doRecalculate = true;
	return *m_elements[index].get();
}

const sfui::ElementEntry& sfui::Panel::operator[](size_t index) const
{
	return *m_elements[index].get();
}

void sfui::Panel::EventProc(const sf::Event& event, const sf::Vector2f& mousePosition)
{
	if (event.type == sf::Event::MouseButtonPressed)
	{
		for (std::unique_ptr<ElementEntry>& element : m_elements)
		{
			if (element->GetElementType() != ElementType::Standard)
				continue;

			element->As<Element>().CheckClick(mousePosition);
		}
	}
	if (event.type == sf::Event::KeyPressed)
	{
		for (std::unique_ptr<ElementEntry>& element : m_elements)
		{
			if (element->GetElementType() != ElementType::Standard)
				continue;

			element->As<Element>().OnKeyPressed(event.key.code);
		}
	}
	if (event.type == sf::Event::TextEntered)
	{
		for (std::unique_ptr<ElementEntry>& element : m_elements)
		{
			if (element->GetElementType() != ElementType::Standard)
				continue;

			element->As<Element>().OnTextEntered(event.text.unicode);
		}
	}
}

void sfui::Panel::Update(const sf::Vector2f& mousePosition)
{
	for (std::unique_ptr<ElementEntry>& element : m_elements)
	{
		if (element->GetElementType() != ElementType::Standard)
			continue;

		element->As<Element>().CheckHover(mousePosition);
	}
}

void sfui::Panel::Draw()
{
	if (m_window == nullptr)
		return;

	if (m_doRecalculate)
	{
		Recalculate();
		m_doRecalculate = false;
	}

	m_target.clear(Style::Get().backgroundColor);
	for (std::unique_ptr<ElementEntry>& element : m_elements)
	{
		if (element->GetElementType() != ElementType::Standard)
			continue;

		element->As<Element>().DrawTo(m_target);
	}
	m_target.display();
	m_window->draw(m_sprite);
}

void sfui::Panel::SetCursor(const sf::Cursor& cursor)
{
	if (m_window == nullptr)
		return;

	m_window->setMouseCursor(cursor);
}

const sfui::Element* sfui::Panel::LastStandardElement(size_t index) const
{
	for (size_t i = index; i > 0; --i)
	{
		if (m_elements[i]->GetElementType() == ElementType::Standard)
			return &m_elements[i]->As<Element>();
	}
	return (!m_elements.empty() && m_elements[0]->GetElementType() == ElementType::Standard)
		? &m_elements[0]->As<Element>()
		: nullptr;
}

void sfui::Panel::Recalculate()
{
	Style& style = Style::Get();
	float cursorY = style.windowPadding;
	float prevCursorY = cursorY;
	float nextCursorY = cursorY;
	float cursorX = style.windowPadding;
	for (size_t i = 0; i < Count(); ++i)
	{
		if (m_elements[i]->GetElementType() == ElementType::Command)
		{
			const Element* lastElement = LastStandardElement(i);
			if (lastElement == nullptr)
			{
				continue;
			}

			switch (m_elements[i]->As<CommandElement>().GetCommandType())
			{
			case CommandType::SameLine:
				cursorY = prevCursorY;
				cursorX = lastElement->GetPosition().x + lastElement->GetSize().x + style.elementPadding;
				break;
			default:
				break;
			}

			continue;
		}
		Element& element = m_elements[i].get()->As<Element>();
		element.SetPosition({ cursorX, cursorY });
		cursorX = style.windowPadding;

		float newCursorY = cursorY + element.GetSize().y;
		newCursorY += (i < Count() - 1) ? style.elementPadding : style.windowPadding;
		nextCursorY = std::max(newCursorY, nextCursorY);
		
		prevCursorY = cursorY;
		cursorY = nextCursorY;
	}

	m_contentHeight = cursorY;
}