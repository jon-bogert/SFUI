#pragma once

#include "Element.h"

namespace sfui
{
	enum class CommandType
	{
		SameLine,
	};

	class CommandElement : public ElementEntry
	{
	public:
		virtual CommandType GetCommandType() const = 0;

	private:
		friend class Panel;
		ElementType GetElementType() const override { return ElementType::Command; }
		
	};

	class SameLine : public CommandElement
	{
	public:
		CommandType GetCommandType() const override { return CommandType::SameLine; }
	};
}