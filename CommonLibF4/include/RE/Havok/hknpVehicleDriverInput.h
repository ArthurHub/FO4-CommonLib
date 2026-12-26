#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hknpVehicleInstance;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleDriverInput :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDriverInput };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDriverInput };

		// add
		virtual void CalcDriverInput();  // 04 - PDB: hknpVehicleDefaultAnalogDriverInput::calcDriverInput(float,hknpVehicleInstance*,hknpVehicleDriverInputStatus*,hknpVehicleDriverInput::FilteredDriverInputOutput&)
	};
	static_assert(sizeof(hknpVehicleDriverInput) == 0x10);

	/**
	 * A hknpVehicleDriverInput of the engine's.
	 */
	class __declspec(novtable) hknpVehicleDefaultAnalogDriverInput :
		public hknpVehicleDriverInput  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultAnalogDriverInput };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultAnalogDriverInput };

		// add
		virtual float  CalcAcceleratorInput(float a_deltaTime, const hknpVehicleInstance* a_vehicle, const void* a_deviceStatus, void* a_filteredDriverInput) const;  // 05
		virtual float  CalcBrakeInput(float a_deltaTime, const hknpVehicleInstance* a_vehicle, const void* a_deviceStatus, void* a_filteredDriverInput) const;        // 06
		virtual hkBool CalcTryingToReverse(float a_deltaTime, const hknpVehicleInstance* a_vehicle, const void* a_deviceStatus, void* a_filteredDriverInput);         // 07
		virtual void   CalcSteeringInput();                                                                                                                           // 08 - PDB: hknpVehicleDefaultAnalogDriverInput::calcSteeringInput(float,hknpVehicleInstance*,hknpVehicleDriverInputAnalogStatus*,hknpVehicleDriverInput::FilteredDriverInputOutput&)

		// members
		float  slopeChangePointX;  // 10
		float  initialSlope;       // 14
		float  deadZone;           // 18
		hkBool autoReverse;        // 1C
	};
	static_assert(sizeof(hknpVehicleDefaultAnalogDriverInput) == 0x20);
}
