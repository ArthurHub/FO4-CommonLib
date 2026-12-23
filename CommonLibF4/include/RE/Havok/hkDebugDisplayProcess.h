#pragma once

#include "RE/Havok/hkDebugDisplayHandler.h"
#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkDebugDisplayProcess :
		public hkReferencedObject,    // 00
		public hkProcess,             // 10
		public hkDebugDisplayHandler  // 40
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDebugDisplayProcess };
		static constexpr auto VTABLE{ VTABLE::hkDebugDisplayProcess };
	};
	static_assert(sizeof(hkDebugDisplayProcess) == 0x48);
}
