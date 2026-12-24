#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleDriverInputStatus :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDriverInputStatus };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDriverInputStatus };

		// add
		virtual void Clone();  // 04 - PDB: hknpVehicleDriverInputAnalogStatus::clone(void)
	};
	static_assert(sizeof(hknpVehicleDriverInputStatus) == 0x10);

	/**
	 * A hknpVehicleDriverInputStatus of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleDriverInputAnalogStatus :
		public hknpVehicleDriverInputStatus  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDriverInputAnalogStatus };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDriverInputAnalogStatus };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpVehicleDriverInputAnalogStatus) == 0x20);
}
