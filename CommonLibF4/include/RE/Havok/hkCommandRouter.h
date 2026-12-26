#pragma once

#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkCommandRouter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkCommandRouter };
		static constexpr auto VTABLE{ VTABLE::hkCommandRouter };

		// members
		hkMultiMap<std::uint64_t> processesByCommand;  // 10 - hkProcess*, by the command's number
		bool                      haveClientVersion;   // 20
		std::uint8_t              pad21[7];            // 21
	};
	static_assert(sizeof(hkCommandRouter) == 0x28);
}
