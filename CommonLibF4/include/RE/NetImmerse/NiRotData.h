#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class NiRotKey;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiRotData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiRotData };
		static constexpr auto VTABLE{ VTABLE::NiRotData };

		// members
		std::uint32_t numKeys;  // 10
		NiRotKey*     keys;     // 18 - keySize bytes each
		std::uint32_t keyType;  // 20
		std::uint8_t  keySize;  // 24
	};
	static_assert(sizeof(NiRotData) == 0x28);
}
