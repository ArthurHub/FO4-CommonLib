#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclClothState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclClothState };
		static constexpr auto VTABLE{ VTABLE::hclClothState };

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(hclClothState) == 0x58);
}
