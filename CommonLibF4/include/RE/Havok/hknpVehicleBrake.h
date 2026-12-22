#pragma once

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
	 * A hknpVehicleBrake of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleDefaultBrake :
		public hknpVehicleBrake  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultBrake };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultBrake };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hknpVehicleDefaultBrake) == 0x28);
}
