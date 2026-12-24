#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkGeometry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkGeometry };
		static constexpr auto VTABLE{ VTABLE::hkGeometry };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkGeometry) == 0x30);
}
