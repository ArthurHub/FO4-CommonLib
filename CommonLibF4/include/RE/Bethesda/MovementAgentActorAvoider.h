#pragma once

#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IPipelineStageInterface.h"
#include "RE/Bethesda/MovementAgent.h"

namespace RE
{
	/**
	 * A MovementAgent of the engine's.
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
		std::uint32_t                         myID;               // 30 - as the controller knows it
		IMovementControllerRegisterInterface* registerInterface;  // 38
		BSTSmartPointer<BSPathingRequest>     request;            // 40
		std::uint8_t                          avoidActors[0x18];  // 48 - a BSTArray: the actors in the way
		std::int32_t                          priority;           // 60
		std::uint32_t                         unk64;              // 64
		std::uint32_t                         state;              // 68
	};
	static_assert(sizeof(MovementAgentActorAvoider) == 0x70);
}
