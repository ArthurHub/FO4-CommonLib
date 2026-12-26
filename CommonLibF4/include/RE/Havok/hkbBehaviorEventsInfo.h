#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbBehaviorEventsInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorEventsInfo };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorEventsInfo };

		// members
		std::uint64_t         characterId;       // 10
		hkArray<std::int16_t> externalEventIds;  // 18
		std::int32_t          padding;           // 28
	};
	static_assert(sizeof(hkbBehaviorEventsInfo) == 0x30);
}
