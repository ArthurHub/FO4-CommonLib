#pragma once

#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/MovementAgent.h"

namespace RE
{
	/**
	 * A MovementPlannerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementAgentActorState :
		public MovementPlannerAgent,  // 00
		public IMovementSetState,     // 20
		public IMovementQueryState    // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAgentActorState };
		static constexpr auto VTABLE{ VTABLE::MovementAgentActorState };

		// members
		std::uint8_t unk30[0x48];  // 30
	};
	static_assert(sizeof(MovementAgentActorState) == 0x78);
}
