#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpShapeSignals.h"

namespace RE
{
	class hknpShape;

	/**
	 * The world's list of the shapes that can change, each with the bodies that have it.
	 */
	class hknpShapeManager
	{
	public:
		class MutableShapeInfo
		{
		public:
			// members
			hknpShapeManager*                                          shapeManager;  // 00
			const hknpShape*                                           shape;         // 08 - nullptr once the shape is destroyed
			hkArray<hknpBodyId>                                        bodyIds;       // 10
			hkFlags<hknpShapeSignals::MutationFlagsEnum, std::uint8_t> mutations;     // 20 - since the last step
		};
		static_assert(sizeof(MutableShapeInfo) == 0x28);

		// members
		hkArray<MutableShapeInfo*> mutableShapeInfos;      // 00
		hkArray<MutableShapeInfo*> freeMutableShapeInfos;  // 10
		hkBool                     isAnyShapeMutated;      // 20
	};
	static_assert(sizeof(hknpShapeManager) == 0x28);
}
