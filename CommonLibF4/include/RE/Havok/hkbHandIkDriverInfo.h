#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbHandIkDriverInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkDriverInfo };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkDriverInfo };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkbHandIkDriverInfo) == 0x28);
}
