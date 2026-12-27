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
	class __declspec(novtable) MovementAgentPathFollowerVirtual :
		public MovementAgent,                // 00
		public IMovementPlannerAgent,        // 18
		public IMovementPathManagerAgent,    // 20
		public IMovementQueryPathFollowing,  // 28
		public IMovementSetPathFollowing     // 30
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAgentPathFollowerVirtual };
		static constexpr auto VTABLE{ VTABLE::MovementAgentPathFollowerVirtual };

		// members
		BSReadWriteLock                       lock;               // 38
		std::uint32_t                         state;              // 40
		BSTSmartPointer<BSPathingRequest>     request;            // 48
		BSTSmartPointer<BSPathingSolution>    path;               // 50
		IMovementControllerRegisterInterface* registerInterface;  // 58
	};
	static_assert(sizeof(MovementAgentPathFollowerVirtual) == 0x60);
}
