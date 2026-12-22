#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclCollidable :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCollidable };
		static constexpr auto VTABLE{ VTABLE::hclCollidable };

		// members
		std::uint8_t unk10[0x80];  // 10
	};
	static_assert(sizeof(hclCollidable) == 0x90);
}
