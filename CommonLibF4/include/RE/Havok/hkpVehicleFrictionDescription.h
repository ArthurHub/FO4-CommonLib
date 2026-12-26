#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkpVehicleFrictionDescription :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpVehicleFrictionDescription };
		static constexpr auto VTABLE{ VTABLE::hkpVehicleFrictionDescription };

		struct AxisDescription
		{
		public:
			// members
			float frictionCircleYtab[16];   // 00
			float xStep;                    // 40
			float xStart;                   // 44
			float wheelSurfaceInertia;      // 48
			float wheelSurfaceInertiaInv;   // 4C
			float wheelChassisMassRatio;    // 50
			float wheelRadius;              // 54
			float wheelRadiusInv;           // 58
			float wheelDownForceFactor;     // 5C
			float wheelDownForceSumFactor;  // 60
		};
		static_assert(sizeof(AxisDescription) == 0x64);

		// members
		float           wheelDistance;   // 10
		float           chassisMassInv;  // 14
		AxisDescription axleDescr[2];    // 18
	};
	static_assert(sizeof(hkpVehicleFrictionDescription) == 0xE0);
}
