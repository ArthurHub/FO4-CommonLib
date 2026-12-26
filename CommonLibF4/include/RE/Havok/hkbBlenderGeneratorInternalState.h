#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbBlenderGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlenderGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbBlenderGeneratorInternalState };

		// members
		hkArray<hkbBlenderGenerator::ChildInternalState> childrenInternalStates;  // 10
		hkArray<std::int16_t>                            sortedChildren;          // 20
		float                                            endIntervalWeight;       // 30
		std::int32_t                                     numActiveChildren;       // 34
		std::int16_t                                     beginIntervalIndex;      // 38
		std::int16_t                                     endIntervalIndex;        // 3A
		hkBool                                           initSync;                // 3C
		hkBool                                           doSubtractiveBlend;      // 3D
	};
	static_assert(sizeof(hkbBlenderGeneratorInternalState) == 0x40);
}
