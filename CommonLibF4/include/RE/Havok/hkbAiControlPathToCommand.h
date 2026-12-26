#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbAiControlPathToCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAiControlPathToCommand };
		static constexpr auto VTABLE{ VTABLE::hkbAiControlPathToCommand };

		// members
		std::uint64_t characterId;  // 10
		hkVector4f    goalPoint;    // 20
	};
	static_assert(sizeof(hkbAiControlPathToCommand) == 0x30);
}
