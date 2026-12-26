#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbGetUpModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGetUpModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbGetUpModifierInternalState };

		// members
		float  timeSinceBegin;  // 10
		float  timeStep;        // 14
		hkBool initNextModify;  // 18
	};
	static_assert(sizeof(hkbGetUpModifierInternalState) == 0x20);
}
