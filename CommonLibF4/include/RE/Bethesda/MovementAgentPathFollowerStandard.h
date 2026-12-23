#pragma once

#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IMovementPlayIdleResult.h"
#include "RE/Bethesda/IPipelineStageInterface.h"
#include "RE/Bethesda/MovementAgent.h"

namespace RE
{
	/**
	 * A MovementAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementAgentPathFollowerStandard :
		public MovementAgent,                // 00
		public IMovementPlannerAgent,        // 18
		public IMovementPathManagerAgent,    // 20
		public IMovementQueryPathFollowing,  // 28
		public IMovementSetPathFollowing,    // 30
		public IMovementPlayIdleResult,      // 38
		public IMovementHandlerAgent,        // 40
		public IMovementTweenerAgent         // 48
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAgentPathFollowerStandard };
		static constexpr auto VTABLE{ VTABLE::MovementAgentPathFollowerStandard };

		// members
		std::uint8_t unk50[0x1B0];  // 50
	};
	static_assert(sizeof(MovementAgentPathFollowerStandard) == 0x200);
}
