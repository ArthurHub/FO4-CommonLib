#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkMotionState
	{
	public:
		// members
		hkTransformf transform;           // 00
		hkVector4f   sweptTransform[5];   // 40
		hkVector4f   deltaAngle;          // 90
		float        objectRadius;        // A0
		hkHalf       linearDamping;       // A4
		hkHalf       angularDamping;      // A6
		hkHalf       timeFactor;          // A8
		hkUFloat8    maxLinearVelocity;   // AA
		hkUFloat8    maxAngularVelocity;  // AB
		std::uint8_t deactivationClass;   // AC
	};
	static_assert(sizeof(hkMotionState) == 0xB0);

	struct hkSweptTransformf
	{
	public:
		// members
		hkVector4f    centerOfMass0;      // 00
		hkVector4f    centerOfMass1;      // 10
		hkQuaternionf rotation0;          // 20
		hkQuaternionf rotation1;          // 30
		hkVector4f    centerOfMassLocal;  // 40
	};
	static_assert(sizeof(hkSweptTransformf) == 0x50);
}
