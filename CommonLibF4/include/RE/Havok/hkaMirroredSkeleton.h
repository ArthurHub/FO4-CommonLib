#pragma once

#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkaSkeleton;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaMirroredSkeleton :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaMirroredSkeleton };
		static constexpr auto VTABLE{ VTABLE::hkaMirroredSkeleton };

		// members
		std::int16_t*            bonePairMap;       // 10 - the bone on the other side, per bone
		std::int16_t*            partitionPairMap;  // 18
		const hkaSkeleton*       skeleton;          // 20
		const std::int16_t*      parentIndices;     // 28
		std::int32_t             numBones;          // 30
		std::uint32_t            pad34;             // 34
		hkQuaternionf*           boneInvariants;    // 38
		hkStringMap<const char*> annotationNames;   // 40 - the mirrored name, by name
		const void*              partitions;        // 58 - hkaSkeleton::Partition
		std::int16_t             numPartitions;     // 60
		std::uint8_t             pad62[6];          // 62
	};
	static_assert(sizeof(hkaMirroredSkeleton) == 0x68);
}
