#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class NiPosKey;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiPosData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPosData };
		static constexpr auto VTABLE{ VTABLE::NiPosData };

		// members
		std::uint32_t numKeys;  // 10
		NiPosKey*     keys;     // 18 - keySize bytes each
		std::uint32_t keyType;  // 20
		std::uint8_t  keySize;  // 24
	};
	static_assert(sizeof(NiPosData) == 0x28);
}
