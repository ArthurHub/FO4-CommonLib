#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiFloatData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatData };
		static constexpr auto VTABLE{ VTABLE::NiFloatData };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(NiFloatData) == 0x28);
}
