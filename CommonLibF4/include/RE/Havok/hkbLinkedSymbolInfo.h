#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbLinkedSymbolInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLinkedSymbolInfo };
		static constexpr auto VTABLE{ VTABLE::hkbLinkedSymbolInfo };

		// members
		hkArray<hkStringPtr> eventNames;     // 10
		hkArray<hkStringPtr> variableNames;  // 20
	};
	static_assert(sizeof(hkbLinkedSymbolInfo) == 0x30);
}
