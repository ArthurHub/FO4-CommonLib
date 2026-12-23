#pragma once

#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IPipelineStageInterface.h"
#include "RE/Bethesda/MovementAgent.h"

namespace RE
{
	/**
	 * A MovementAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementAgentPathFollowerFlight :
		public MovementAgent,                // 00
		public IMovementSetState,            // 18
		public IMovementQueryState,          // 20
		public IMovementPlannerAgent,        // 28
		public IMovementPathManagerAgent,    // 30
		public IMovementHandlerAgent,        // 38
		public IMovementQueryPathFollowing,  // 40
		public IMovementQueryFlight          // 48
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAgentPathFollowerFlight };
		static constexpr auto VTABLE{ VTABLE::MovementAgentPathFollowerFlight };

		// members
		std::uint8_t unk50[0x90];  // 50
	};
	static_assert(sizeof(MovementAgentPathFollowerFlight) == 0xE0);
}
