#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbTimerModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTimerModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbTimerModifierInternalState };

		// members
		float secondsElapsed;  // 10
	};
	static_assert(sizeof(hkbTimerModifierInternalState) == 0x18);
}
