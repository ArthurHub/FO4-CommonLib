#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpVehicleWheelCollide.h"

namespace RE
{
	class hknpVehicleInstance;

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped (0x20 by its sized delete on all four runtimes).
	 */
	class __declspec(novtable) hknpVehicleSuspension :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleSuspension };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleSuspension };

		struct SuspensionWheelParameters
		{
		public:
			// members
			hkVector4f hardpointChassisSpace;  // 00
			hkVector4f directionChassisSpace;  // 10
			float      length;                 // 20
		};
		static_assert(sizeof(SuspensionWheelParameters) == 0x30);

		// add
		virtual void CalcSuspension(float a_deltaTime, const hknpVehicleInstance* a_vehicle, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* a_wheelOutputs, float* a_forcesOut);  // 04 - each has one for every wheel

		// members
		hkArray<SuspensionWheelParameters> wheelParams;  // 10
	};
	static_assert(sizeof(hknpVehicleSuspension) == 0x20);

	/**
	 * A hknpVehicleSuspension of the engine's.
	 */
	class __declspec(novtable) hknpVehicleDefaultSuspension :
		public hknpVehicleSuspension  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultSuspension };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultSuspension };

		struct WheelSpringSuspensionParameters
		{
		public:
			// members
			float strength;            // 00
			float dampingCompression;  // 04
			float dampingRelaxation;   // 08
		};
		static_assert(sizeof(WheelSpringSuspensionParameters) == 0xC);

		// members
		hkArray<WheelSpringSuspensionParameters> wheelSpringParams;  // 20
	};
	static_assert(sizeof(hknpVehicleDefaultSuspension) == 0x30);
}
