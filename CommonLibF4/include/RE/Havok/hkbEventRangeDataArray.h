#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	struct hkbEventRangeData;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbEventRangeDataArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventRangeDataArray };
		static constexpr auto VTABLE{ VTABLE::hkbEventRangeDataArray };

		// members
		hkArray<hkbEventRangeData> eventData;  // 10
	};
	static_assert(sizeof(hkbEventRangeDataArray) == 0x20);
}
