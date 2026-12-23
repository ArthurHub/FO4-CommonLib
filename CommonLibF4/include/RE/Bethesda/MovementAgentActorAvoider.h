#pragma once

#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IPipelineStageInterface.h"
#include "RE/Bethesda/MovementAgent.h"

namespace RE
{
	/**
	 * A MovementAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementAgentActorAvoider :
		public MovementAgent,                // 00
		public IMovementPlannerAgent,        // 18
		public IMovementPathManagerAgent,    // 20
		public IMovementQueryActorAvoidance  // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAgentActorAvoider };
		static constexpr auto VTABLE{ VTABLE::MovementAgentActorAvoider };

		// members
		std::uint8_t unk30[0x40];  // 30
	};
	static_assert(sizeof(MovementAgentActorAvoider) == 0x70);
}
