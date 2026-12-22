#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbProjectStringData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbProjectStringData };
		static constexpr auto VTABLE{ VTABLE::hkbProjectStringData };

		// members
		std::uint8_t unk10[0x70];  // 10
	};
	static_assert(sizeof(hkbProjectStringData) == 0x80);
}
