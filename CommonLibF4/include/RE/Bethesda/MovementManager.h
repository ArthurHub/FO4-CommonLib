#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * What the movement of every actor shares: how the results of several movement planners are put together. Pathing
	 * holds it. Its fields are not mapped.
	 */
	class MovementManager :
		public BSTSingletonExplicit<MovementManager>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementManager };

		// members
		std::uint64_t unk00[7];  // 00
	};
	static_assert(sizeof(MovementManager) == 0x38);
}
