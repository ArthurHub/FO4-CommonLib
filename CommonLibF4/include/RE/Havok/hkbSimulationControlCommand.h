#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSimulationControlCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSimulationControlCommand };
		static constexpr auto VTABLE{ VTABLE::hkbSimulationControlCommand };

		enum class SimulationControlCommand : std::uint8_t
		{
			kPlay = 0,
			kPause = 1,
			kStep = 2,
			kStop = 3,
			kAccumulateMotion = 4,
			kDoNotAccumulateMotion = 5
		};

		// members
		hkEnum<SimulationControlCommand, std::uint8_t> command;  // 10
	};
	static_assert(sizeof(hkbSimulationControlCommand) == 0x18);
}
