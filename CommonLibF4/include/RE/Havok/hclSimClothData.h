#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclSimClothData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimClothData };
		static constexpr auto VTABLE{ VTABLE::hclSimClothData };

		// members
		std::uint8_t unk10[0x170];  // 10
	};
	static_assert(sizeof(hclSimClothData) == 0x180);
}
