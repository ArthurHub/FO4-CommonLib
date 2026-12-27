#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class NiFloatKey;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiUVData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiUVData };
		static constexpr auto VTABLE{ VTABLE::NiUVData };

		// members
		std::uint32_t numUOffsetKeys;  // 10
		NiFloatKey*   uOffsetKeys;     // 18
		std::uint32_t uOffsetKeyType;  // 20
		std::uint32_t numVOffsetKeys;  // 24
		NiFloatKey*   vOffsetKeys;     // 28
		std::uint32_t vOffsetKeyType;  // 30
		std::uint32_t numUTilingKeys;  // 34
		NiFloatKey*   uTilingKeys;     // 38
		std::uint32_t uTilingKeyType;  // 40
		std::uint32_t numVTilingKeys;  // 44
		NiFloatKey*   vTilingKeys;     // 48
		std::uint32_t vTilingKeyType;  // 50
		float         lastUOffset;     // 54
		float         lastVOffset;     // 58
		float         lastUTiling;     // 5C
		float         lastVTiling;     // 60
		std::uint8_t  uOffsetKeySize;  // 64
		std::uint8_t  vOffsetKeySize;  // 65
		std::uint8_t  uTilingKeySize;  // 66
		std::uint8_t  vTilingKeySize;  // 67
	};
	static_assert(sizeof(NiUVData) == 0x68);
}
