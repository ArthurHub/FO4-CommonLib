#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkpVehicleFrictionDescription.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpVehicleData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleData };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleData };

		struct WheelComponentParams
		{
		public:
			// members
			float       radius;                      // 00
			float       mass;                        // 04
			float       width;                       // 08
			float       friction;                    // 0C
			float       viscosityFriction;           // 10
			float       maxFriction;                 // 14
			float       slipAngle;                   // 18
			float       forceFeedbackMultiplier;     // 1C
			float       maxContactBodyAcceleration;  // 20
			std::int8_t axle;                        // 24
		};
		static_assert(sizeof(WheelComponentParams) == 0x28);

		// add
		virtual void Init();  // 04 - PDB: hknpVehicleData::init(hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator>&,hkTransformf&,hknpMotion&)

		// members
		hkVector4f                    gravity;                           // 10
		std::int8_t                   numWheels;                         // 20
		hkRotationf                   chassisOrientation;                // 30
		float                         torqueRollFactor;                  // 60
		float                         torquePitchFactor;                 // 64
		float                         torqueYawFactor;                   // 68
		float                         extraTorqueFactor;                 // 6C
		float                         maxVelocityForPositionalFriction;  // 70
		float                         chassisUnitInertiaYaw;             // 74
		float                         chassisUnitInertiaRoll;            // 78
		float                         chassisUnitInertiaPitch;           // 7C
		float                         frictionEqualizer;                 // 80
		float                         normalClippingAngleCos;            // 84
		float                         maxFrictionSolverMassRatio;        // 88 - default 30
		hkArray<WheelComponentParams> wheelParams;                       // 90
		hkArray<std::int8_t>          numWheelsPerAxle;                  // A0
		hkpVehicleFrictionDescription frictionDescription;               // B0
		hkVector4f                    chassisFrictionInertiaInvDiag;     // 190
		hkBool                        alreadyInitialised;                // 1A0
	};
	static_assert(sizeof(hknpVehicleData) == 0x1B0);
}
