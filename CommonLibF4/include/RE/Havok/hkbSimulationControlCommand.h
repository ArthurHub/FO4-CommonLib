#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSimulationControlCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSimulationControlCommand };
		static constexpr auto VTABLE{ VTABLE::hkbSimulationControlCommand };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbSimulationControlCommand) == 0x18);
}
