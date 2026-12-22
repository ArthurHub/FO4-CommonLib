#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiRotData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiRotData };
		static constexpr auto VTABLE{ VTABLE::NiRotData };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(NiRotData) == 0x28);
}
