#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hclClothContainer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclClothContainer };
		static constexpr auto VTABLE{ VTABLE::hclClothContainer };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hclClothContainer) == 0x30);
}
