#pragma once

#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbComputeRotationFromAxisAngleModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeRotationFromAxisAngleModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbComputeRotationFromAxisAngleModifierInternalState };

		// members
		hkQuaternionf rotationOut;  // 10
	};
	static_assert(sizeof(hkbComputeRotationFromAxisAngleModifierInternalState) == 0x20);
}
