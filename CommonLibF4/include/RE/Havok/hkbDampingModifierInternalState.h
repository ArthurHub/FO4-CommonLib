#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbDampingModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDampingModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbDampingModifierInternalState };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkbDampingModifierInternalState) == 0x50);
}
