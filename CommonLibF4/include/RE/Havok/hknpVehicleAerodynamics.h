#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleAerodynamics :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleAerodynamics };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleAerodynamics };

		// add
		virtual void CalcAerodynamics();  // 04 - PDB: hknpVehicleDefaultAerodynamics::calcAerodynamics(float,hknpVehicleInstance*,hknpVehicleAerodynamics::AerodynamicsDragOutput&)
	};
	static_assert(sizeof(hknpVehicleAerodynamics) == 0x10);

	/**
	 * A hknpVehicleAerodynamics of the engine's.
	 */
	class __declspec(novtable) hknpVehicleDefaultAerodynamics :
		public hknpVehicleAerodynamics  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultAerodynamics };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultAerodynamics };

		// add
		virtual float CalcAerodynamicDrag(float a_forwardVelocity) const;  // 05
		virtual float CalcAerodynamicLift(float a_forwardVelocity) const;  // 06

		// members
		float      airDensity;       // 10
		float      frontalArea;      // 14
		float      dragCoefficient;  // 18
		float      liftCoefficient;  // 1C
		hkVector4f extraGravityws;   // 20
	};
	static_assert(sizeof(hknpVehicleDefaultAerodynamics) == 0x30);
}
