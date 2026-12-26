#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	struct hkbClipTrigger;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbClipTriggerArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbClipTriggerArray };
		static constexpr auto VTABLE{ VTABLE::hkbClipTriggerArray };

		// members
		hkArray<hkbClipTrigger> triggers;  // 10
	};
	static_assert(sizeof(hkbClipTriggerArray) == 0x20);
}
