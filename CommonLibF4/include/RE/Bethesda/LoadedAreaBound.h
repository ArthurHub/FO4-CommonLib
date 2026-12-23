#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) LoadedAreaBound :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadedAreaBound };
		static constexpr auto VTABLE{ VTABLE::LoadedAreaBound };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(LoadedAreaBound) == 0x50);
}
