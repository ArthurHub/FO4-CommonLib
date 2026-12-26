#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbJigglerModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbJigglerModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbJigglerModifierInternalState };

		// members
		hkArray<hkVector4f> currentVelocitiesWS;  // 10
		hkArray<hkVector4f> currentPositions;     // 20
		float               timeStep;             // 30
		hkBool              initNextModify;       // 34
	};
	static_assert(sizeof(hkbJigglerModifierInternalState) == 0x38);
}
