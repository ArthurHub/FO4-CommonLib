#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSReference :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSReference };
		static constexpr auto VTABLE{ VTABLE::BSReference };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BSReference) == 0x18);
}
