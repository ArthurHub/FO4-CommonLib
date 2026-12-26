#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSequenceStringData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSequenceStringData };
		static constexpr auto VTABLE{ VTABLE::hkbSequenceStringData };

		// members
		hkArray<hkStringPtr> eventNames;     // 10
		hkArray<hkStringPtr> variableNames;  // 20
	};
	static_assert(sizeof(hkbSequenceStringData) == 0x30);
}
