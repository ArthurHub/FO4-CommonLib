#pragma once

#include "RE/Havok/hkDebugDisplayHandler.h"
#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkServerDebugDisplayHandler :
		public hkReferencedObject,    // 00
		public hkProcess,             // 10
		public hkDebugDisplayHandler  // 40
	{
	public:
		static constexpr auto RTTI{ RTTI::hkServerDebugDisplayHandler };
		static constexpr auto VTABLE{ VTABLE::hkServerDebugDisplayHandler };

		// members
		std::uint8_t unk48[0x50];  // 48
	};
	static_assert(sizeof(hkServerDebugDisplayHandler) == 0x98);
}
