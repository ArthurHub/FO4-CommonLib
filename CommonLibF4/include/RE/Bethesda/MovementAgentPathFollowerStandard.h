#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/ICheckEndReachedFunctor.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IMovementPlayIdleResult.h"
#include "RE/Bethesda/IPipelineStageInterface.h"
#include "RE/Bethesda/MovementAgent.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	/**
	 * A MovementAgent of the engine's.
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
		std::uint8_t                          playIdleState[0x18];           // 50 - a PathFollowerStatePlayIdle
		std::uint8_t                          turnToAngleState[0x28];        // 68 - a PathFollowerStateTurnToAngle
		std::uint8_t                          followPathState[0x40];         // 90 - a PathFollowerStateFollowPathToParameter
		std::uint8_t                          keepLastDirectionState[0x30];  // D0 - a PathFollowerStateKeepLastDirection
		std::uint8_t                          shortcutState[0x28];           // 100 - a PathFollowerStateShortcut
		CheckParameterReachedFunctor          parameterReachedFunctor;       // 128
		CheckGoalReachedFunctor               goalReachedFunctor;            // 138
		CheckStoppedMovingFunctor             stoppedMovingFunctor;          // 148
		std::uint8_t                          tweenerOutput[0x20];           // 150
		NiPoint3A                             lastMovementEuler;             // 170
		NiPoint3A                             lastPointOnPath;               // 180
		float                                 lastParameter;                 // 190
		std::uint32_t                         myID;                          // 194 - as the controller knows it
		IMovementControllerRegisterInterface* registerInterface;             // 198
		BSReadWriteLock                       lock;                          // 1A0
		std::uint32_t                         state;                         // 1A8
		BSTSmartPointer<BSPathingRequest>     request;                       // 1B0
		BSTSmartPointer<BSPathingSolution>    path;                          // 1B8
		void*                                 storedIdle;                    // 1C0
		std::uint64_t                         unk1C8;                        // 1C8
		std::uint64_t                         unk1D0;                        // 1D0
		void*                                 currentState;                  // 1D8 - one of the states above
		float                                 pointOnRadiusParameter;        // 1E0
		float                                 nextActionParameter;           // 1E4
		float                                 nextActionSpeed;               // 1E8
		std::uint32_t                         nextNodeWithAction;            // 1EC
		std::uint32_t                         pathUpdateWaitFrames;          // 1F0
		std::int32_t                          unk1F4;                        // 1F4
		bool                                  nextActionNormalized;          // 1F8
	};
	static_assert(sizeof(MovementAgentPathFollowerStandard) == 0x200);
}
