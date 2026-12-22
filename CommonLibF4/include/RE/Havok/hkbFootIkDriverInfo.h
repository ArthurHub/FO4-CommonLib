#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbFootIkDriverInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbFootIkDriverInfo };
		static constexpr auto VTABLE{ VTABLE::hkbFootIkDriverInfo };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(hkbFootIkDriverInfo) == 0x48);
}
