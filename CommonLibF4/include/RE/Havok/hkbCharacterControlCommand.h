#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterControlCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControlCommand };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControlCommand };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbCharacterControlCommand) == 0x20);
}
