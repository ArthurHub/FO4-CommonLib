#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbComputeDirectionModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeDirectionModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbComputeDirectionModifierInternalState };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbComputeDirectionModifierInternalState) == 0x30);
}
