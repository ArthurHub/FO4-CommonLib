#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBehaviorGraphStringData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorGraphStringData };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorGraphStringData };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkbBehaviorGraphStringData) == 0x50);
}
