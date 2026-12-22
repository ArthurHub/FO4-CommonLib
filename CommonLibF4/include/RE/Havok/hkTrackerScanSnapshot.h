#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkTrackerScanSnapshot :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerScanSnapshot };
		static constexpr auto VTABLE{ VTABLE::hkTrackerScanSnapshot };

		// members
		std::uint8_t unk10[0x148];  // 10
	};
	static_assert(sizeof(hkTrackerScanSnapshot) == 0x158);
}
