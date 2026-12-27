#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class NiFloatKey;
	class NiPosKey;
	class NiRotKey;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiTransformData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTransformData };
		static constexpr auto VTABLE{ VTABLE::NiTransformData };

		// members
		std::uint16_t numRotationKeys;     // 10
		std::uint16_t numTranslationKeys;  // 12
		std::uint16_t numScaleKeys;        // 14
		std::uint32_t rotationKeyType;     // 18
		std::uint32_t translationKeyType;  // 1C
		std::uint32_t scaleKeyType;        // 20
		std::uint8_t  rotationKeySize;     // 24
		std::uint8_t  translationKeySize;  // 25
		std::uint8_t  scaleKeySize;        // 26
		NiRotKey*     rotationKeys;        // 28
		NiPosKey*     translationKeys;     // 30
		NiFloatKey*   scaleKeys;           // 38
	};
	static_assert(sizeof(NiTransformData) == 0x40);
}
