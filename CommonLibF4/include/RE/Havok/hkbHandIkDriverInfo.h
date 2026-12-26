#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbWorldEnums.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbHandIkDriverInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkDriverInfo };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkDriverInfo };

		struct Hand
		{
		public:
			// members
			hkVector4f    elbowAxisLS;             // 00 - default 0, 1, 0, 0
			hkVector4f    backHandNormalLS;        // 10 - default 0, 1, 0, 0
			hkVector4f    handOffsetLS;            // 20
			hkQuaternionf handOrienationOffsetLS;  // 30 - default 0, 0, 0, 1
			float         maxElbowAngleDegrees;    // 40 - default 180
			float         minElbowAngleDegrees;    // 44
			std::int16_t  shoulderIndex;           // 48 - default -1
			std::int16_t  shoulderSiblingIndex;    // 4A - default -1
			std::int16_t  elbowIndex;              // 4C - default -1
			std::int16_t  elbowSiblingIndex;       // 4E - default -1
			std::int16_t  wristIndex;              // 50 - default -1
			hkBool        enforceEndPosition;      // 52 - default true
			hkBool        enforceEndRotation;      // 53
			hkStringPtr   localFrameName;          // 58
		};
		static_assert(sizeof(Hand) == 0x60);

		// members
		hkArray<Hand>                                       hands;           // 10
		hkEnum<hkbBlendCurveUtils::BlendCurve, std::int8_t> fadeInOutCurve;  // 20
	};
	static_assert(sizeof(hkbHandIkDriverInfo) == 0x28);
}
