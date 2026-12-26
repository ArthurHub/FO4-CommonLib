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
	 * What the narrow phase keeps between steps: hknpWorld::collisionCacheManager. Every kind of
	 * cache has two streams, the pairs' own and those of the parts of composite shapes.
	 */
	class hknpCollisionCacheManager
	{
	public:
		// members
		hkBlockStreamBase::Stream         streams[12];            // 000 - 0 the active pairs, 2 those whose bodies changed cells, 4 new, 6 asleep, 8 woken, A made by the first round
		hkArray<hknpBodyIdPair>           forcedPairs;            // C00 - hknpWorld::ForceBodyPairCollisions adds to it
		hkArray<hkBlockStreamBase::Range> cacheGrid;              // C10 - by link of the space splitter: its caches in stream 0
		hkArray<hkBlockStreamBase::Range> crossGridCacheGrid;     // C20 - in stream 2, whose bodies changed cells
		hkArray<hkBlockStreamBase::Range> newCrossGridCacheGrid;  // C30 - those a running narrow phase finds
	};
	static_assert(sizeof(hknpCollisionCacheManager) == 0xC40);
}
