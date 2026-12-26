#pragma once

#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbComputeRotationToTargetModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeRotationToTargetModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbComputeRotationToTargetModifierInternalState };

		// members
		hkQuaternionf rotationOut;  // 10
	};
	static_assert(sizeof(hkbComputeRotationToTargetModifierInternalState) == 0x20);
}
