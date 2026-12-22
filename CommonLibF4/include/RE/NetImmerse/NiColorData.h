#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiColorData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiColorData };
		static constexpr auto VTABLE{ VTABLE::NiColorData };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(NiColorData) == 0x28);
}
