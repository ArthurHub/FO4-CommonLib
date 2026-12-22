#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiMorphData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiMorphData };
		static constexpr auto VTABLE{ VTABLE::NiMorphData };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(NiMorphData) == 0x28);
}
