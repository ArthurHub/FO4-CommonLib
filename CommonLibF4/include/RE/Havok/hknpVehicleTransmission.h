#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hknpVehicleInstance;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleTransmission :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleTransmission };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleTransmission };

		// add
		virtual void CalcTransmission();  // 04 - PDB: hknpVehicleDefaultTransmission::calcTransmission(float,hknpVehicleInstance*,hknpVehicleTransmission::TransmissionOutput&)
	};
	static_assert(sizeof(hknpVehicleTransmission) == 0x10);

	/**
	 * A hknpVehicleTransmission of the engine's.
	 */
	class __declspec(novtable) hknpVehicleDefaultTransmission :
		public hknpVehicleTransmission  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultTransmission };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultTransmission };

		// add
		virtual void   CalcMainTransmittedTorque();                                                                          // 05 - PDB: hknpVehicleDefaultTransmission::calcMainTransmittedTorque(hknpVehicleInstance*,hknpVehicleTransmission::TransmissionOutput&)
		virtual float  CalcTransmissionRPM(const hknpVehicleInstance* a_vehicle, void* a_transmissionOut) const;             // 06
		virtual hkBool CalcIsReversing(const hknpVehicleInstance* a_vehicle, void* a_transmissionOut) const;                 // 07
		virtual void   UpdateCurrentGear(float a_deltaTime, const hknpVehicleInstance* a_vehicle, void* a_transmissionOut);  // 08
		virtual float  GetCurrentRatio(const hknpVehicleInstance* a_vehicle, void* a_transmissionOut) const;                 // 09

		// members
		float          downshiftRPM;              // 10
		float          upshiftRPM;                // 14
		float          primaryTransmissionRatio;  // 18
		float          clutchDelayTime;           // 1C
		float          reverseGearRatio;          // 20
		hkArray<float> gearsRatio;                // 28
		hkArray<float> wheelsTorqueRatio;         // 38
	};
	static_assert(sizeof(hknpVehicleDefaultTransmission) == 0x48);
}
