#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkaSkeleton;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaNpRagdollPenetrationDetector :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaNpRagdollPenetrationDetector };
		static constexpr auto VTABLE{ VTABLE::hkaNpRagdollPenetrationDetector };

		// members
		const hkaSkeleton*    skeleton;    // 10
		void*                 castRay;     // 18 - the object whose ray casts it uses: bhkRagdollPenetrationUtil
		std::int32_t          numBones;    // 20
		std::uint32_t         pad24;       // 24
		hkArray<std::int32_t> boneStates;  // 28 - by bone: ResetBoneStates clears them
		bool                  unk38;       // 38
		std::uint8_t          pad39[7];    // 39
	};
	static_assert(sizeof(hkaNpRagdollPenetrationDetector) == 0x40);
}
