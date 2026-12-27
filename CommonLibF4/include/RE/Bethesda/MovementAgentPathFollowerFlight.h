#pragma once

#include "RE/Bethesda/BSLock.h"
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
		std::uint64_t                         state;                        // 50
		BSTSmartPointer<BSPathingRequest>     request;                      // 58
		BSTSmartPointer<BSPathingSolution>    path;                         // 60
		float                                 approximateSolutionDistance;  // 68
		float                                 solutionDistanceTraveled;     // 6C
		std::uint32_t                         currentPathNode;              // 70
		std::uint32_t                         lastPathNode;                 // 74
		std::uint8_t                          curve[0x30];                  // 78 - the Bezier curve through the path's next nodes
		std::uint32_t                         myID;                         // A8 - as the controller knows it
		IMovementControllerRegisterInterface* registerInterface;            // B0
		BSReadWriteLock                       lock;                         // B8
		BSPathingFaceTarget                   currentFaceTarget;            // C0
	};
	static_assert(sizeof(MovementAgentPathFollowerFlight) == 0xE0);
}
