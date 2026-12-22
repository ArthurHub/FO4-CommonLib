#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAnimationBindingSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAnimationBindingSet };
		static constexpr auto VTABLE{ VTABLE::hkbAnimationBindingSet };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbAnimationBindingSet) == 0x30);
}
