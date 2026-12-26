#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterInfo };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterInfo };

		enum class Event : std::uint8_t
		{
			kRemovedFromWorld = 0,
			kShown = 1,
			kHidden = 2,
			kActivated = 3,
			kDeactivated = 4
		};

		// members
		std::uint64_t               characterId;  // 10
		hkEnum<Event, std::uint8_t> event;        // 18
		std::int32_t                padding;      // 1C
	};
	static_assert(sizeof(hkbCharacterInfo) == 0x20);
}
