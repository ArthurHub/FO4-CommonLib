#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbRotateCharacterModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRotateCharacterModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbRotateCharacterModifierInternalState };

		// members
		float angle;  // 10
	};
	static_assert(sizeof(hkbRotateCharacterModifierInternalState) == 0x18);
}
