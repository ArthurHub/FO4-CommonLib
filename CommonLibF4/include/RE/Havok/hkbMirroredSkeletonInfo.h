#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbMirroredSkeletonInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMirroredSkeletonInfo };
		static constexpr auto VTABLE{ VTABLE::hkbMirroredSkeletonInfo };

		// members
		hkVector4f            mirrorAxis;        // 10 - default 1, 0, 0, 0
		hkArray<std::int16_t> bonePairMap;       // 20
		hkArray<std::int16_t> partitionPairMap;  // 30
	};
	static_assert(sizeof(hkbMirroredSkeletonInfo) == 0x40);
}
