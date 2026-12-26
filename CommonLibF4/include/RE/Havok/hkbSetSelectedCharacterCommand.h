#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSetSelectedCharacterCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSetSelectedCharacterCommand };
		static constexpr auto VTABLE{ VTABLE::hkbSetSelectedCharacterCommand };

		// members
		std::uint64_t characterId;  // 10
	};
	static_assert(sizeof(hkbSetSelectedCharacterCommand) == 0x18);
}
