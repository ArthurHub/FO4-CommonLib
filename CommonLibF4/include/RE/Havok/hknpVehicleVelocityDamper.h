#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleVelocityDamper :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleVelocityDamper };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleVelocityDamper };

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hknpVehicleVelocityDamper) == 0x10);

	/**
	 * A hknpVehicleVelocityDamper of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleDefaultVelocityDamper :
		public hknpVehicleVelocityDamper  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultVelocityDamper };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultVelocityDamper };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpVehicleDefaultVelocityDamper) == 0x20);
}
