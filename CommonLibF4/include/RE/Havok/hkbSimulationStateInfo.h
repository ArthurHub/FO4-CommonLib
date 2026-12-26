#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbWorldEnums.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSimulationStateInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSimulationStateInfo };
		static constexpr auto VTABLE{ VTABLE::hkbSimulationStateInfo };

		// members
		hkEnum<hkbWorldEnums::SimulationState, std::uint8_t> simulationState;  // 10
	};
	static_assert(sizeof(hkbSimulationStateInfo) == 0x18);
}
