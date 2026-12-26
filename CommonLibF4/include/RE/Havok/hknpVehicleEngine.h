#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleEngine :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleEngine };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleEngine };

		// add
		virtual void CalcEngineInfo();  // 04 - PDB: hknpVehicleDefaultEngine::calcEngineInfo(float,hknpVehicleInstance*,hknpVehicleDriverInput::FilteredDriverInputOutput&,hknpVehicleTransmission::TransmissionOutput&,hknpVehicleEngine::EngineOutput&)
	};
	static_assert(sizeof(hknpVehicleEngine) == 0x10);

	/**
	 * A hknpVehicleEngine of the engine's.
	 */
	class __declspec(novtable) hknpVehicleDefaultEngine :
		public hknpVehicleEngine  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultEngine };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultEngine };

		// members
		float minRPM;                    // 10
		float optRPM;                    // 14
		float maxRPM;                    // 18
		float maxTorque;                 // 1C
		float torqueFactorAtMinRPM;      // 20
		float torqueFactorAtMaxRPM;      // 24
		float resistanceFactorAtMinRPM;  // 28
		float resistanceFactorAtOptRPM;  // 2C
		float resistanceFactorAtMaxRPM;  // 30
		float clutchSlipRPM;             // 34
	};
	static_assert(sizeof(hknpVehicleDefaultEngine) == 0x38);
}
