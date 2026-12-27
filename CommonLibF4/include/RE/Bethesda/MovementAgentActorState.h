#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/MovementAgent.h"
#include "RE/Bethesda/MovementParameters.h"

namespace RE
{
	/**
	 * A MovementPlannerAgent of the engine's.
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
		BSPathingFaceTarget                   currentFaceTarget;  // 30
		std::uint32_t                         myID;               // 4C - as the controller knows it
		IMovementControllerRegisterInterface* registerInterface;  // 50
		std::uint32_t                         state;              // 58
		BSTSmartPointer<MovementParameters>   parameters;         // 60
		BSReadWriteLock                       lock;               // 68
		std::uint32_t                         priority;           // 70
	};
	static_assert(sizeof(MovementAgentActorState) == 0x78);
}
