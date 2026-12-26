#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxAnimatedQuaternion :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxAnimatedQuaternion };
		static constexpr auto VTABLE{ VTABLE::hkxAnimatedQuaternion };

		// members
		hkArray<float> quaternions;  // 10
	};
	static_assert(sizeof(hkxAnimatedQuaternion) == 0x20);
}
