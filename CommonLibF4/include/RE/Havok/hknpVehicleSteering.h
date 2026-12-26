#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleSteering :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleSteering };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleSteering };

		// add
		virtual void CalcSteering();  // 04 - PDB: hknpVehicleDefaultSteering::calcSteering(float,hknpVehicleInstance*,hknpVehicleDriverInput::FilteredDriverInputOutput&,hknpVehicleSteering::SteeringAnglesOutput&)
	};
	static_assert(sizeof(hknpVehicleSteering) == 0x10);

	/**
	 * A hknpVehicleSteering of the engine's.
	 */
	class __declspec(novtable) hknpVehicleDefaultSteering :
		public hknpVehicleSteering  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultSteering };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultSteering };

		// add
		virtual void CalcMainSteeringAngle();  // 05 - PDB: hknpVehicleDefaultSteering::calcMainSteeringAngle(float,hknpVehicleInstance*,hknpVehicleDriverInput::FilteredDriverInputOutput&,hknpVehicleSteering::SteeringAnglesOutput&)

		// members
		float           maxSteeringAngle;           // 10
		float           maxSpeedFullSteeringAngle;  // 14
		hkArray<hkBool> doesWheelSteer;             // 18
	};
	static_assert(sizeof(hknpVehicleDefaultSteering) == 0x28);
}
