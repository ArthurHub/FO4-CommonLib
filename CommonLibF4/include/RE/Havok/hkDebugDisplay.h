#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	class hkCriticalSection;
	class hkDebugDisplayHandler;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkDebugDisplay :
		public hkReferencedObject,          // 00
		public hkSingleton<hkDebugDisplay>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDebugDisplay };
		static constexpr auto VTABLE{ VTABLE::hkDebugDisplay };

		// members
		hkArray<hkDebugDisplayHandler*> handlers;      // 10
		hkCriticalSection*              handlersLock;  // 20
	};
	static_assert(sizeof(hkDebugDisplay) == 0x28);
}
