#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkRemoteObjectProcess :
		public hkReferencedObject,  // 00
		public hkProcess            // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkRemoteObjectProcess };
		static constexpr auto VTABLE{ VTABLE::hkRemoteObjectProcess };

		// members
		hkArray<void*> listeners;  // 40 - hkRemoteObjectServerSideListener
	};
	static_assert(sizeof(hkRemoteObjectProcess) == 0x50);
}
