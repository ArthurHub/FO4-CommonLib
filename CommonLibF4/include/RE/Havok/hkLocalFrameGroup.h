#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkLocalFrameGroup :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkLocalFrameGroup };
		static constexpr auto VTABLE{ VTABLE::hkLocalFrameGroup };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkLocalFrameGroup) == 0x18);
}
