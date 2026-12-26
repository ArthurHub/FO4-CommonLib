#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbEventDrivenModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventDrivenModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbEventDrivenModifierInternalState };

		// members
		hkBool isActive;  // 10
	};
	static_assert(sizeof(hkbEventDrivenModifierInternalState) == 0x18);
}
