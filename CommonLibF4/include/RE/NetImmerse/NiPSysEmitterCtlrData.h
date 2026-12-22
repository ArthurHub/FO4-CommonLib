#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysEmitterCtlrData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitterCtlrData };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitterCtlrData };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(NiPSysEmitterCtlrData) == 0x40);
}
