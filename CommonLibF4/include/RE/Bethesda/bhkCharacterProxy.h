#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkCharacterProxy :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterProxy };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterProxy };
		static constexpr auto Ni_RTTI{ Ni_RTTI::bhkCharacterProxy };

		// members
		std::uint8_t unk10[0x430];  // 10
	};
	static_assert(sizeof(bhkCharacterProxy) == 0x440);
}
