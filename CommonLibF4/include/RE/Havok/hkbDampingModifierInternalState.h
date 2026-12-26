#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbDampingModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDampingModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbDampingModifierInternalState };

		// members
		hkVector4f dampedVector;      // 10
		hkVector4f vecErrorSum;       // 20
		hkVector4f vecPreviousError;  // 30
		float      dampedValue;       // 40
		float      errorSum;          // 44
		float      previousError;     // 48
	};
	static_assert(sizeof(hkbDampingModifierInternalState) == 0x50);
}
