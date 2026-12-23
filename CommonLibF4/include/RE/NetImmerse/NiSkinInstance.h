#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiSkinInstance :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSkinInstance };
		static constexpr auto VTABLE{ VTABLE::NiSkinInstance };

		// members
		std::uint8_t unk10[0x88];  // 10
	};
	static_assert(sizeof(NiSkinInstance) == 0x98);
}
