#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterSelectedInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterSelectedInfo };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterSelectedInfo };

		// members
		std::uint64_t characterId;          // 10
		std::int32_t  scriptDebuggingPort;  // 18
		std::int32_t  padding;              // 1C
	};
	static_assert(sizeof(hkbCharacterSelectedInfo) == 0x20);
}
