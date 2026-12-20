#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hknpConstraintId.h"

namespace RE
{
	class hknpWorld;
	struct hknpConstraint;

	/**
	 * The world's constraints. A free slot of the buffer has 0x7FFFFFFF as its first body.
	 */
	class hknpConstraintManager
	{
	public:
		// members
		hknpWorld*       world;                        // 00
		hknpConstraint*  constraintBuffer;             // 08
		std::uint32_t    capacity;                     // 10
		hkBool           constraintBufferIsUserOwned;  // 14
		hknpConstraintId firstDestroyedConstraintId;   // 18
		hknpConstraintId firstFreeConstraintId;        // 1C
		std::uint32_t    numAllocatedConstraints;      // 20
		std::uint32_t    numDestroyedConstraints;      // 24
		hknpConstraintId peakConstraintId;             // 28 - the highest one in use so far
	};
	static_assert(sizeof(hknpConstraintManager) == 0x30);
}
