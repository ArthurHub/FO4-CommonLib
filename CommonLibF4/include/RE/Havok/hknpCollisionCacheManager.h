#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hknpBodyId.h"

namespace RE
{
	/**
	 * Two bodies of a world.
	 */
	struct hknpBodyIdPair
	{
	public:
		// members
		hknpBodyId bodyA;  // 00
		hknpBodyId bodyB;  // 04
	};
	static_assert(sizeof(hknpBodyIdPair) == 0x8);

	/**
	 * What the narrow phase keeps between steps: hknpWorld::collisionCacheManager. Which stream is which was read only for
	 * the pairs.
	 */
	class hknpCollisionCacheManager
	{
	public:
		// members
		hkBlockStreamBase::Stream streams[12];  // 000 - the caches of the pairs in 0 and 1, the new ones of a step in 4 and 5
		hkArray<hknpBodyIdPair>   forcedPairs;  // C00 - hknpWorld::ForceBodyPairCollisions adds to it
		hkArray<std::byte>        unkC10;       // C10 - element type unproven
		hkArray<std::byte>        unkC20;       // C20
		hkArray<std::byte>        unkC30;       // C30
	};
	static_assert(sizeof(hknpCollisionCacheManager) == 0xC40);
}
