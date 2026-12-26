#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbRaiseEventCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRaiseEventCommand };
		static constexpr auto VTABLE{ VTABLE::hkbRaiseEventCommand };

		// members
		std::uint64_t characterId;  // 10
		hkBool        global;       // 18
		std::int32_t  externalId;   // 1C
	};
	static_assert(sizeof(hkbRaiseEventCommand) == 0x20);
}
