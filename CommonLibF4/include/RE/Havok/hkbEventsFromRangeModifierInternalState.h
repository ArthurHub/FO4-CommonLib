#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEventsFromRangeModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventsFromRangeModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbEventsFromRangeModifierInternalState };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbEventsFromRangeModifierInternalState) == 0x20);
}
