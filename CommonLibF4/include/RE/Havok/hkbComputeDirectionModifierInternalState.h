#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbComputeDirectionModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeDirectionModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbComputeDirectionModifierInternalState };

		// members
		hkVector4f pointOut;        // 10
		float      groundAngleOut;  // 20
		float      upAngleOut;      // 24
		hkBool     computedOutput;  // 28
	};
	static_assert(sizeof(hkbComputeDirectionModifierInternalState) == 0x30);
}
