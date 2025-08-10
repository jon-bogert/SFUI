#pragma once

#include <SFUI/Element.h>

namespace sfui
{
	class Text : public Element
	{
	public:
		sf::FloatRect GetBounds() const override;
		sf::Vector2f GetPosition() const override;
		sf::Vector2f GetSize() const override;
		void DrawTo(sf::RenderTarget& target) override;
	
		void SetString(const std::string& str);
		void SetStyle(sf::Uint32 style);
		sf::Uint32 GetStyle() const { return m_text.getStyle(); }

	private:
		void SetPosition(const sf::Vector2f& pos) override;
		virtual void Initialize() override;

	protected:
		sf::Text m_text;
	};
}