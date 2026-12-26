#pragma once

#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbGetWorldFromModelModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGetWorldFromModelModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbGetWorldFromModelModifierInternalState };

		// members
		hkVector4f    translationOut;  // 10
		hkQuaternionf rotationOut;     // 20
	};
	static_assert(sizeof(hkbGetWorldFromModelModifierInternalState) == 0x30);
}
