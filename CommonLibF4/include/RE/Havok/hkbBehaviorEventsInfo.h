#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBehaviorEventsInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorEventsInfo };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorEventsInfo };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbBehaviorEventsInfo) == 0x30);
}
