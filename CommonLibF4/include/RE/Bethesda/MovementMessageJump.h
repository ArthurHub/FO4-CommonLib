#pragma once

#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/IPathFollowerAction.h"

namespace RE
{
	/**
	 * A MovementMessage of the engine's.
	 */
	class __declspec(novtable) MovementMessageJump :
		public MovementMessage,     // 00
		public IPathFollowerAction  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageJump };
		static constexpr auto VTABLE{ VTABLE::MovementMessageJump };

		// members
		float        height;  // 18
		std::uint8_t flags;   // 1C
	};
	static_assert(sizeof(MovementMessageJump) == 0x20);
}
