#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbDelayedModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDelayedModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbDelayedModifierInternalState };

		// members
		float  secondsElapsed;  // 10
		hkBool isActive;        // 14
	};
	static_assert(sizeof(hkbDelayedModifierInternalState) == 0x18);
}
