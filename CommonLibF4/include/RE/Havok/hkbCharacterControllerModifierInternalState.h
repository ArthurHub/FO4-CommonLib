#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterControllerModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControllerModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControllerModifierInternalState };

		// members
		hkVector4f gravity;                 // 10
		hkBool     isInitialVelocityAdded;  // 20
		hkBool     isTouchingGround;        // 21
	};
	static_assert(sizeof(hkbCharacterControllerModifierInternalState) == 0x30);
}
