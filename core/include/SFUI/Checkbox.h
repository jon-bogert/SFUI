#pragma once

#include "Element.h"

#include <functional>

namespace sfui
{
	class Checkbox : public Element
	{
	public:
		sf::FloatRect GetBounds() const override;
		sf::Vector2f GetPosition() const override;
		sf::Vector2f GetSize() const override;
		void DrawTo(sf::RenderTarget& target) override;

		void SetLabel(const std::string& str);

		bool GetValue() const { return m_value; }
		void SetValue(const bool val, bool invokeCallback = false);

		void SetCallback(const std::function<void(bool)>& callback) { m_callback = callback; }
		void ClearCallback() { m_callback = nullptr; }

	private:
		void SetPosition(const sf::Vector2f& pos) override;
		void Initialize() override;

		void OnClick(sf::Vector2f point) override;

	private:
		sf::Text m_text;
		sf::RectangleShape m_boxBackground;
		sf::RectangleShape m_checkShape;

		bool m_value = false;
		std::function<void(bool)> m_callback;
	};
}