#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEventRangeDataArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventRangeDataArray };
		static constexpr auto VTABLE{ VTABLE::hkbEventRangeDataArray };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbEventRangeDataArray) == 0x20);
}
