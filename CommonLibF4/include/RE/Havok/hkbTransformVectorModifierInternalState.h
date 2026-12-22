#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbTransformVectorModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTransformVectorModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbTransformVectorModifierInternalState };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbTransformVectorModifierInternalState) == 0x20);
}
