#pragma once

#include "RE/Havok/hkSignal.h"

namespace RE
{
	/**
	 * What a shape that can change tells its bodies.
	 */
	class hknpShapeSignals
	{
	public:
		enum class MutationFlagsEnum
		{
			kAABBChanged = 1u << 0,
			kUpdateCollisionCaches = 1u << 1,
			kRebuildCollisionCaches = 1u << 2
		};

		// its argument is a set of MutationFlagsEnum
		class ShapeMutatedSignal :
			public hkSignal1<std::uint8_t>  // 00
		{
		public:
		};
		static_assert(sizeof(ShapeMutatedSignal) == 0x8);

		class ShapeDestroyedSignal :
			public hkSignal0  // 00
		{
		public:
		};
		static_assert(sizeof(ShapeDestroyedSignal) == 0x8);

		// members
		ShapeMutatedSignal   shapeMutated;    // 00
		ShapeDestroyedSignal shapeDestroyed;  // 08
	};
	static_assert(sizeof(hknpShapeSignals) == 0x10);
}
