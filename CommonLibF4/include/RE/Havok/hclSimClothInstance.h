#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclSimClothInstance :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimClothInstance };
		static constexpr auto VTABLE{ VTABLE::hclSimClothInstance };

		// members
		std::uint8_t unk10[0x1D0];  // 10
	};
	static_assert(sizeof(hclSimClothInstance) == 0x1E0);
}
