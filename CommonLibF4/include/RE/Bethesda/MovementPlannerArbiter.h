#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/MovementArbiter.h"

namespace RE
{
	struct IMovementPlannerAgent;

	/**
	 * A MovementArbiter of the engine's.
	 */
	class __declspec(novtable) MovementPlannerArbiter :
		public MovementArbiter,                // 00
		public IMovementPlannerSetArbitration  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerArbiter };

		// members
		float                                 timeSinceUnblockedTranslation;  // 20
		bool                                  initialized;                    // 24
		std::uint32_t                         myID;                           // 28 - as the controller knows it
		BSTArray<IMovementPlannerAgent*>      agents;                         // 30
		void*                                 translationArbitration;         // 48 - how the agents' wishes are merged
		void*                                 angleArbitration;               // 50
		void*                                 parametersArbitration;          // 58
		IMovementControllerRegisterInterface* registerInterface;              // 60
		void*                                 dataTracker;                    // 68 - an IMovementAgentDataTracker
	};
	static_assert(sizeof(MovementPlannerArbiter) == 0x70);
}
