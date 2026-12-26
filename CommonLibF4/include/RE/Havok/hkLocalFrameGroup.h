#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkLocalFrameGroup :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkLocalFrameGroup };
		static constexpr auto VTABLE{ VTABLE::hkLocalFrameGroup };

		// members
		hkStringPtr name;  // 10
	};
	static_assert(sizeof(hkLocalFrameGroup) == 0x18);
}
