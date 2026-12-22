#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiUVData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiUVData };
		static constexpr auto VTABLE{ VTABLE::NiUVData };

		// members
		std::uint8_t unk10[0x58];  // 10
	};
	static_assert(sizeof(NiUVData) == 0x68);
}
