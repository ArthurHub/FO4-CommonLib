#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hclSimClothPose :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimClothPose };
		static constexpr auto VTABLE{ VTABLE::hclSimClothPose };

		// members
		hkStringPtr         name;       // 10
		hkArray<hkVector4f> positions;  // 18
	};
	static_assert(sizeof(hclSimClothPose) == 0x28);
}
