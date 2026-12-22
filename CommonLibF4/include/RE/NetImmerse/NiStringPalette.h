#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiStringPalette :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiStringPalette };
		static constexpr auto VTABLE{ VTABLE::NiStringPalette };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(NiStringPalette) == 0x20);
}
