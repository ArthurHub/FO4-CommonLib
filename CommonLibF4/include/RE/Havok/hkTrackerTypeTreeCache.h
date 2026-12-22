#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkTrackerTypeTreeCache :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerTypeTreeCache };
		static constexpr auto VTABLE{ VTABLE::hkTrackerTypeTreeCache };

		// members
		std::uint8_t unk10[0x160];  // 10
	};
	static_assert(sizeof(hkTrackerTypeTreeCache) == 0x170);
}
