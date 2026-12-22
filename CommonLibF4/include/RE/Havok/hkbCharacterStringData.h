#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterStringData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterStringData };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterStringData };

		// members
		std::uint8_t unk10[0xD0];  // 10
	};
	static_assert(sizeof(hkbCharacterStringData) == 0xE0);
}
