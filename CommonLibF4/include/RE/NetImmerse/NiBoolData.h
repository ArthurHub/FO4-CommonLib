#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class NiBoolKey;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiBoolData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoolData };
		static constexpr auto VTABLE{ VTABLE::NiBoolData };

		// members
		std::uint32_t numKeys;  // 10
		NiBoolKey*    keys;     // 18 - keySize bytes each
		std::uint32_t keyType;  // 20
		std::uint8_t  keySize;  // 24
	};
	static_assert(sizeof(NiBoolData) == 0x28);
}
