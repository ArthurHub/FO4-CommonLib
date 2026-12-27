#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's.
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
		BSFixedString lastKeyMatched;  // 10
		BSFixedString matchKey;        // 18
	};
	static_assert(sizeof(NiTextKeyMatch) == 0x20);
}
