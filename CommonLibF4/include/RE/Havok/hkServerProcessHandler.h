#pragma once

#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkProcessHandler.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkServerProcessHandler :
		public hkReferencedObject,  // 00
		public hkProcessHandler,    // 10
		public hkProcess            // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::hkServerProcessHandler };
		static constexpr auto VTABLE{ VTABLE::hkServerProcessHandler };

		// members
		std::uint8_t unk48[0x48];  // 48
	};
	static_assert(sizeof(hkServerProcessHandler) == 0x90);
}
