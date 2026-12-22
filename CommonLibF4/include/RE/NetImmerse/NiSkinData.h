#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiSkinData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSkinData };
		static constexpr auto VTABLE{ VTABLE::NiSkinData };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(NiSkinData) == 0x60);
}
