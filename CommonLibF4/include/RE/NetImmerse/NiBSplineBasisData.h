#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBSplineBasisData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineBasisData };
		static constexpr auto VTABLE{ VTABLE::NiBSplineBasisData };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(NiBSplineBasisData) == 0x30);
}
