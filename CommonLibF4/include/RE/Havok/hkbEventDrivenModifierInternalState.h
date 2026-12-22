#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEventDrivenModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventDrivenModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbEventDrivenModifierInternalState };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbEventDrivenModifierInternalState) == 0x18);
}
