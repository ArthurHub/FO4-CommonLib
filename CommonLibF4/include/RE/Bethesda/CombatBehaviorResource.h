#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatBehaviorResource :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorResource };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorResource };

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(CombatBehaviorResource) == 0x58);
}
