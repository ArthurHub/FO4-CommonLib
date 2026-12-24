#pragma once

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
	 * A hknpVehicleSteering of the engine's. Its fields are not mapped.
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
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hknpVehicleDefaultSteering) == 0x28);
}
