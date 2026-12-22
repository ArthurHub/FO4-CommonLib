#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterAddedInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterAddedInfo };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterAddedInfo };

		// members
		std::uint8_t unk10[0x80];  // 10
	};
	static_assert(sizeof(hkbCharacterAddedInfo) == 0x90);
}
