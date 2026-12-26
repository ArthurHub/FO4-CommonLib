#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkbHandle;

	struct hkbHandIkControlData
	{
	public:
		enum class HandleChangeMode : std::int8_t
		{
			kAbrupt = 0,
			kConstantVelocity = 1
		};

		// members
		hkVector4f                            targetPosition;         // 00
		hkQuaternionf                         targetRotation;         // 10 - default 0, 0, 0, 1
		hkVector4f                            targetNormal;           // 20
		hkbHandle*                            targetHandle;           // 30
		float                                 transformOnFraction;    // 38 - default 1
		float                                 normalOnFraction;       // 3C
		float                                 fadeInDuration;         // 40
		float                                 fadeOutDuration;        // 44
		float                                 extrapolationTimeStep;  // 48
		float                                 handleChangeSpeed;      // 4C - default 1
		hkEnum<HandleChangeMode, std::int8_t> handleChangeMode;       // 50
		hkBool                                fixUp;                  // 51
	};
	static_assert(sizeof(hkbHandIkControlData) == 0x60);
}
