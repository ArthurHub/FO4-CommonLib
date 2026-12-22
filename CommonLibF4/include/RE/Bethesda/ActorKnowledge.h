#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ActorKnowledge :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorKnowledge };
		static constexpr auto VTABLE{ VTABLE::ActorKnowledge };

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(ActorKnowledge) == 0x58);
}
