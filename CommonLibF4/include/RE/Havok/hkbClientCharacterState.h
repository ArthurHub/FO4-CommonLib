#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbClientCharacterState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbClientCharacterState };
		static constexpr auto VTABLE{ VTABLE::hkbClientCharacterState };

		// members
		std::uint8_t unk10[0x110];  // 10
	};
	static_assert(sizeof(hkbClientCharacterState) == 0x120);
}
