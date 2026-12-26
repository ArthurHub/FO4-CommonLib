#pragma once

#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbnpRagdollSkeletonRemapData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpRagdollSkeletonRemapData };
		static constexpr auto VTABLE{ VTABLE::hkbnpRagdollSkeletonRemapData };

		// members
		BSTHashMap<std::int16_t, std::int16_t> boneMap;  // 10
	};
	static_assert(sizeof(hkbnpRagdollSkeletonRemapData) == 0x40);
}
