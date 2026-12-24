#pragma once

#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/MovementArbiter.h"

namespace RE
{
	/**
	 * A MovementArbiter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPlannerArbiter :
		public MovementArbiter,                // 00
		public IMovementPlannerSetArbitration  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerArbiter };

		// members
		std::uint8_t unk20[0x50];  // 20
	};
	static_assert(sizeof(MovementPlannerArbiter) == 0x70);
}
