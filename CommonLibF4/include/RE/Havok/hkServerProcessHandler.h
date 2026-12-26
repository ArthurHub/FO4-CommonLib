#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkCommandRouter.h"
#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkProcessHandler.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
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
		std::uint64_t              commandRouter[5];  // 48 - an inline hkCommandRouter
		hkArray<hkProcess*>        processes;         // 70
		hkArray<hkProcessContext*> contexts;          // 80
	};
	static_assert(sizeof(hkServerProcessHandler) == 0x90);
}
