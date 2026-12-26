#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbEventsFromRangeModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventsFromRangeModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbEventsFromRangeModifierInternalState };

		// members
		hkArray<hkBool> wasActiveInPreviousFrame;  // 10
	};
	static_assert(sizeof(hkbEventsFromRangeModifierInternalState) == 0x20);
}
