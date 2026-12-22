#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbDetectCloseToGroundModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDetectCloseToGroundModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbDetectCloseToGroundModifierInternalState };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbDetectCloseToGroundModifierInternalState) == 0x18);
}
