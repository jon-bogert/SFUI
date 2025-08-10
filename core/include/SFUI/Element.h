#pragma once

#include <SFML/Graphics.hpp>

namespace sfui
{
	class Panel;

	enum class ElementType
	{
		Standard,
		Command
	};

	class ElementEntry
	{
	public:
		template <typename _Ty>
		_Ty& As()
		{
			static_assert(std::is_base_of_v<ElementEntry, _Ty>, "Element type must inherit from `sfui::Element`");
			return *dynamic_cast<_Ty*>(this);
		}

	protected:
		friend class Panel;
		virtual ElementType GetElementType() const = 0;
	};

	class Element : public ElementEntry
	{
	public:
		virtual ~Element() = default;

		// Must Implement
		virtual sf::FloatRect GetBounds() const = 0;
		virtual sf::Vector2f GetPosition() const = 0;
		virtual sf::Vector2f GetSize() const = 0;
		virtual void DrawTo(sf::RenderTarget& target) = 0;
		
	protected:
		// Required private overrides
		virtual void SetPosition(const sf::Vector2f& pos) = 0;

		// Optional private override events
		virtual void Initialize() {}
		virtual void OnHoverEnter() {};
		virtual void OnHoverExit() {};
		virtual void OnClick(sf::Vector2f point) {};
		virtual void OnClickOutside(sf::Vector2f point) {};
		virtual void OnKeyPressed(const sf::Keyboard::Key key) {};
		virtual void OnTextEntered(const sf::Uint32 unicode) {};
		virtual void OnWindowResize(sf::Vector2u dimensions) {};

		// Private Access Methods
		Panel* GetPanel() const { return m_panel; }

	private:
		friend class Panel;

		void CheckHover(const sf::Vector2f& point)
		{
			bool result = GetBounds().contains(point);
			if (result && !m_isHovered)
				OnHoverEnter();
			if (!result && m_isHovered)
				OnHoverExit();

			m_isHovered = result;
		}
		void CheckClick(const sf::Vector2f& point)
		{
			if (GetBounds().contains(point))
			{
				OnClick(point);
			}
			else
			{
				OnClickOutside(point);
			}
		}

		ElementType GetElementType() const override { return ElementType::Standard; }

	private:
		Panel* m_panel = nullptr;
		bool m_isHovered = false;
	};
}