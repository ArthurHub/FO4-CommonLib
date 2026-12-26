#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbRebuildScriptsCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRebuildScriptsCommand };
		static constexpr auto VTABLE{ VTABLE::hkbRebuildScriptsCommand };

		// members
		std::uint64_t characterId;  // 10
	};
	static_assert(sizeof(hkbRebuildScriptsCommand) == 0x18);
}
