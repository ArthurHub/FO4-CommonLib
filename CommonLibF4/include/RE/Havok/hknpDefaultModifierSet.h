#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpDefaultModifierSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDefaultModifierSet };
		static constexpr auto VTABLE{ VTABLE::hknpDefaultModifierSet };

		// members
		std::uint8_t unk10[0xD8];  // 10
	};
	static_assert(sizeof(hknpDefaultModifierSet) == 0xE8);
}
