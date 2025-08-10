#include <SFUI/SimpleWindow.h>

#include <SFUI/Style.h>

#ifdef WIN32
#include <windows.h>
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif // WIN32

void sfui::SimpleWindow::Create(const sf::VideoMode& videoMode, const sf::String& title, sf::Uint32 style, const sf::ContextSettings& settings)
{
	m_window = std::make_unique<sf::RenderWindow>(videoMode, title, style, settings);
	m_panel.SetSize({ videoMode.width, videoMode.height });
	m_panel.BindWindow(*m_window);

#ifdef WIN32
	if (Style::Get().useDarkWindow)
	{
		BOOL useDark = TRUE;
		DwmSetWindowAttribute(m_window->getSystemHandle(), DWMWA_USE_IMMERSIVE_DARK_MODE, &useDark, sizeof(useDark));
	}
#endif // WIN32
}

void sfui::SimpleWindow::Update()
{
	sf::Vector2i mousePos = sf::Mouse::getPosition(*m_window);
	sf::Event event;
	while (m_window->pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			m_window->close();
		}
		if (event.type == sf::Event::Resized)
		{
			m_window->setView(sf::View(sf::FloatRect(0.f, 0.f, (float)event.size.width, (float)event.size.height)));
			m_panel.SetSize({ event.size.width, event.size.height });
		}

		m_panel.EventProc(event, (sf::Vector2f)mousePos);
	}

	m_panel.Update((sf::Vector2f)mousePos);
}

void sfui::SimpleWindow::Draw()
{
	m_window->clear(sf::Color::Magenta);
	m_panel.Draw();
	m_window->display();
}

void sfui::SimpleWindow::Close()
{
	m_panel.ClearElements();
	m_panel.UnBindWindow();
	if (m_window != nullptr)
		m_window->close();
}

bool sfui::SimpleWindow::IsOpen() const
{
	return (m_window != nullptr && m_window->isOpen());
}
