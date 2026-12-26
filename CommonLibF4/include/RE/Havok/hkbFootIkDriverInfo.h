#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbFootIkDriverInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbFootIkDriverInfo };
		static constexpr auto VTABLE{ VTABLE::hkbFootIkDriverInfo };

		struct Leg
		{
		public:
			// members
			hkVector4f   kneeAxisLS;                // 00 - default 0, 0, 1, 0
			hkVector4f   footEndLS;                 // 10
			float        footPlantedAnkleHeightMS;  // 20
			float        footRaisedAnkleHeightMS;   // 24 - default 0.5
			float        maxAnkleHeightMS;          // 28 - default 0.7
			float        minAnkleHeightMS;          // 2C - default -0.1
			float        maxKneeAngleDegrees;       // 30 - default 180
			float        minKneeAngleDegrees;       // 34
			float        maxAnkleAngleDegrees;      // 38 - default 45
			std::int16_t hipIndex;                  // 3C - default -1
			std::int16_t hipSiblingIndex;           // 3E - default -1
			std::int16_t kneeIndex;                 // 40 - default -1
			std::int16_t kneeSiblingIndex;          // 42 - default -1
			std::int16_t ankleIndex;                // 44 - default -1
		};
		static_assert(sizeof(Leg) == 0x50);

		// members
		hkArray<Leg>  legs;                          // 10
		float         raycastDistanceUp;             // 20 - default 0.5
		float         raycastDistanceDown;           // 24 - default 0.8
		float         originalGroundHeightMS;        // 28
		float         verticalOffset;                // 2C
		std::uint32_t collisionFilterInfo;           // 30 - default 3
		float         forwardAlignFraction;          // 34 - default 1
		float         sidewaysAlignFraction;         // 38 - default 1
		float         sidewaysSampleWidth;           // 3C
		hkBool        lockFeetWhenPlanted;           // 40
		hkBool        useCharacterUpVector;          // 41
		hkBool        isQuadrupedNarrow;             // 42
		hkBool        keepSourceFootEndAboveGround;  // 43 - default true
	};
	static_assert(sizeof(hkbFootIkDriverInfo) == 0x48);
}
