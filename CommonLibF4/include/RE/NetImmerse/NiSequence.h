#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiSequence :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSequence };
		static constexpr auto VTABLE{ VTABLE::NiSequence };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiSequence };

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(NiSequence) == 0x58);
}
