#pragma once

#include <SFUI/Element.h>
#include <SFUI/Panel.h>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include <memory>

namespace sfui
{
	class SimpleWindow
	{
	public:
		void Create(const sf::VideoMode& videoMode, const sf::String& title, sf::Uint32 style = sf::Style::Default, const sf::ContextSettings& settings = sf::ContextSettings());
		void Update();
		void Draw();
		void Close();

		bool IsOpen() const;

		Panel& GetPanel() { return m_panel; }
		const Panel& GetPanel() const { return m_panel; }

	private:
		std::unique_ptr<sf::RenderWindow> m_window;
		sfui::Panel m_panel;
	};
}
