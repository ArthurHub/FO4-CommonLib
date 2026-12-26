#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSetLocalTimeOfClipGeneratorCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSetLocalTimeOfClipGeneratorCommand };
		static constexpr auto VTABLE{ VTABLE::hkbSetLocalTimeOfClipGeneratorCommand };

		// members
		std::uint64_t characterId;  // 10
		float         localTime;    // 18
		std::uint16_t nodeId;       // 1C
	};
	static_assert(sizeof(hkbSetLocalTimeOfClipGeneratorCommand) == 0x20);
}
