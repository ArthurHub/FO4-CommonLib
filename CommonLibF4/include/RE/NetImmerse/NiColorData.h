#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiColorData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiColorData };
		static constexpr auto VTABLE{ VTABLE::NiColorData };

		// members
		std::uint32_t numKeys;  // 10
		void*         keys;     // 18 - what a key is depends on keyType
		std::uint32_t keyType;  // 20
		std::uint8_t  keySize;  // 24
	};
	static_assert(sizeof(NiColorData) == 0x28);
}
