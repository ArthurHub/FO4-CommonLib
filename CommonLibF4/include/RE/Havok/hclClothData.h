#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclClothData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclClothData };
		static constexpr auto VTABLE{ VTABLE::hclClothData };

		// members
		std::uint8_t unk10[0x70];  // 10
	};
	static_assert(sizeof(hclClothData) == 0x80);
}
