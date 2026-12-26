#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbDetectCloseToGroundModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDetectCloseToGroundModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbDetectCloseToGroundModifierInternalState };

		// members
		hkBool isCloseToGround;  // 10
	};
	static_assert(sizeof(hkbDetectCloseToGroundModifierInternalState) == 0x18);
}
