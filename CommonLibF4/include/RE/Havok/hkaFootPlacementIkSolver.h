#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkaSkeleton;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaFootPlacementIkSolver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaFootPlacementIkSolver };
		static constexpr auto VTABLE{ VTABLE::hkaFootPlacementIkSolver };

		struct Setup
		{
		public:
			// members
			const hkaSkeleton* skeleton;              // 00
			std::int16_t       hipIndex;              // 08
			std::int16_t       kneeIndex;             // 0A
			std::int16_t       ankleIndex;            // 0C
			std::uint16_t      pad0E;                 // 0E
			hkVector4f         kneeAxis;              // 10 - in the knee's space
			hkVector4f         footEnd;               // 20 - in the ankle's space
			hkVector4f         worldUpDirection;      // 30
			hkVector4f         modelUpDirection;      // 40
			float              originalGroundHeight;  // 50 - in the model's space, as the heights below
			float              footPlantedHeight;     // 54
			float              footRaisedHeight;      // 58
			float              maxAnkleHeight;        // 5C
			float              minAnkleHeight;        // 60
			float              cosineMaxKneeAngle;    // 64
			float              cosineMinKneeAngle;    // 68
			float              raycastDistanceUp;     // 6C
			float              raycastDistanceDown;   // 70
			bool               useFootLocking;        // 74
			std::uint8_t       pad75[11];             // 75
		};
		static_assert(sizeof(Setup) == 0x80);

		// members
		Setup         setup;                         // 10
		float         currentWeight;                 // 90
		float         previousGroundHeight;          // 94 - in the world's space, as the vectors below
		std::uint64_t pad98;                         // 98
		hkVector4f    previousGroundNormal;          // A0
		float         previousVerticalDisplacement;  // B0
		hkBool        isFootLocked;                  // B4
		std::uint8_t  padB5[11];                     // B5
		hkVector4f    lockedFootPosition;            // C0
		float         footLockUnlockFactor;          // D0
		hkBool        firstTime;                     // D4
		std::uint8_t  padD5[11];                     // D5
		hkVector4f    footUnlockingOffset;           // E0
	};
	static_assert(sizeof(hkaFootPlacementIkSolver) == 0xF0);
}
