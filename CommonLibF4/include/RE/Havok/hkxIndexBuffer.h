#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxIndexBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxIndexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkxIndexBuffer };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkxIndexBuffer) == 0x40);
}
