#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiTextKeyMatch :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTextKeyMatch };
		static constexpr auto VTABLE{ VTABLE::NiTextKeyMatch };

		// add
		virtual bool IsKeyMatch(BSFixedString& a_fixedString);  // 02

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(NiTextKeyMatch) == 0x20);
}
