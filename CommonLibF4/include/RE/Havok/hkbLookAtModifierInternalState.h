#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbLookAtModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLookAtModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbLookAtModifierInternalState };

		// members
		hkVector4f lookAtLastTargetWS;       // 10
		float      lookAtWeight;             // 20
		hkBool     isTargetInsideLimitCone;  // 24
	};
	static_assert(sizeof(hkbLookAtModifierInternalState) == 0x30);
}
