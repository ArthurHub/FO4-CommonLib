#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterData };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterData };

		// members
		std::uint8_t unk10[0xE0];  // 10
	};
	static_assert(sizeof(hkbCharacterData) == 0xF0);
}
