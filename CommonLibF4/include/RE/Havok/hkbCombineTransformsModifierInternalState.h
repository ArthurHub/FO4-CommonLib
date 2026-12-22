#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCombineTransformsModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCombineTransformsModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbCombineTransformsModifierInternalState };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbCombineTransformsModifierInternalState) == 0x30);
}
