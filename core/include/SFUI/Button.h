#pragma once

#include "Element.h"

#include <SFML/Graphics.hpp>

#include <functional>

namespace sfui
{
	class Button : public Element
	{
	public:
		sf::FloatRect GetBounds() const override;
		sf::Vector2f GetPosition() const override;
		sf::Vector2f GetSize() const override;
		void DrawTo(sf::RenderTarget& target) override;

		void SetString(const std::string& str);

		void SetCallback(const std::function<void()>& callback);
		void ClearCallback();

	private:
		void SetPosition(const sf::Vector2f& pos) override;
		void Initialize() override;

		void OnClick(const sf::Vector2f point) override;

	private:
		sf::Text m_text;
		sf::RectangleShape m_background;

		std::function<void()> m_callback;
	};
}