#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiTransformData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTransformData };
		static constexpr auto VTABLE{ VTABLE::NiTransformData };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(NiTransformData) == 0x40);
}
