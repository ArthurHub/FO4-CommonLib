#pragma once

#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/IPathFollowerAction.h"

namespace RE
{
	/**
	 * A MovementMessage of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementMessageJump :
		public MovementMessage,     // 00
		public IPathFollowerAction  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageJump };
		static constexpr auto VTABLE{ VTABLE::MovementMessageJump };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(MovementMessageJump) == 0x20);
}
