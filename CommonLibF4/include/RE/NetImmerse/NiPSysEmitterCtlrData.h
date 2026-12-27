#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class NiBoolKey;
	class NiFloatKey;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiPSysEmitterCtlrData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterCtlrData };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterCtlrData };

		// members
		std::uint32_t numBirthRateKeys;  // 10
		NiFloatKey*   birthRateKeys;     // 18
		std::uint32_t birthRateKeyType;  // 20
		std::uint8_t  birthRateKeySize;  // 24
		std::uint32_t numActiveKeys;     // 28
		NiBoolKey*    activeKeys;        // 30
		std::uint32_t activeKeyType;     // 38
		std::uint8_t  activeKeySize;     // 3C
	};
	static_assert(sizeof(NiPSysEmitterCtlrData) == 0x40);
}
