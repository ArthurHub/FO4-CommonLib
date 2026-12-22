#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbJigglerModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbJigglerModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbJigglerModifierInternalState };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(hkbJigglerModifierInternalState) == 0x38);
}
