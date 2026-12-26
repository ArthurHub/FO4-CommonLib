#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleBrake :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleBrake };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleBrake };

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hknpVehicleBrake) == 0x10);

	/**
	 * A hknpVehicleBrake of the engine's.
	 */
	class __declspec(novtable) hknpVehicleDefaultBrake :
		public hknpVehicleBrake  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultBrake };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultBrake };

		struct WheelBrakingProperties
		{
		public:
			// members
			float  maxBreakingTorque;       // 00
			float  minPedalInputToBlock;    // 04
			hkBool isConnectedToHandbrake;  // 08
		};
		static_assert(sizeof(WheelBrakingProperties) == 0xC);

		// members
		hkArray<WheelBrakingProperties> wheelBrakingProperties;  // 10
		float                           wheelsMinTimeToBlock;    // 20
	};
	static_assert(sizeof(hknpVehicleDefaultBrake) == 0x28);
}
