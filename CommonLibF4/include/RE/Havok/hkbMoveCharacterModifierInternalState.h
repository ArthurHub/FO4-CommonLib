#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbMoveCharacterModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMoveCharacterModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbMoveCharacterModifierInternalState };

		// members
		float timeSinceLastModify;  // 10
	};
	static_assert(sizeof(hkbMoveCharacterModifierInternalState) == 0x18);
}
