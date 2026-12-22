#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterControllerModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControllerModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControllerModifierInternalState };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbCharacterControllerModifierInternalState) == 0x30);
}
