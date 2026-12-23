#pragma once

#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IPipelineStageInterface.h"
#include "RE/Bethesda/MovementAgent.h"

namespace RE
{
	/**
	 * A MovementAgent of the engine's. Its fields are not mapped.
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
		std::uint8_t unk38[0x28];  // 38
	};
	static_assert(sizeof(MovementAgentPathFollowerVirtual) == 0x60);
}
