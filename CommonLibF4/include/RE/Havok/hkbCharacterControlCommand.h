#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterControlCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControlCommand };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControlCommand };

		enum class CharacterControlCommand : std::uint8_t
		{
			kHide = 0,
			kShow = 1
		};

		// members
		std::uint64_t                                 characterId;  // 10
		hkEnum<CharacterControlCommand, std::uint8_t> command;      // 18
		std::int32_t                                  padding;      // 1C
	};
	static_assert(sizeof(hkbCharacterControlCommand) == 0x20);
}
