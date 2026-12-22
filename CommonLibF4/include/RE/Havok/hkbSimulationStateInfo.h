#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSimulationStateInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSimulationStateInfo };
		static constexpr auto VTABLE{ VTABLE::hkbSimulationStateInfo };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbSimulationStateInfo) == 0x18);
}
