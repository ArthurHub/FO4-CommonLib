#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiSkinPartition :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSkinPartition };
		static constexpr auto VTABLE{ VTABLE::NiSkinPartition };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(NiSkinPartition) == 0x30);
}
