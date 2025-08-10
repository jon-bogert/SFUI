#pragma once

#include "Style.h"

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

#include <memory>
#include <type_traits>
#include <vector>

namespace sfui
{
	class ElementEntry;
	class Element;
	class Panel
	{
	public:
		void SetSize(const sf::Vector2u& size);
		sf::Vector2u GetSize() const { return m_target.getSize(); }

		size_t Count() const { return m_elements.size(); }

		template <class _Ty>
		_Ty& PushElement()
		{
			m_doRecalculate = true;
			static_assert(std::is_base_of_v<ElementEntry, _Ty>, "Element type must inherit from `sfui::Element`");
			_Ty& element = *(_Ty*)m_elements.emplace_back(std::make_unique<_Ty>()).get();
			if (element.GetElementType() == ElementType::Standard)
			{
				element.As<Element>().m_panel = this;
				element.As<Element>().Initialize();
			}
			return element;
		}

		template <class _Ty>
		_Ty& InsertElement(size_t atIndex)
		{
			m_doRecalculate = true;
			static_assert(std::is_base_of_v<ElementEntry, _Ty>, "Element type must inherit from `sfui::Element`");
			m_elements.emplace(m_elements.begin() + atIndex, std::make_unique<_Ty>());
			_Ty& element = *(_Ty*)m_elements[atIndex].get();
			if (element.GetElementType() == ElementType::Standard)
			{
				element.As<Element>().m_panel = this;
				element.As<Element>().Initialize();
			}
			return element;
		}

		void PopElement();
		void RemoveElement(size_t index);
		void ClearElements();

		ElementEntry& operator[](size_t index);
		const ElementEntry& operator[](size_t index) const;

		void BindWindow(sf::RenderWindow& window) { m_window = &window; }
		void UnBindWindow() { m_window = nullptr; };

		void EventProc(const sf::Event& event, const sf::Vector2f& mousePosition);
		void Update(const sf::Vector2f& mousePosition);
		void Draw();

		void SetCursor(const sf::Cursor& cursor);

	private:
		const Element* LastStandardElement(size_t index) const;
		void Recalculate();

	private:
		sf::RenderTexture m_target;
		sf::Sprite m_sprite;

		sf::RenderWindow* m_window = nullptr;

		std::vector<std::unique_ptr<sfui::ElementEntry>> m_elements;

		float m_contentHeight = 0.f;
		bool m_doRecalculate = true;
	};
}