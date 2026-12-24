#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped (0x20 by its sized delete on all four runtimes).
	 */
	class __declspec(novtable) hknpVehicleSuspension :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleSuspension };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleSuspension };

		// add
		virtual void CalcSuspension();  // 04 - PDB: hknpVehicleDefaultSuspension::calcSuspension(float,hknpVehicleInstance*,hknpVehicleWheelCollide::CollisionDetectionWheelOutput*,float*)

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpVehicleSuspension) == 0x20);

	/**
	 * A hknpVehicleSuspension of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleDefaultSuspension :
		public hknpVehicleSuspension  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultSuspension };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultSuspension };

		// members
		std::uint8_t unk20[0x10];  // 20
	};
	static_assert(sizeof(hknpVehicleDefaultSuspension) == 0x30);
}
