#pragma once

#include "Element.h"

namespace sfui
{
	class Image : public Element
	{
	public:
		sf::FloatRect GetBounds() const override;
		sf::Vector2f GetPosition() const override;
		sf::Vector2f GetSize() const override;
		void DrawTo(sf::RenderTarget& target) override;

		void SetTexture(const sf::Texture& texture);
		void SetTextureRect(sf::IntRect& rect);

		void SetScale(float scale);

	private:
		void SetPosition(const sf::Vector2f& pos) override;

	private:
		sf::Sprite m_sprite;
	};
}