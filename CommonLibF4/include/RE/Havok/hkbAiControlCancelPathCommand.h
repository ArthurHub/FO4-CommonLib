#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbAiControlCancelPathCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAiControlCancelPathCommand };
		static constexpr auto VTABLE{ VTABLE::hkbAiControlCancelPathCommand };

		// members
		std::uint64_t characterId;  // 10
	};
	static_assert(sizeof(hkbAiControlCancelPathCommand) == 0x18);
}
