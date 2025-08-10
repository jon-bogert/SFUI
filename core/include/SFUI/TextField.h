#pragma once

#include <SFUI/Element.h>

#include <functional>

namespace sfui
{
	class TextField : public Element
	{
	public:
		sf::FloatRect GetBounds() const override;
		sf::Vector2f GetPosition() const override;
		sf::Vector2f GetSize() const override;
		void DrawTo(sf::RenderTarget& target) override;

		void SetString(const std::string& str, bool invokeCallback = false);

		void SetCallback(const std::function<void(const std::string&)>& callback) { m_callback = callback; }
		void ClearCallback() { m_callback = nullptr; }

	private:
		void SetPosition(const sf::Vector2f& pos) override;
		virtual void Initialize() override;

		void OnHoverEnter() override;
		void OnHoverExit() override;
		void OnClick(sf::Vector2f point) override;
		void OnClickOutside(sf::Vector2f point) override;
		void OnKeyPressed(const sf::Keyboard::Key key) override;
		void OnTextEntered(const sf::Uint32 unicode) override;
		void OnWindowResize(sf::Vector2u windowSize) override;

		sf::Vector2f GetCursorPosition(size_t index) const;

	protected:
		sf::RenderTexture m_textBoxTarget;
		sf::Sprite m_textBoxSprite;
		sf::Text m_text;
		sf::RectangleShape m_cursor;

		size_t m_cursorIndex = 1;
		bool m_isEditing = false;
		bool m_doRedraw = false;

		std::function<void(const std::string&)> m_callback = nullptr;
	};
}