#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbDockingGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDockingGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbDockingGeneratorInternalState };

		// members
		float localTime;               // 10
		float previousLocalTime;       // 14
		float intervalStartLocalTime;  // 18
		float intervalEndLocalTime;    // 1C
	};
	static_assert(sizeof(hkbDockingGeneratorInternalState) == 0x20);
}
