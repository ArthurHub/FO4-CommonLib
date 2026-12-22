#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxAnimatedVector :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxAnimatedVector };
		static constexpr auto VTABLE{ VTABLE::hkxAnimatedVector };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkxAnimatedVector) == 0x28);
}
