#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkStringObject :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStringObject };
		static constexpr auto VTABLE{ VTABLE::hkStringObject };

		// members
		hkStringPtr string;  // 10
	};
	static_assert(sizeof(hkStringObject) == 0x18);
}
